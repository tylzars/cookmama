#include "code_02079b5c.h"
#include "code_0200c800.h"
#include "code_0207795c.h"
#include "code_02078b2c.h"
#include "main/code_0202dfd8.h"

static inline struct Unk0207bd88T *GetCallbackMtx(void) {
    if (gTranslateOnly != 0) {
        gTranslationMtx[0].mUnk_10 = gMtxStack[gMtxStackTop].mUnk_10;
        gTranslationMtx[0].mUnk_14 = gMtxStack[gMtxStackTop].mUnk_14;
        return gTranslationMtx;
    }
    return &gMtxStack[gMtxStackTop];
}

static inline s32 GetOverwriteBits(const struct CellRenderer *renderer, enum Unk0202e848_84 bit) {
    return renderer->mOverwriteBits & bit;
}

static inline s32 GetOamPaletteNumber(const struct RendererOam *oam) {
    return (oam->mAttr2.h & 0xf000) >> 0xc;
}

static inline void SetOamModeAndPalette(struct RendererOam *oam, enum Unk0202e848_8c mode, s32 palette) {
    oam->mAttr01 = (oam->mAttr01 & ~0xc00) | (mode << 0xa);
    oam->mAttr2.h = (oam->mAttr2.h & ~0xf000) | (palette << 0xc);
}

void ConcatAffineMtx(const struct Unk0207bd88T *left, const struct Unk0207bd88T *right, struct Unk0207bd88T *out) {
    struct Unk0207bd88T temp;
    struct Unk0207bd88T *dest;

    dest = out;
    if (out == right) {
        dest = &temp;
    }
    dest->mUnk_00 = ((s64) left->mUnk_00 * right->mUnk_00 + (s64) left->mUnk_04 * right->mUnk_08) >> 12;
    dest->mUnk_04 = ((s64) left->mUnk_00 * right->mUnk_04 + (s64) left->mUnk_04 * right->mUnk_0c) >> 12;
    dest->mUnk_08 = ((s64) left->mUnk_08 * right->mUnk_00 + (s64) left->mUnk_0c * right->mUnk_08) >> 12;
    dest->mUnk_0c = ((s64) left->mUnk_08 * right->mUnk_04 + (s64) left->mUnk_0c * right->mUnk_0c) >> 12;
    dest->mUnk_10 =
        (s32) (((s64) left->mUnk_10 * right->mUnk_00 + (s64) left->mUnk_14 * right->mUnk_08) >> 12) + right->mUnk_10;
    dest->mUnk_14 =
        (s32) (((s64) left->mUnk_10 * right->mUnk_04 + (s64) left->mUnk_14 * right->mUnk_0c) >> 12) + right->mUnk_14;
    if (dest == &temp) {
        *out = temp;
    }
}

void ResetMtxStackTop(void) {
    struct Unk0207bd88T *mtx;

    if (gTranslateOnly != 0) {
        gMtxStack[gMtxStackTop].mUnk_10 = 0;
        gMtxStack[gMtxStackTop].mUnk_14 = 0;
    } else {
        mtx = &gMtxStack[gMtxStackTop];
        mtx->mUnk_00 = 0x1000;
        mtx->mUnk_04 = 0;
        mtx->mUnk_08 = 0;
        mtx->mUnk_0c = 0x1000;
        mtx->mUnk_10 = 0;
        mtx->mUnk_14 = 0;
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
    struct Unk02116cd4 *entry;
    struct Unk0207bd88T *mtx;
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
    MIi_CpuClearFast(-1, gAffineCache[index].mUnk_10, 0x10);
    entry = &gAffineCache[gStackAffineStates[(u16) gMtxStackTop].mCacheIndex];
    if (gTranslateOnly != 0) {
        gTranslationMtx[0].mUnk_10 = gMtxStack[gMtxStackTop].mUnk_10;
        gTranslationMtx[0].mUnk_14 = gMtxStack[gMtxStackTop].mUnk_14;
        mtx = gTranslationMtx;
    } else {
        mtx = &gAffineMtxStack[gMtxStackTop];
    }
    entry->mUnk_00.mUnk_00 = (s32) mtx->mUnk_00;
    entry->mUnk_00.mUnk_04 = mtx->mUnk_04;
    entry->mUnk_00.mUnk_08 = mtx->mUnk_08;
    entry->mUnk_00.mUnk_0c = mtx->mUnk_0c;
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
    struct Unk0207bd88T *mtx;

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
    struct Unk0207bd88T *mtx;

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
    struct Unk0207bd88T *mtx;

    oam = &view->mOam;
    table = GetRendererPaletteTable(gCurrentRenderer);
    if (table != NULL) {
        oam->mAttr2.b.mPaletteNumber = LookupPaletteNumber(table, (u16) GetOamPaletteNumber(oam));
    }
    if (gCurrentRenderer->mOverwriteBits != UNK0202E848_84_0) {
        if (GetOverwriteBits(gCurrentRenderer, UNK0202E848_84_1)) {
            oam->mAttr2.b.mPriority = gCurrentRenderer->mOverwritePriority;
        }
        if (GetOverwriteBits(gCurrentRenderer, UNK0202E848_84_2)) {
            oam->mAttr2.b.mPaletteNumber = gCurrentRenderer->mOverwritePalette;
        }
        if (GetOverwriteBits(gCurrentRenderer, UNK0202E848_84_10)) {
            oam->mAttr2.b.mPaletteNumber = (oam->mAttr2.b.mPaletteNumber + gCurrentRenderer->mPaletteOffset) & 0xf;
        }
        if (GetOverwriteBits(gCurrentRenderer, UNK0202E848_84_4)) {
            if (gCurrentRenderer->mOverwriteMosaic != 0) {
                oam->mAttr01 |= 0x1000;
            } else {
                oam->mAttr01 &= ~0x1000;
            }
        }
        if (GetOverwriteBits(gCurrentRenderer, UNK0202E848_84_8)) {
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
    struct Unk0207bd88T *mtx;

    renderer = gCurrentRenderer;
    surface = renderer->mCurrentSurface;
    if (surface->mUserAfterOamCallback == NULL) {
        return;
    }
    mtx = GetCallbackMtx();
    surface->mUserAfterOamCallback(renderer, surface, cell, index, mtx);
}
