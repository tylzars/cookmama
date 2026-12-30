#include "textured_quad_drawing.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "graphics/picture.h"
#include "background_setup_and_oam_quads.h"
#include "registers.h"
#include "fixed_arctangent.h"

u16 gQuadPolygonId;

static inline void SendTranslation(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void SendScale(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

static inline void SendTextureParam(enum QuadTexFormat format, s32 topBits, s32 sizeS, s32 sizeT, s32 color0Transparent,
                                    u32 address) {
    reg_G3_TEXIMAGE_PARAM = (address >> 3) | (format << 0x1a) | (topBits << 0x1e) | (sizeS << 0x14) | (sizeT << 0x17) |
                            (color0Transparent << 0x1d);
}

static inline void SendPaletteBase(u32 address, enum QuadTexFormat format) {
    reg_G3_TEXPLTT_BASE = address >> (4 - (format == UNK020771B8D_08_2));
}

static inline void SendTexCoord(u16 coordS, u16 coordT) {
    reg_G3_TEXCOORD = coordS | (coordT << 0x10);
}

static inline void SendVertex(u32 packed) {
    reg_G3_VTX_10 = packed;
}

static inline void DrawQuad(s16 left, s16 top, s16 right, s16 bottom) {
    reg_G3_BEGIN_VTXS = 1;
    SendTexCoord(left, bottom);
    SendVertex(0x83e0);
    SendTexCoord(right, bottom);
    SendVertex(0x8020);
    SendTexCoord(right, top);
    SendVertex(0xf8020);
    SendTexCoord(left, top);
    SendVertex(0xf83e0);
    reg_G3_END_VTXS = 0;
}

void DrawImageQuadEx(struct ImageQuad *placement, struct ImageQuad *texture, struct ImageQuadSource *source) {
    s32 left = 0;
    s32 right = placement->mWidth << 0xc;
    s32 top = 0;
    s32 bottom = placement->mHeight << 0xc;

    if (GetQuadDrawMaskBits(QUAD_DRAW_SOURCE_RECT) != 0) {
        left = source->mSourceLeft;
        right = source->mSourceRight;
        top = source->mSourceTop;
        bottom = source->mSourceBottom;
    }
    if (GetQuadDrawMaskBits(QUAD_DRAW_FLIP) != 0) {
        if (source->mFlipX != 0) {
            s32 swapX = left;
            left = right;
            right = swapX;
        }
        if (source->mFlipY != 0) {
            s32 swapY = top;
            top = bottom;
            bottom = swapY;
        }
    }
    SendTranslation(placement->mX + (placement->mWidth >> 1) << 0xc, placement->mY + (placement->mHeight >> 1) << 0xc,
                    placement->mDepth << 0xc);
    if (GetQuadDrawMaskBits(QUAD_DRAW_PIVOT) != 0) {
        SendTranslation(source->mPivotX << 0xc, source->mPivotY << 0xc, 0);
    }
    if (GetQuadDrawMaskBits(QUAD_DRAW_ROTATE_XY) != 0) {
        MultRotationX(FX_SinIdx(source->mAngleX), FX_CosIdx(source->mAngleX));
        MultRotationY(FX_SinIdx(source->mAngleY), FX_CosIdx(source->mAngleY));
    }
    G3_RotZ(FX_SinIdx(placement->mAngle), FX_CosIdx(placement->mAngle));
    if (GetQuadDrawMaskBits(QUAD_DRAW_PIVOT) != 0) {
        SendTranslation(-source->mPivotX << 0xc, -source->mPivotY << 0xc, 0);
    }
    SendScale(placement->mWidth << 0xc, placement->mHeight << 0xc, 0x1000);
    if (GetQuadDrawMaskBits(QUAD_DRAW_TEXTURE) != 0) {
        struct TexImageInfo *image = texture->mImage;

        if (image != NULL) {
            SendTextureParam(image->mTexFormat, 1, image->mSizeS, image->mSizeT, image->mColor0Transparent,
                             texture->mImageAddress);
            if ((u32) (image->mTexFormat - 2) <= 2) {
                SendPaletteBase(texture->mPaletteAddress + (texture->mPaletteNumber << 5), image->mTexFormat);
            }
        }
    }
    if (GetQuadDrawMaskBits(QUAD_DRAW_ALPHA) != 0) {
        if (placement->mAlpha == 0) {
            return;
        }
        reg_G3_POLYGON_ATTR = (gQuadPolygonId << 0x18) | 0xc0 | (placement->mAlpha << 0x10);
    }
    if (GetQuadDrawMaskBits(QUAD_DRAW_COLOR) != 0) {
        reg_G3_COLOR = texture->mColor;
    }
    DrawQuad(left >> 8, top >> 8, right >> 8, bottom >> 8);
}

s32 gQuadDrawMask;

void SetupOrthoProjection(void) {
    reg_G3_VIEWPORT = 0xbfff0000;
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, NULL);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_MODE = 1;
}

void SetQuadDrawMask(s32 mask) {
    gQuadDrawMask = mask;
}

s32 GetQuadDrawMaskBits(s32 bits) {
    return gQuadDrawMask & bits;
}

void DrawImageQuad(void *quad) {
    DrawImageQuadEx(quad, quad, quad);
}
