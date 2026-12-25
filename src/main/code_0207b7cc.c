#include "main/code_0207b7cc.h"
#include "code_020015b0.h"
#include "code_020066a0.h"
#include "code_020781c0.h"
#include "code_02078f20.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207aba8.h"
#include "registers.h"

const struct Unk0207bd88T gIdentityAffine = {0x1000, 0, 0, 0x1000, 0, 0};

static inline u16 GetOamSizeX_inline(s32 attr01) {
    return gOamWidths[(attr01 & 0xc000) >> 0xe].mUnk_00[(u32) (attr01 & 0xc0000000) >> 0x1e];
}

static inline u16 GetOamSizeY_inline(s32 attr01) {
    return gOamHeights[(attr01 & 0xc000) >> 0xe].mUnk_00[(u32) (attr01 & 0xc0000000) >> 0x1e];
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

static inline s32 GetOamEffect_inline(const struct Unk0207bd88S *oam) {
    s32 effect;

    effect = oam->mUnk_00 & 0x300;
    if (effect == 0x100 || effect == 0x300) {
        return effect;
    }
    return effect | (oam->mUnk_00 & 0x30000000);
}

static inline s32 GetOamShapeAndSize_inline(const struct Unk0207bd88S *oam) {
    return oam->mUnk_00 & 0xc000c000;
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
    if ((u32) (effect == 0x300) != 0) {
        pos->mX -= offsetX;
        pos->mY -= offsetY;
    }
}

void TransformOamByMtx(struct MtxFx22 *matrix, struct Unk0207bd88S *oam, struct Vec2Fx *origin) {
    s16 oamX;
    s16 oamY;
    s32 shapeSize;
    s32 effectBits;
    s32 effect;
    struct Vec2Fx pos;

    oamX = (u32) (oam->mUnk_00 & 0x1ff0000) >> 0x10;
    if (oamX > 0xff) {
        oamX |= 0xff00;
    }
    pos.mX = oamX << 0xc;
    oamY = oam->mUnk_00 & 0xff;
    if (oamY > 0x7f) {
        oamY |= 0xff00;
    }
    pos.mY = oamY << 0xc;
    if (GetOamEffect_inline(oam) == 0x300) {
        shapeSize = GetOamShapeAndSize_inline(oam);
        pos.mX += GetOamSizeX_inline(shapeSize) << 0xb;
        pos.mY += GetOamSizeY_inline(shapeSize) << 0xb;
    }
    MulVecMtx22_inline(matrix, &pos, &pos);
    if (gCurrentCellRenderer->mUnk_04 != 0) {
        effectBits = gCurrentCellRenderer->mUnk_04 == 2 ? 0x300 : 0x100;
        if (effectBits != 0x100) {
            oam->mUnk_00 = (oam->mUnk_00 & 0xc1fffcff) | (u32) effectBits;
        } else {
            oam->mUnk_00 = (oam->mUnk_00 & 0xc1fffcff) | effectBits;
        }
    }
    effect = GetOamEffect_inline(oam);
    shapeSize = GetOamShapeAndSize_inline(oam);
    AdjustOamOrigin_inline(matrix, shapeSize, effect, &pos);
    pos.mX += origin->mX;
    pos.mY += origin->mY;
    oam->mUnk_00 = (oam->mUnk_00 & 0xfe00ff00) | (pos.mY >> 0xc) & 0xff | (0x1ff & (pos.mX >> 0xc)) << 0x10;
}

void DrawCellOam(struct Unk0202e848B *surface, struct Unk0207bd88X *cell) {
    struct Unk0202e848 *renderer;
    struct Unk0207bd88T *affine;
    s32 originX;
    struct Unk0202e848 *current;
    s32 originY;
    s32 flip;
    s32 charName;
    s32 useAffine;
    u16 index;
    struct Unk0207bd88S *oam;
    struct Unk0207bd88Y *attrs;
    struct Unk0207bd88Y *attr;
    void (*before)();
    s32 attr2;
    s32 transform;
    struct Unk0202e848 *owner;
    struct Unk02116cd4 *cache;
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
    struct Unk0207bd88_111 flipped;

    renderer = gCurrentCellRenderer;
    affine = renderer->mUnk_2c;
    if (!affine) {
        affine = (struct Unk0207bd88T *) &gIdentityAffine;
    }
    originX = affine->mUnk_10;
    current = gCurrentCellRenderer;
    origin.mX = originX;
    originY = affine->mUnk_14;
    origin.mY = originY;
    origin.mX = originX - surface->mUnk_00.mUnk_00;
    origin.mY = originY - surface->mUnk_00.mUnk_04;
    flip = current->mUnk_24;
    charName = current->mUnk_10;
    useAffine = flip == 0 && current->mUnk_28;
    oam = &renderer->mUnk_38;
    for (index = 0; index < cell->mUnk_00; index++) {
        gCurrentCellRenderer->mUnk_30 = 1;
        attrs = cell->mUnk_04;
        attr = &attrs[index];
        *(u16 *) &oam->mUnk_00 = attrs[index].mUnk_00;
        *(u16 *) ((u8 *) oam + 2) = attr->mUnk_02;
        *(u16 *) &oam->mUnk_04 = attr->mUnk_04;
        before = surface->mUnk_20;
        if (before != NULL) {
            before(gCurrentCellRenderer, cell, index);
        }
        if (gCurrentCellRenderer->mUnk_30 != 0) {
            attr2 = oam->mUnk_04;
            transform = useAffine;
            oam->mUnk_04 = (attr2 & ~0x3ff) | (charName + ((u32) (attr2 << 0x16) >> 0x16)) & 0x3ff;
            if (transform != 0) {
                owner = gCurrentCellRenderer;
                cached = surface->mUnk_14;
                cache = owner->mUnk_28;
                flipIndex = ((struct OamAttr01Bits *) oam)->mFlipV << 1 | ((struct OamAttr01Bits *) oam)->mFlipH;
                cached = cache->mUnk_10[flipIndex].mUnk_00[cached - 1];
                affineIndex = cached;
                if (cached == 0xffff) {
                    if (flipIndex == 0) {
                        affineIndex = owner->mUnk_20(cache);
                    } else {
                        flipped.mUnk_00 = cache->mUnk_00;
                        if ((flipIndex & 1) != 0) {
                            flipped.mUnk_00.mUnk_00 = -flipped.mUnk_00.mUnk_00;
                            flipped.mUnk_00.mUnk_04 = -flipped.mUnk_00.mUnk_04;
                        }
                        if ((flipIndex & 2) != 0) {
                            flipped.mUnk_00.mUnk_08 = -flipped.mUnk_00.mUnk_08;
                            flipped.mUnk_00.mUnk_0c = -flipped.mUnk_00.mUnk_0c;
                        }
                        affineIndex = owner->mUnk_20(&flipped);
                    }
                    cache->mUnk_10[flipIndex].mUnk_00[surface->mUnk_14 - 1] = affineIndex;
                }
                matrix.mXx = affine->mUnk_00;
                matrix.mXy = affine->mUnk_04;
                matrix.mYx = affine->mUnk_08;
                matrix.mYy = affine->mUnk_0c;
                TransformOamByMtx(&matrix, oam, &origin);
            } else {
                affineIndex = 0xfffe;
                if (gCurrentCellRenderer->mUnk_24 != 0) {
                    shapeSize = oam->mUnk_00 & 0xc000c000;
                    flipH = (u32) (oam->mUnk_00 << 3) >> 0x1f;
                    flipH = IsRendererFlipH(gCurrentCellRenderer) ^ flipH;
                    flipV = (u32) (oam->mUnk_00 << 2) >> 0x1f;
                    flipV = IsRendererFlipV(gCurrentCellRenderer) ^ flipV;
                    oam->mUnk_00 = oam->mUnk_00 & ~0x10000000;
                    oam->mUnk_00 = oam->mUnk_00 | (flipH << 0x1c);
                    oam->mUnk_00 = oam->mUnk_00 & ~0x20000000;
                    oam->mUnk_00 = oam->mUnk_00 | (flipV << 0x1d);
                    if (IsRendererFlipH(gCurrentCellRenderer) != 0) {
                        attr01 = oam->mUnk_00;
                        oam->mUnk_00 =
                            (attr01 & 0xfe00ffff) |
                            (-(gOamWidths[(shapeSize & 0xc000) >> 0xe].mUnk_00[(shapeSize & 0xc0000000) >> 0x1e] +
                               ((u32) (attr01 << 7) >> 0x17)) &
                             0x1ff)
                                << 0x10;
                    }
                    if (IsRendererFlipV(gCurrentCellRenderer) != 0) {
                        *(u8 *) &oam->mUnk_00 =
                            -(*(u8 *) &oam->mUnk_00 +
                              gOamHeights[(shapeSize & 0xc000) >> 0xe].mUnk_00[(shapeSize & 0xc0000000) >> 0x1e]);
                    }
                }
                ((struct OamAttr01Bits *) oam)->mX += origin.mX >> 0xc;
                *(u8 *) &oam->mUnk_00 = *(u8 *) &oam->mUnk_00 + (origin.mY >> 0xc);
            }
            if (gCurrentCellRenderer->mUnk_1c(oam, affineIndex, 0) != 1) {
                return;
            }
            after = surface->mUnk_24;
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

    G3_LoadMtx43(&gCurrentCellRenderer->mUnk_40);
    if (gCurrentCellRenderer->mUnk_24 != 0) {
        shapeSize = *oam & 0xc000c000;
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
        DrawOamQuad(drawX, (s16) posY, -1, oam, (struct TexImageInfo *) &gCurrentCellRenderer->mUnk_08->mUnk_00[3],
                    gCurrentCellRenderer->mUnk_14, gCurrentCellRenderer->mUnk_18);
    } else {
        DrawOamQuad(GetOamX_inline(oam), GetOamY_inline(oam), -1, oam,
                    (struct TexImageInfo *) &gCurrentCellRenderer->mUnk_08->mUnk_00[3], gCurrentCellRenderer->mUnk_14,
                    gCurrentCellRenderer->mUnk_18);
    }
}

void DrawCellQuads(struct Unk0202e848B *surface, struct Unk0207bd88X *cell) {
    u16 index;
    struct Unk0207bd88S *oam;
    struct Unk0207bd88Y *source;

    oam = &gCurrentCellRenderer->mUnk_38;
    for (index = 0; index < cell->mUnk_00; index++) {
        gCurrentCellRenderer->mUnk_30 = 1;
        source = &cell->mUnk_04[index];
        *(u16 *) &oam->mUnk_00 = source->mUnk_00;
        *(u16 *) ((u8 *) oam + 2) = source->mUnk_02;
        *(u16 *) &oam->mUnk_04 = source->mUnk_04;
        if (surface->mUnk_20 != NULL) {
            surface->mUnk_20(gCurrentCellRenderer, cell, index);
        }
        if (gCurrentCellRenderer->mUnk_30 != 0) {
            DrawFlippedOamQuad(&oam->mUnk_00);
        }
        if (surface->mUnk_24 != NULL) {
            surface->mUnk_24(gCurrentCellRenderer, cell, index);
        }
    }
}

void InitCellRenderer(struct Unk0202e848 *renderer) {
    MIi_CpuClear16(0, renderer, 0x70);
    renderer->mUnk_00 = NULL;
    renderer->mUnk_04 = 2;
    renderer->mUnk_08 = NULL;
    renderer->mUnk_0c = NULL;
    renderer->mUnk_24 = 0;
    renderer->mUnk_30 = 1;
    renderer->mUnk_28 = NULL;
}

void SetRendererProxies(struct Unk0207ba00 *renderer, struct Unk020781c0B *image, struct Unk020780bcB *pltt) {
    renderer->mUnk_08 = image;
    renderer->mUnk_0c = pltt;
}

void SetRendererOamCallbacks(struct Unk0202e848 *renderer, s32 (*registerOam)(), s32 (*registerAffine)()) {
    renderer->mUnk_1c = registerOam;
    renderer->mUnk_20 = registerAffine;
}

void SetRendererMtx(struct Unk0207bd88T *affine) {
    struct Unk0202e848 *renderer;

    renderer = gCurrentCellRenderer;
    renderer->mUnk_2c = affine;
    renderer->mUnk_40 = affine->mUnk_00;
    renderer->mUnk_44 = affine->mUnk_04;
    renderer->mUnk_48 = 0;
    renderer->mUnk_4c = affine->mUnk_08;
    renderer->mUnk_50 = affine->mUnk_0c;
    renderer->mUnk_54 = 0;
    renderer->mUnk_58 = 0;
    renderer->mUnk_5c = 0;
    renderer->mUnk_60 = 0x1000;
    renderer->mUnk_64 = affine->mUnk_10;
    renderer->mUnk_68 = affine->mUnk_14;
    renderer->mUnk_6c = renderer->mUnk_34;
}

void SetRendererAffine(struct Unk0207bd88T *affine, struct Unk02116cd4 *cache) {
    struct Unk0202e848 *renderer;

    renderer = gCurrentCellRenderer;
    renderer->mUnk_2c = affine;
    renderer->mUnk_28 = cache;
}

void SetRendererDepth(struct Unk0202e848 *renderer, s32 depth) {
    renderer->mUnk_34 = depth;
}

void SetRendererSurface(struct Unk0202e848 *renderer, struct Unk0202e848B *surface) {
    renderer->mUnk_00 = surface;
}

BOOL IsRendererFlipH(struct Unk0202e848 *renderer) {
    return (renderer->mUnk_24 & 1) != 0;
}

BOOL IsRendererFlipV(struct Unk0202e848 *renderer) {
    return (renderer->mUnk_24 & 2) != 0;
}

void SetRendererFlip(struct Unk0207b900 *renderer, s32 flipH, s32 flipV) {
    if (flipH != 0) {
        renderer->mUnk_24 = renderer->mUnk_24 | 1;
    } else {
        renderer->mUnk_24 = renderer->mUnk_24 & ~1;
    }
    if (flipV != 0) {
        renderer->mUnk_24 = renderer->mUnk_24 | 2;
    } else {
        renderer->mUnk_24 = renderer->mUnk_24 & ~2;
    }
}

static inline void TranslateMtx_inline(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

void BeginCellRender(struct Unk0202e848 *renderer) {
    s32 type;
    struct Unk0202e848B *surface;
    s32 v3;
    struct Unk02078888 *image;
    s32 charAddr;
    void *pltt;
    s32 plttAddr;
    struct Unk02078888 *proxy;
    s32 charName;

    gCurrentCellRenderer = renderer;
    type = renderer->mUnk_00->mUnk_14;
    if (type == 0) {
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_PUSH = 0;
        surface = renderer->mUnk_00;
        TranslateMtx_inline(-surface->mUnk_00.mUnk_00, -surface->mUnk_00.mUnk_04, 0);
        reg_G3_MTX_MODE = 1;
        image = gCurrentCellRenderer->mUnk_08;
        charAddr = func_02078888(image, 0) == 0 ? 0 : func_020788a0(image, 0);
        renderer->mUnk_14 = charAddr;
        pltt = gCurrentCellRenderer->mUnk_0c;
        plttAddr = func_02078834(pltt, 0) == 0 ? 0 : func_02078850(pltt, 0);
        renderer->mUnk_18 = plttAddr;
        return;
    }
    proxy = renderer->mUnk_08;
    charName = func_02078888(proxy, type) == 0
                   ? 0
                   : (u32) func_020788a0(proxy, type) >> ((proxy->mUnk_20 & 0x700000) >> 0x14) + 5;
    gCurrentCellRenderer->mUnk_10 = charName;
}
