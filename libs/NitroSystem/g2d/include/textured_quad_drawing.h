#pragma once

#include "types.h"
#include "background_setup_and_oam_quads.h"
// Bits of gQuadDrawMask: which parts of the quad records are sent.
#define QUAD_DRAW_ALPHA 1
#define QUAD_DRAW_TEXTURE 2
#define QUAD_DRAW_COLOR 4
#define QUAD_DRAW_SOURCE_RECT 8
#define QUAD_DRAW_FLIP 0x10
#define QUAD_DRAW_PIVOT 0x20
#define QUAD_DRAW_ROTATE_XY 0x40

struct ImageQuad;
struct ImageQuadSource;

struct ImageQuadSource {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ s32 mSourceLeft;
    /* 20 */ s32 mSourceTop;
    /* 24 */ s32 mSourceRight;
    /* 28 */ s32 mSourceBottom;
    /* 2c */ s32 mFlipX;
    /* 30 */ s32 mFlipY;
    /* 34 */ s16 mPivotX;
    /* 36 */ s16 mPivotY;
    /* 38 */ u16 mAngleX;
    /* 3a */ u16 mAngleY;
};

extern s32 gQuadDrawMask;
extern u16 gQuadPolygonId;

void DrawImageQuad(void *quad);
s32 GetQuadDrawMaskBits(s32 bits);
void SetQuadDrawMask(s32 mask);
void SetupOrthoProjection(void);
void DrawImageQuadEx(struct ImageQuad *placement, struct ImageQuad *texture, struct ImageQuadSource *source);
