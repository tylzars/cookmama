#include "oam_and_renderer.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "image_and_palette_proxies.h"
#include "cell_renderer_drawing_and_matrix_stack.h"
#include "graphics/picture.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "background_setup_and_oam_quads.h"
#include "cell_drawing_and_background_setup.h"
#include "registers.h"
#include "oam_size_tables.h"

const struct AffineTransform gIdentityAffine = {0x1000, 0, 0, 0x1000, 0, 0};

static inline u16 GetOamSizeX_inline(s32 attr01) {
    return gOamWidths[(attr01 & 0xc000) >> 0xe].mSizes[(u32) (attr01 & 0xc0000000) >> 0x1e];
}

static inline u16 GetOamSizeY_inline(s32 attr01) {
    return gOamHeights[(attr01 & 0xc000) >> 0xe].mSizes[(u32) (attr01 & 0xc0000000) >> 0x1e];
}

static inline void MulVecMtx22_inline(const struct MtxFx22 *matrix, const struct Vec2Fx *source, struct Vec2Fx *dest) {
    struct Vec2Fx temp;
    struct Vec2Fx *out;

    out = dest;
    if (source == dest) {
        out = &temp;
    }
    out->mX = ((s64) matrix->mYx * source->mY + 0x1000 + (s64) matrix->mXx * source->mX) >> 12;
    out->mY = ((s64) matrix->mYy * source->mY + 0x1000 + (s64) matrix->mXy * source->mX) >> 12;
    if (out == &temp) {
        *dest = temp;
    }
}

static inline s32 GetOamEffect_inline(const struct PackedOam *oam) {
    s32 effect;

    effect = oam->mAttr01 & OAM_ATTR_AFFINE_MASK;
    if (effect == OAM_ATTR_AFFINE_ON || effect == OAM_ATTR_AFFINE_DOUBLE) {
        return effect;
    }
    return effect | (oam->mAttr01 & OAM_ATTR_FLIP_MASK);
}

static inline s32 GetOamShapeAndSize_inline(const struct PackedOam *oam) {
    return oam->mAttr01 & OAM_ATTR_SHAPE_SIZE_MASK;
}

static inline void AdjustOamOrigin_inline(const struct MtxFx22 *matrix, s32 shapeSize, s32 effect, struct Vec2Fx *pos) {
    u32 halfWidth;
    u32 halfHeight;
    s32 offsetX;
    s32 offsetY;

    halfWidth = GetOamSizeX_inline(shapeSize) >> 1;
    halfHeight = GetOamSizeY_inline(shapeSize) >> 1;
    offsetX = halfWidth << 0xc;
    offsetY = halfHeight << 0xc;
    pos->mX += -offsetX + matrix->mXx * halfWidth + matrix->mYx * halfHeight;
    pos->mY += -offsetY + matrix->mXy * halfWidth + matrix->mYy * halfHeight;
    if ((u32) (effect == OAM_ATTR_AFFINE_DOUBLE) != 0) {
        pos->mX -= offsetX;
        pos->mY -= offsetY;
    }
}

void TransformOamByMtx(struct MtxFx22 *matrix, struct PackedOam *oam, struct Vec2Fx *origin) {
    s16 oamX;
    s16 oamY;
    s32 shapeSize;
    s32 effectBits;
    s32 effect;
    struct Vec2Fx pos;

    oamX = (u32) (oam->mAttr01 & OAM_ATTR_X_MASK) >> 0x10;
    if (oamX > 0xff) {
        oamX |= 0xff00;
    }
    pos.mX = oamX << 0xc;
    oamY = oam->mAttr01 & OAM_ATTR_Y_MASK;
    if (oamY > 0x7f) {
        oamY |= 0xff00;
    }
    pos.mY = oamY << 0xc;
    if (GetOamEffect_inline(oam) == OAM_ATTR_AFFINE_DOUBLE) {
        shapeSize = GetOamShapeAndSize_inline(oam);
        pos.mX += GetOamSizeX_inline(shapeSize) << 0xb;
        pos.mY += GetOamSizeY_inline(shapeSize) << 0xb;
    }
    MulVecMtx22_inline(matrix, &pos, &pos);
    if (gCurrentCellRenderer->mAffineMode != 0) {
        effectBits =
            gCurrentCellRenderer->mAffineMode == RENDERER_AFFINE_DOUBLE ? OAM_ATTR_AFFINE_DOUBLE : OAM_ATTR_AFFINE_ON;
        if (effectBits != OAM_ATTR_AFFINE_ON) {
            oam->mAttr01 = (oam->mAttr01 & ~(OAM_ATTR_AFFINE_MASK | OAM_ATTR_AFFINE_INDEX_MASK)) | (u32) effectBits;
        } else {
            oam->mAttr01 = (oam->mAttr01 & ~(OAM_ATTR_AFFINE_MASK | OAM_ATTR_AFFINE_INDEX_MASK)) | effectBits;
        }
    }
    effect = GetOamEffect_inline(oam);
    shapeSize = GetOamShapeAndSize_inline(oam);
    AdjustOamOrigin_inline(matrix, shapeSize, effect, &pos);
    pos.mX += origin->mX;
    pos.mY += origin->mY;
    oam->mAttr01 = (oam->mAttr01 & ~(OAM_ATTR_X_MASK | OAM_ATTR_Y_MASK)) | (pos.mY >> 0xc) & 0xff |
                   (0x1ff & (pos.mX >> 0xc)) << 0x10;
}

void DrawCellOam(struct RendererSurface *surface, NNSG2dCellDataWithBR *cell) {
    struct CellRenderer *renderer;
    struct AffineTransform *affine;
    s32 originX;
    struct CellRenderer *current;
    s32 originY;
    s32 flip;
    s32 charName;
    s32 useAffine;
    u16 index;
    struct PackedOam *oam;
    NNSG2dCellOAMAttrData *attrs;
    NNSG2dCellOAMAttrData *attr;
    void (*before)();
    s32 attr2;
    s32 transform;
    struct CellRenderer *owner;
    struct AffineCacheEntry *cache;
    s32 flipIndex;
    s32 cached;
    s32 affineIndex;
    s32 shapeSize;
    s32 flipH;
    s32 flipV;
    s32 attr01;
    void (*after)();
    struct Vec2Fx origin;
    struct MtxFx22 matrix;
    struct FlippedAffine flipped;

    renderer = gCurrentCellRenderer;
    affine = renderer->mMtx;
    if (!affine) {
        affine = (struct AffineTransform *) &gIdentityAffine;
    }
    originX = affine->mTransX;
    current = gCurrentCellRenderer;
    origin.mX = originX;
    originY = affine->mTransY;
    origin.mY = originY;
    origin.mX = originX - surface->mOrigin.mX;
    origin.mY = originY - surface->mOrigin.mY;
    flip = current->mFlipFlags;
    charName = current->mCharNameBase;
    useAffine = flip == 0 && current->mAffineEntry;
    oam = &renderer->mOam;
    for (index = 0; index < cell->mNumOAMAttrs; index++) {
        gCurrentCellRenderer->mVisible = TRUE;
        attrs = cell->mPOamAttrArray;
        attr = &attrs[index];
        *(u16 *) &oam->mAttr01 = attrs[index].mAttr0;
        ((u16 *) &oam->mAttr01)[1] = attr->mAttr1;
        *(u16 *) &oam->mAttr2 = attr->mAttr2;
        before = surface->mBeforeOamCallback;
        if (before != NULL) {
            before(gCurrentCellRenderer, cell, index);
        }
        if (gCurrentCellRenderer->mVisible != 0) {
            attr2 = oam->mAttr2;
            transform = useAffine;
            oam->mAttr2 = (attr2 & ~0x3ff) | (charName + ((u32) (attr2 << 0x16) >> 0x16)) & 0x3ff;
            if (transform != 0) {
                owner = gCurrentCellRenderer;
                cached = surface->mTarget;
                cache = owner->mAffineEntry;
                flipIndex = ((struct OamAttr01Bits *) oam)->mFlipV << 1 | ((struct OamAttr01Bits *) oam)->mFlipH;
                cached = cache->mAffineIndices[flipIndex].mTargetIndices[cached - 1];
                affineIndex = cached;
                if (cached == AFFINE_INDEX_UNCACHED) {
                    if (flipIndex == 0) {
                        affineIndex = owner->mAddAffineCallback(cache);
                    } else {
                        flipped.mMtx = cache->mMtx;
                        if ((flipIndex & 1) != 0) {
                            flipped.mMtx.mXx = -flipped.mMtx.mXx;
                            flipped.mMtx.mXy = -flipped.mMtx.mXy;
                        }
                        if ((flipIndex & 2) != 0) {
                            flipped.mMtx.mYx = -flipped.mMtx.mYx;
                            flipped.mMtx.mYy = -flipped.mMtx.mYy;
                        }
                        affineIndex = owner->mAddAffineCallback(&flipped);
                    }
                    cache->mAffineIndices[flipIndex].mTargetIndices[surface->mTarget - 1] = affineIndex;
                }
                matrix.mXx = affine->mXx;
                matrix.mXy = affine->mXy;
                matrix.mYx = affine->mYx;
                matrix.mYy = affine->mYy;
                TransformOamByMtx(&matrix, oam, &origin);
            } else {
                affineIndex = OAM_NO_AFFINE_INDEX;
                if (gCurrentCellRenderer->mFlipFlags != 0) {
                    shapeSize = oam->mAttr01 & OAM_ATTR_SHAPE_SIZE_MASK;
                    flipH = (u32) (oam->mAttr01 << 3) >> 0x1f;
                    flipH = IsRendererFlipH(gCurrentCellRenderer) ^ flipH;
                    flipV = (u32) (oam->mAttr01 << 2) >> 0x1f;
                    flipV = IsRendererFlipV(gCurrentCellRenderer) ^ flipV;
                    oam->mAttr01 = oam->mAttr01 & ~0x10000000;
                    oam->mAttr01 = oam->mAttr01 | (flipH << 0x1c);
                    oam->mAttr01 = oam->mAttr01 & ~0x20000000;
                    oam->mAttr01 = oam->mAttr01 | (flipV << 0x1d);
                    if (IsRendererFlipH(gCurrentCellRenderer) != 0) {
                        attr01 = oam->mAttr01;
                        oam->mAttr01 =
                            (attr01 & ~OAM_ATTR_X_MASK) |
                            (-(gOamWidths[(shapeSize & 0xc000) >> 0xe].mSizes[(shapeSize & 0xc0000000) >> 0x1e] +
                               ((u32) (attr01 << 7) >> 0x17)) &
                             0x1ff)
                                << 0x10;
                    }
                    if (IsRendererFlipV(gCurrentCellRenderer) != 0) {
                        *(u8 *) &oam->mAttr01 =
                            -(*(u8 *) &oam->mAttr01 +
                              gOamHeights[(shapeSize & 0xc000) >> 0xe].mSizes[(shapeSize & 0xc0000000) >> 0x1e]);
                    }
                }
                ((struct OamAttr01Bits *) oam)->mX += origin.mX >> 0xc;
                *(u8 *) &oam->mAttr01 = *(u8 *) &oam->mAttr01 + (origin.mY >> 0xc);
            }
            if (gCurrentCellRenderer->mAddOamCallback(oam, affineIndex, 0) != 1) {
                return;
            }
            after = surface->mAfterOamCallback;
            if (after != NULL) {
                after(gCurrentCellRenderer, cell, index);
            }
        }
    }
}

static inline s32 GetOamX_inline(const s32 *attr01) {
    s32 oamX;

    oamX = (u32) (*attr01 << 7) >> 0x17;
    if (oamX > 0xff) {
        oamX = (s16) (oamX | 0xff00);
    }
    return oamX;
}

static inline s32 GetOamY_inline(const s32 *attr01) {
    s32 oamY;

    oamY = *(u8 *) attr01;
    if (oamY > 0x7f) {
        oamY = (s16) (oamY | 0xff00);
    }
    return oamY;
}

void DrawFlippedOamQuad(s32 *oam) {
    s32 shapeSize;
    u16 posX;
    s16 drawX;
    s32 flipH;
    s32 flipV;
    u32 attrH;
    u32 attrV;
    u16 posY;

    G3_LoadMtx43(&gCurrentCellRenderer->mMtxXx);
    if (gCurrentCellRenderer->mFlipFlags != 0) {
        shapeSize = *oam & OAM_ATTR_SHAPE_SIZE_MASK;
        if (IsRendererFlipH(gCurrentCellRenderer) != 0) {
            posX = -(GetOamX_inline(oam) + GetOamSizeX_inline(shapeSize));
        } else {
            posX = GetOamX_inline(oam);
        }
        drawX = posX;
        if (IsRendererFlipV(gCurrentCellRenderer) != 0) {
            posY = -(GetOamY_inline(oam) + GetOamSizeY_inline(shapeSize));
        } else {
            posY = GetOamY_inline(oam);
        }
        attrH = *oam << 3;
        flipH = IsRendererFlipH(gCurrentCellRenderer) ^ (attrH >> 0x1f);
        attrV = *oam << 2;
        flipV = IsRendererFlipV(gCurrentCellRenderer) ^ (attrV >> 0x1f);
        *oam = *oam & ~0x10000000;
        *oam = *oam | (flipH << 0x1c);
        *oam = *oam & ~0x20000000;
        *oam = *oam | (flipV << 0x1d);
        DrawOamQuad(drawX, (s16) posY, -1, oam, (struct TexImageInfo *) &gCurrentCellRenderer->mImageProxy->mWords[3],
                    gCurrentCellRenderer->mCharsAddress, gCurrentCellRenderer->mPaletteAddress);
    } else {
        DrawOamQuad(GetOamX_inline(oam), GetOamY_inline(oam), -1, oam,
                    (struct TexImageInfo *) &gCurrentCellRenderer->mImageProxy->mWords[3],
                    gCurrentCellRenderer->mCharsAddress, gCurrentCellRenderer->mPaletteAddress);
    }
}

void DrawCellQuads(struct RendererSurface *surface, NNSG2dCellDataWithBR *cell) {
    u16 index;
    struct PackedOam *oam;
    NNSG2dCellOAMAttrData *source;

    oam = &gCurrentCellRenderer->mOam;
    for (index = 0; index < cell->mNumOAMAttrs; index++) {
        gCurrentCellRenderer->mVisible = TRUE;
        source = &cell->mPOamAttrArray[index];
        *(u16 *) &oam->mAttr01 = source->mAttr0;
        ((u16 *) &oam->mAttr01)[1] = source->mAttr1;
        *(u16 *) &oam->mAttr2 = source->mAttr2;
        if (surface->mBeforeOamCallback != NULL) {
            surface->mBeforeOamCallback(gCurrentCellRenderer, cell, index);
        }
        if (gCurrentCellRenderer->mVisible != 0) {
            DrawFlippedOamQuad(&oam->mAttr01);
        }
        if (surface->mAfterOamCallback != NULL) {
            surface->mAfterOamCallback(gCurrentCellRenderer, cell, index);
        }
    }
}

void InitCellRenderer(struct CellRenderer *renderer) {
    MIi_CpuClear16(0, renderer, 0x70);
    renderer->mSurface = NULL;
    renderer->mAffineMode = RENDERER_AFFINE_DOUBLE;
    renderer->mImageProxy = NULL;
    renderer->mPaletteProxy = NULL;
    renderer->mFlipFlags = 0;
    renderer->mVisible = TRUE;
    renderer->mAffineEntry = NULL;
}

void SetRendererProxies(struct RendererProxyView *renderer, struct ImageProxy *image, struct PaletteProxy *pltt) {
    renderer->mImageProxy = image;
    renderer->mPaletteProxy = pltt;
}

void SetRendererOamCallbacks(struct CellRenderer *renderer, s32 (*registerOam)(), s32 (*registerAffine)()) {
    renderer->mAddOamCallback = registerOam;
    renderer->mAddAffineCallback = registerAffine;
}

void SetRendererMtx(struct AffineTransform *affine) {
    struct CellRenderer *renderer;

    renderer = gCurrentCellRenderer;
    renderer->mMtx = affine;
    renderer->mMtxXx = affine->mXx;
    renderer->mMtxXy = affine->mXy;
    renderer->mMtxXz = 0;
    renderer->mMtxYx = affine->mYx;
    renderer->mMtxYy = affine->mYy;
    renderer->mMtxYz = 0;
    renderer->mMtxZx = 0;
    renderer->mMtxZy = 0;
    renderer->mMtxZz = 0x1000;
    renderer->mMtxTransX = affine->mTransX;
    renderer->mMtxTransY = affine->mTransY;
    renderer->mMtxTransZ = renderer->mDepth;
}

void SetRendererAffine(struct AffineTransform *affine, struct AffineCacheEntry *cache) {
    struct CellRenderer *renderer;

    renderer = gCurrentCellRenderer;
    renderer->mMtx = affine;
    renderer->mAffineEntry = cache;
}

void SetRendererDepth(struct CellRenderer *renderer, s32 depth) {
    renderer->mDepth = depth;
}

void SetRendererSurface(struct CellRenderer *renderer, struct RendererSurface *surface) {
    renderer->mSurface = surface;
}

BOOL IsRendererFlipH(struct CellRenderer *renderer) {
    return (renderer->mFlipFlags & RENDERER_FLIP_H) != 0;
}

BOOL IsRendererFlipV(struct CellRenderer *renderer) {
    return (renderer->mFlipFlags & RENDERER_FLIP_V) != 0;
}

void SetRendererFlip(struct RendererFlipView *renderer, s32 flipH, s32 flipV) {
    if (flipH != 0) {
        renderer->mFlipFlags = renderer->mFlipFlags | RENDERER_FLIP_H;
    } else {
        renderer->mFlipFlags = renderer->mFlipFlags & ~RENDERER_FLIP_H;
    }
    if (flipV != 0) {
        renderer->mFlipFlags = renderer->mFlipFlags | RENDERER_FLIP_V;
    } else {
        renderer->mFlipFlags = renderer->mFlipFlags & ~RENDERER_FLIP_V;
    }
}

static inline void TranslateMtx_inline(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

void BeginCellRender(struct CellRenderer *renderer) {
    s32 type;
    struct RendererSurface *surface;
    s32 unused;
    struct ImageProxyView *image;
    s32 charAddr;
    void *pltt;
    s32 plttAddr;
    struct ImageProxyView *proxy;
    s32 charName;

    gCurrentCellRenderer = renderer;
    type = renderer->mSurface->mTarget;
    if (type == CELL_SURFACE_3D) {
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_PUSH = 0;
        surface = renderer->mSurface;
        TranslateMtx_inline(-surface->mOrigin.mX, -surface->mOrigin.mY, 0);
        reg_G3_MTX_MODE = 1;
        image = gCurrentCellRenderer->mImageProxy;
        charAddr = HasImageProxyAddress(image, 0) == 0 ? 0 : GetImageProxyAddress(image, 0);
        renderer->mCharsAddress = charAddr;
        pltt = gCurrentCellRenderer->mPaletteProxy;
        plttAddr = HasPaletteProxyAddress(pltt, 0) == 0 ? 0 : GetPaletteProxyAddress(pltt, 0);
        renderer->mPaletteAddress = plttAddr;
        return;
    }
    proxy = renderer->mImageProxy;
    charName = HasImageProxyAddress(proxy, type) == 0 ? 0
                                                      : (u32) GetImageProxyAddress(proxy, type) >>
                                                            ((proxy->mMapping & OBJ_CHAR_BOUNDARY_MASK) >> 0x14) + 5;
    gCurrentCellRenderer->mCharNameBase = charName;
}
