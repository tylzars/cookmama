#include "cell_renderer_drawing_and_matrix_stack.h"
#include "cell_data_lookup.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "card_common_init_and_resource_lock.h"
#include "renderer_affine_cache_and_callbacks.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "background_setup_and_oam_quads.h"
#include "cell_drawing_and_background_setup.h"
#include "oam_and_renderer.h"
#include "registers.h"
#include "fixed_divide_and_reciprocal.h"
#include "fixed_arctangent.h"
#include "scale_rotate_translate_control.h"

s32 gDepthStack[32];

struct AffineTransform gTranslationMtx[1] = {{0x1000, 0, 0, 0x1000, 0, 0}};
s32 gCellTransferHandle = -1;
u16 gAffineStartLevel = AFFINE_LEVEL_NONE;
s32 gMtxStackTop;
// Stays 0 in this build.
s32 gTranslateOnly;
u16 gNextAffineGroupId;
struct StackAffineState gStackAffineStates[32];

// Never enabled in this build.
struct AffineEntryTable gAffineEntryTable;

static inline BOOL IsTransferHandleValid(s32 handle) {
    return (BOOL) (handle != -1);
}

static inline BOOL IsAffineActive(void) {
    return (BOOL) (gTranslateOnly == 0 && gAffineStartLevel != AFFINE_LEVEL_NONE);
}

static inline struct AffineTransform *GetDrawMtx(void) {
    if (gTranslateOnly != 0) {
        gTranslationMtx[0].mTransX = gMtxStack[gMtxStackTop].mTransX;
        gTranslationMtx[0].mTransY = gMtxStack[gMtxStackTop].mTransY;
        return gTranslationMtx;
    }
    return &gMtxStack[gMtxStackTop];
}

static inline struct AffineCacheEntry *CacheAndGetAffineEntry(void) {
    CacheStackAffine();
    return &gAffineCache[gStackAffineStates[(u16) gMtxStackTop].mCacheIndex];
}

static inline struct AffineCacheEntry *GetDrawAffineEntry(void) {
    struct AffineCacheEntry *entry;

    entry = NULL;
    if (IsAffineActive()) {
        if (gAffineEntryTable.mEnabled != 0) {
            entry = gAffineEntryTable.mEntries[gAffineEntryTable.mIndex];
            if (entry == NULL) {
                entry = CacheAndGetAffineEntry();
                gAffineEntryTable.mEntries[gAffineEntryTable.mIndex] = entry;
            }
        } else {
            entry = CacheAndGetAffineEntry();
        }
    }
    return entry;
}

static inline void DrawCellMaybeTransfer(void *cell) {
    if (IsTransferHandleValid(gCellTransferHandle)) {
        DrawCellWithTransfer(cell, gCellTransferHandle);
    } else {
        DrawCell(cell);
    }
}

static inline void DrawCellAffine(void *cell) {
    struct AffineCacheEntry *entry;

    entry = GetDrawAffineEntry();
    SetRendererAffine(GetDrawMtx(), entry);
    DrawCellMaybeTransfer(cell);
}

static inline void DrawCellMtx(struct CellRenderer *renderer, void *cell) {
    SetRendererDepth(renderer, gDepthStack[gMtxStackTop]);
    SetRendererMtx(GetDrawMtx());
    DrawCellMaybeTransfer(cell);
}

void DrawCellOnSurfaces(void *cell) {
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    struct CellRenderer *current;

    renderer = gCurrentRenderer;
    surface = renderer->mSurfaces;
    if ((renderer->mModeBits & RENDERER_MODE_SINGLE_SURFACE) != 0) {
        if (surface->mTarget != CELL_SURFACE_3D) {
            DrawCellAffine(cell);
        } else {
            DrawCellMtx(renderer, cell);
        }
        return;
    }
    for (; surface != NULL; surface = surface->mNext) {
        if (surface->mEnabled != 0) {
            if (surface->mTarget != CELL_SURFACE_3D) {
                current = gCurrentRenderer;
                current->mCurrentSurface = surface;
                SetRendererSurface(current, surface);
                SetRendererOamCallbacks(current, surface->mAddOamCallback, surface->mAddAffineCallback);
                BeginCellRender(current);
                DrawCellAffine(cell);
                gCurrentRenderer->mCurrentSurface = NULL;
                EndCellRender();
            } else {
                current = gCurrentRenderer;
                current->mCurrentSurface = surface;
                SetRendererSurface(current, surface);
                BeginCellRender(current);
                DrawCellMtx(renderer, cell);
                gCurrentRenderer->mCurrentSurface = NULL;
                EndCellRender();
            }
        }
    }
}

static inline void DrawCellWithHandle(void *cell, s32 handle) {
    if (IsTransferHandleValid(handle)) {
        gCellTransferHandle = handle;
        DrawCellOnSurfaces(cell);
        gCellTransferHandle = -1;
    } else {
        DrawCellOnSurfaces(cell);
    }
}

void DrawCellAnimFrame(NNSG2dCellAnimation *cellAnim) {
    void *cell;
    s32 moveY;
    s32 moveX;

    cell = cellAnim->mPCurrentCell;
    if (cellAnim->mSrtCtrl.mSRTEnableFlag == 0) {
        DrawCellWithHandle(cell, cellAnim->mCellTransferStateHandle);
        return;
    }
    PushMtxStack();
    if ((cellAnim->mSrtCtrl.mSRTEnableFlag & CELL_XFORM_SET_MOVE) != 0) {
        moveY = cellAnim->mSrtCtrl.mTransY;
        moveX = cellAnim->mSrtCtrl.mTransX;
        if (IsRendererFlipH(gCurrentRenderer) != 0) {
            moveX = -moveX;
        }
        if (IsRendererFlipV(gCurrentRenderer) != 0) {
            moveY = -moveY;
        }
        TranslateMtxStack(moveX << 0xc, moveY << 0xc, 0);
    }
    if ((cellAnim->mSrtCtrl.mSRTEnableFlag & CELL_XFORM_SET_ROT_Z) != 0) {
        RotateMtxStack(FX_SinIdx(cellAnim->mSrtCtrl.mRotZ), FX_CosIdx(cellAnim->mSrtCtrl.mRotZ));
    }
    if ((cellAnim->mSrtCtrl.mSRTEnableFlag & CELL_XFORM_SET_SCALE) != 0) {
        ScaleMtxStack(cellAnim->mSrtCtrl.mScaleX, cellAnim->mSrtCtrl.mScaleY, 0x1000);
    }
    DrawCellWithHandle(cell, cellAnim->mCellTransferStateHandle);
    PopMtxStack(1);
}

void InitRenderer(struct CellRenderer *renderer) {
    s32 i;
    struct AffineCacheEntry *entry;

    InitCellRenderer(renderer);
    i = 0;
    renderer->mSurfaces = (struct RendererSurface *) i;
    renderer->mCurrentSurface = (struct RendererSurface *) i;
    renderer->mPaletteTable = (u16 *) i;
    renderer->mModeBits = i;
    renderer->mQuadDepthStep = i;
    renderer->mOverwriteBits = i;
    renderer->mOverwritePriority = i;
    renderer->mOverwritePalette = i;
    renderer->mOverwriteObjMode = i;
    renderer->mOverwriteMosaic = i;
    renderer->mPaletteOffset = i;
    entry = gAffineCache;
    gMtxStackTop = i;
    gAffineStartLevel = AFFINE_LEVEL_NONE;
    do {
        MIi_CpuClearFast(-1, entry->mAffineIndices, 0x10);
        i++;
        entry++;
    } while (i < 0x20);
    gAffineCacheCount = 0;
    gNextAffineGroupId = 0;
    MIi_CpuClearFast(0, gStackAffineStates, 0x100);
    gTranslateOnly = FALSE;
}

void AddRendererSurface(struct CellRenderer *renderer, struct RendererSurface *surface) {
    surface->mNext = renderer->mSurfaces;
    renderer->mSurfaces = surface;
}

void InitRendererSurface(struct RendererSurface *surface) {
    MIi_CpuClear16(0, surface, 0x48);
    surface->mEnabled = TRUE;
    surface->mTarget = CELL_SURFACE_NONE;
    surface->mBeforeCellCallback = RunBeforeCellCallbacks;
    surface->mAfterCellCallback = RunAfterCellCallback;
    surface->mBeforeOamCallback = OverwriteOamAndRunCallback;
    surface->mAfterOamCallback = RunAfterOamCallback;
}

void StartRendererDraw(struct CellRenderer *renderer) {
    s32 i;
    s32 count;
    struct AffineCacheEntry *entry;

    i = 0;
    count = gAffineCacheCount;
    gCurrentRenderer = renderer;
    gMtxStackTop = i;
    gAffineStartLevel = AFFINE_LEVEL_NONE;
    if (count > 0) {
        entry = gAffineCache;
        do {
            MIi_CpuClearFast(-1, entry->mAffineIndices, 0x10);
            i++;
            entry++;
        } while (i < gAffineCacheCount);
    }
    gAffineCacheCount = 0;
    gNextAffineGroupId = 0;
    MIi_CpuClearFast(0, gStackAffineStates, 0x100);
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_IDENTITY = 0;
    ResetMtxStackTop();
}

void StopRendererDraw(void) {
    struct CellRenderer *renderer;
    s32 flags;

    reg_G3_MTX_POP = 1;
    renderer = gCurrentRenderer;
    flags = renderer->mModeBits;
    if (flags != 0) {
        if ((flags & 1) != 0) {
            gTranslateOnly = FALSE;
        }
        if ((flags & RENDERER_MODE_SINGLE_SURFACE) != 0) {
            renderer->mCurrentSurface = NULL;
            EndCellRender();
        }
        gCurrentRenderer->mModeBits = 0;
    }
    gCurrentRenderer = NULL;
}

void DrawCellWithDepth(NNSG2dCellDataWithBR *cell) {
    s32 step;

    if (gCurrentRenderer->mQuadDepthStep != 0) {
        step = GetQuadDepthStep();
        SetQuadDepthEnabled(TRUE);
        SetQuadDepthStep(gCurrentRenderer->mQuadDepthStep);
        DrawCellOnSurfaces(cell);
        SetQuadDepthEnabled(FALSE);
        SetQuadDepthStep(step);
        ResetQuadDepth();
        return;
    }
    DrawCellOnSurfaces(cell);
}

void DrawCellAnimWithDepth(NNSG2dCellAnimation *cellAnim) {
    s32 step;

    if (gCurrentRenderer->mQuadDepthStep != 0) {
        step = GetQuadDepthStep();
        SetQuadDepthEnabled(TRUE);
        SetQuadDepthStep(gCurrentRenderer->mQuadDepthStep);
        DrawCellAnimFrame(cellAnim);
        SetQuadDepthEnabled(FALSE);
        SetQuadDepthStep(step);
        ResetQuadDepth();
        return;
    }
    DrawCellAnimFrame(cellAnim);
}

static inline BOOL IsStackLevelValid(s32 level) {
    return (BOOL) (level < 0x20);
}

static inline void CopyTopToStackLevel(s32 level) {
    if (IsStackLevelValid(level)) {
        if (gTranslateOnly != 0) {
            gMtxStack[level].mTransX = gMtxStack[gMtxStackTop].mTransX;
            gMtxStack[level].mTransY = gMtxStack[gMtxStackTop].mTransY;
            gDepthStack[level] = gDepthStack[gMtxStackTop];
        } else {
            gMtxStack[level] = gMtxStack[gMtxStackTop];
            gAffineMtxStack[level] = gAffineMtxStack[gMtxStackTop];
            gDepthStack[level] = gDepthStack[gMtxStackTop];
        }
        gMtxStackTop = level;
    }
}

static inline s32 ReadStackTop(void) {
    return *(const s32 *) &gMtxStackTop;
}

void PushMtxStack(void) {
    s32 next;
    s32 translateNext;
    u16 previous;
    u16 top;

    if ((gCurrentRenderer->mModeBits & 1) == 0) {
        previous = ReadStackTop();
        next = ReadStackTop() + 1;
        CopyTopToStackLevel(next);
        top = gMtxStackTop;
        gStackAffineStates[top] = gStackAffineStates[previous];
        if (gStackAffineStates[previous].mState == STACK_AFFINE_PENDING) {
            gStackAffineStates[top].mState = STACK_AFFINE_INHERITED;
        } else {
            gStackAffineStates[top].mState = gStackAffineStates[previous].mState;
        }
    } else {
        translateNext = ReadStackTop() + 1;
        CopyTopToStackLevel(translateNext);
    }
}

struct AffineCacheEntry gAffineCache[32];

struct AffineTransform gAffineMtxStack[32];
struct CellRenderer *gCurrentRenderer;
u16 gAffineCacheCount;
struct AffineTransform gMtxStack[32];

void PopMtxStack(void) {
    long empty;

    empty = gMtxStackTop <= 0;
    if (empty != 0) {
        return;
    }
    gMtxStackTop--;
    if (gAffineStartLevel > gMtxStackTop) {
        gAffineStartLevel = AFFINE_LEVEL_NONE;
    }
}

void TranslateMtxStack(s32 x, s32 y, s32 z) {
    s32 level;
    struct AffineTransform *mtx;
    struct AffineTransform *affineMtx;
    s32 depthLevel;
    enum { INDEX_0 } top;
    struct AffineTransform translation;

    if (gTranslateOnly != 0) {
        level = gMtxStackTop;
        gMtxStack[level].mTransX = gMtxStack[level].mTransX + x;
        gMtxStack[level].mTransY = gMtxStack[level].mTransY + y;
        gDepthStack[level] = gDepthStack[level] + z;
        return;
    }
    translation.mXx = 0x1000;
    translation.mXy = 0;
    translation.mYx = 0;
    translation.mYy = 0x1000;
    translation.mTransX = x;
    translation.mTransY = y;
    top = gMtxStackTop;
    mtx = &gMtxStack[top];
    ConcatAffineMtx(&translation, mtx, mtx);
    affineMtx = &gAffineMtxStack[gMtxStackTop];
    ConcatAffineMtx(&translation, affineMtx, affineMtx);
    depthLevel = gMtxStackTop;
    gDepthStack[depthLevel] = gDepthStack[depthLevel] + z;
}

void ScaleMtxStack(s32 scaleX, s32 scaleY) {
    struct AffineTransform *mtx;
    struct AffineTransform *affineMtx;
    BOOL active;
    struct StackAffineState *state;
    s32 current;
    s32 group;
    enum { INDEX_0 } top;
    struct AffineTransform scale;

    scale.mXx = scaleX;
    scale.mXy = 0;
    scale.mYx = 0;
    scale.mYy = scaleY;
    scale.mTransX = 0;
    scale.mTransY = 0;
    top = gMtxStackTop;
    mtx = &gMtxStack[top];
    ConcatAffineMtx(&scale, mtx, mtx);
    scale.mXx = FX_Inv(scaleX);
    scale.mXy = 0;
    scale.mYx = 0;
    scale.mYy = FX_Inv(scaleY);
    scale.mTransX = 0;
    scale.mTransY = 0;
    affineMtx = &gAffineMtxStack[gMtxStackTop];
    ConcatAffineMtx(&scale, affineMtx, affineMtx);
    active = gTranslateOnly == 0 && gAffineStartLevel != AFFINE_LEVEL_NONE;
    if (active == FALSE) {
        gAffineStartLevel = gMtxStackTop;
    }
    state = &gStackAffineStates[(u16) gMtxStackTop];
    current = state->mState;
    switch (current) {
        case STACK_AFFINE_PENDING:
            break;
        case STACK_AFFINE_NONE:
        case STACK_AFFINE_INHERITED:
        case STACK_AFFINE_CACHED:
            group = gNextAffineGroupId;
            gNextAffineGroupId = group + 1;
            state->mGroupId = group;
            state->mState = STACK_AFFINE_PENDING;
            break;
    }
}

void RotateMtxStack(s32 sin, s32 cos) {
    struct AffineTransform *mtx;
    struct AffineTransform *affineMtx;
    BOOL active;
    struct StackAffineState *state;
    s32 current;
    s32 group;
    enum { INDEX_0 } top;
    struct AffineTransform rotation;

    rotation.mXx = cos;
    rotation.mXy = sin;
    rotation.mYx = -sin;
    rotation.mYy = cos;
    rotation.mTransX = 0;
    rotation.mTransY = 0;
    top = gMtxStackTop;
    mtx = &gMtxStack[top];
    ConcatAffineMtx(&rotation, mtx, mtx);
    affineMtx = &gAffineMtxStack[gMtxStackTop];
    ConcatAffineMtx(&rotation, affineMtx, affineMtx);
    active = gTranslateOnly == 0 && gAffineStartLevel != AFFINE_LEVEL_NONE;
    if (active == FALSE) {
        gAffineStartLevel = gMtxStackTop;
    }
    state = &gStackAffineStates[(u16) gMtxStackTop];
    current = state->mState;
    switch (current) {
        case STACK_AFFINE_PENDING:
            break;
        case STACK_AFFINE_NONE:
        case STACK_AFFINE_INHERITED:
        case STACK_AFFINE_CACHED:
            group = gNextAffineGroupId;
            gNextAffineGroupId = group + 1;
            state->mGroupId = group;
            state->mState = STACK_AFFINE_PENDING;
            break;
    }
}

void SetRendererFlipWrapper(struct RendererFlipView *renderer, s32 flipH, s32 flipV) {
    SetRendererFlip(renderer, flipH, flipV);
}

u16 *GetRendererPaletteTable(struct CellRenderer *renderer) {
    return renderer->mPaletteTable;
}

void SetRendererProxiesWrapper(struct RendererProxyView *renderer, struct ImageProxy *image,
                               struct PaletteProxy *palette) {
    SetRendererProxies(renderer, image, palette);
}
