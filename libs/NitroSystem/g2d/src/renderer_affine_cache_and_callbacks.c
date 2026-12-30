#include "renderer_affine_cache_and_callbacks.h"
#include "card_common_init_and_resource_lock.h"
#include "oam_manager_and_palette_upload.h"
#include "cell_renderer_drawing_and_matrix_stack.h"
#include "system/sound_renderers_memory_and_picture_loading.h"

static inline struct AffineTransform *GetCallbackMtx(void) {
    if (gTranslateOnly != 0) {
        gTranslationMtx[0].mTransX = gMtxStack[gMtxStackTop].mTransX;
        gTranslationMtx[0].mTransY = gMtxStack[gMtxStackTop].mTransY;
        return gTranslationMtx;
    }
    return &gMtxStack[gMtxStackTop];
}

static inline s32 GetOverwriteBits(const struct CellRenderer *renderer, enum RendererOverwrite bit) {
    return renderer->mOverwriteBits & bit;
}

static inline s32 GetOamPaletteNumber(const struct RendererOam *oam) {
    return (oam->mAttr2.half & 0xf000) >> 0xc;
}

static inline void SetOamModeAndPalette(struct RendererOam *oam, enum RendererObjMode mode, s32 palette) {
    oam->mAttr01 = (oam->mAttr01 & ~0xc00) | (mode << 0xa);
    oam->mAttr2.half = (oam->mAttr2.half & ~0xf000) | (palette << 0xc);
}

void ConcatAffineMtx(const struct AffineTransform *left, const struct AffineTransform *right,
                     struct AffineTransform *out) {
    struct AffineTransform temp;
    struct AffineTransform *dest;

    dest = out;
    if (out == right) {
        dest = &temp;
    }
    dest->mXx = ((s64) left->mXx * right->mXx + (s64) left->mXy * right->mYx) >> 12;
    dest->mXy = ((s64) left->mXx * right->mXy + (s64) left->mXy * right->mYy) >> 12;
    dest->mYx = ((s64) left->mYx * right->mXx + (s64) left->mYy * right->mYx) >> 12;
    dest->mYy = ((s64) left->mYx * right->mXy + (s64) left->mYy * right->mYy) >> 12;
    dest->mTransX =
        (s32) (((s64) left->mTransX * right->mXx + (s64) left->mTransY * right->mYx) >> 12) + right->mTransX;
    dest->mTransY =
        (s32) (((s64) left->mTransX * right->mXy + (s64) left->mTransY * right->mYy) >> 12) + right->mTransY;
    if (dest == &temp) {
        *out = temp;
    }
}

void ResetMtxStackTop(void) {
    struct AffineTransform *mtx;

    if (gTranslateOnly != 0) {
        gMtxStack[gMtxStackTop].mTransX = 0;
        gMtxStack[gMtxStackTop].mTransY = 0;
    } else {
        mtx = &gMtxStack[gMtxStackTop];
        mtx->mXx = 0x1000;
        mtx->mXy = 0;
        mtx->mYx = 0;
        mtx->mYy = 0x1000;
        mtx->mTransX = 0;
        mtx->mTransY = 0;
        gAffineMtxStack[gMtxStackTop] = *mtx;
    }
    gDepthStack[gMtxStackTop] = 0;
}

void CacheStackAffine(void) {
    BOOL needed;
    struct StackAffineState *state;
    s32 current;
    u16 group;
    u16 index;
    struct AffineCacheEntry *entry;
    struct AffineTransform *mtx;
    s32 level;

    needed = TRUE;
    state = &gStackAffineStates[(u16) gMtxStackTop];
    current = state->mState;
    if (current != STACK_AFFINE_PENDING && current != STACK_AFFINE_INHERITED) {
        needed = FALSE;
    }
    if (needed == FALSE) {
        return;
    }
    index = gAffineCacheCount;
    if (index < 0x1f) {
        gAffineCacheCount = index + 1;
    }
    group = state->mGroupId;
    state->mCacheIndex = index;
    MIi_CpuClearFast(-1, gAffineCache[index].mAffineIndices, 0x10);
    entry = &gAffineCache[gStackAffineStates[(u16) gMtxStackTop].mCacheIndex];
    if (gTranslateOnly != 0) {
        gTranslationMtx[0].mTransX = gMtxStack[gMtxStackTop].mTransX;
        gTranslationMtx[0].mTransY = gMtxStack[gMtxStackTop].mTransY;
        mtx = gTranslationMtx;
    } else {
        mtx = &gAffineMtxStack[gMtxStackTop];
    }
    entry->mMtx.mXx = (s32) mtx->mXx;
    entry->mMtx.mXy = mtx->mXy;
    entry->mMtx.mYx = mtx->mYx;
    entry->mMtx.mYy = mtx->mYy;
    for (level = (u16) gMtxStackTop; level >= 0; level--) {
        if (group != gStackAffineStates[level].mGroupId) {
            break;
        }
        gStackAffineStates[level].mState = STACK_AFFINE_CACHED;
        gStackAffineStates[level].mCacheIndex = index;
    }
}

void RunBeforeCellCallbacks(struct CellRenderer *renderer, s32 cell) {
    struct RendererSurface *surface;
    struct AffineTransform *mtx;

    surface = gCurrentRenderer->mCurrentSurface;
    if (surface->mVisibilityCallback != NULL) {
        mtx = GetCallbackMtx();
        if (surface->mVisibilityCallback(cell, mtx, surface) == 0) {
            renderer->mVisible = FALSE;
            return;
        }
        renderer->mVisible = TRUE;
    }
    if (surface->mUserBeforeCellCallback == NULL) {
        return;
    }
    mtx = GetCallbackMtx();
    surface->mUserBeforeCellCallback(gCurrentRenderer, surface, cell, mtx);
}

void RunAfterCellCallback(s32 unused, s32 cell) {
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    struct AffineTransform *mtx;

    renderer = gCurrentRenderer;
    surface = renderer->mCurrentSurface;
    if (surface->mUserAfterCellCallback == NULL) {
        return;
    }
    mtx = GetCallbackMtx();
    surface->mUserAfterCellCallback(renderer, surface, cell, mtx);
}

void OverwriteOamAndRunCallback(struct RendererOamView *view, s32 cell, s32 index) {
    struct RendererOam *oam;
    u16 *table;
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    struct AffineTransform *mtx;

    oam = &view->mOam;
    table = GetRendererPaletteTable(gCurrentRenderer);
    if (table != NULL) {
        oam->mAttr2.b.mPaletteNumber = LookupPaletteNumber(table, (u16) GetOamPaletteNumber(oam));
    }
    if (gCurrentRenderer->mOverwriteBits != RENDERER_OVERWRITE_NONE) {
        if (GetOverwriteBits(gCurrentRenderer, RENDERER_OVERWRITE_PRIORITY)) {
            oam->mAttr2.b.mPriority = gCurrentRenderer->mOverwritePriority;
        }
        if (GetOverwriteBits(gCurrentRenderer, RENDERER_OVERWRITE_PALETTE)) {
            oam->mAttr2.b.mPaletteNumber = gCurrentRenderer->mOverwritePalette;
        }
        if (GetOverwriteBits(gCurrentRenderer, RENDERER_OVERWRITE_PALETTE_OFFSET)) {
            oam->mAttr2.b.mPaletteNumber = (oam->mAttr2.b.mPaletteNumber + gCurrentRenderer->mPaletteOffset) & 0xf;
        }
        if (GetOverwriteBits(gCurrentRenderer, RENDERER_OVERWRITE_MOSAIC)) {
            if (gCurrentRenderer->mOverwriteMosaic != 0) {
                oam->mAttr01 |= OAM_ATTR_MOSAIC;
            } else {
                oam->mAttr01 &= ~OAM_ATTR_MOSAIC;
            }
        }
        if (GetOverwriteBits(gCurrentRenderer, RENDERER_OVERWRITE_OBJ_MODE)) {
            SetOamModeAndPalette(oam, gCurrentRenderer->mOverwriteObjMode, GetOamPaletteNumber(oam));
        }
    }
    renderer = gCurrentRenderer;
    surface = renderer->mCurrentSurface;
    if (surface->mUserBeforeOamCallback == NULL) {
        return;
    }
    mtx = GetCallbackMtx();
    surface->mUserBeforeOamCallback(renderer, surface, cell, index, mtx);
}

void RunAfterOamCallback(s32 unused, s32 cell, s32 index) {
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    struct AffineTransform *mtx;

    renderer = gCurrentRenderer;
    surface = renderer->mCurrentSurface;
    if (surface->mUserAfterOamCallback == NULL) {
        return;
    }
    mtx = GetCallbackMtx();
    surface->mUserAfterOamCallback(renderer, surface, cell, index, mtx);
}
