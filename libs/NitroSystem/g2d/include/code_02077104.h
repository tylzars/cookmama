#pragma once

#include "types.h"
// Bits of gQuadDrawMask: which parts of the quad records are sent.
#define QUAD_DRAW_ALPHA 1
#define QUAD_DRAW_TEXTURE 2
#define QUAD_DRAW_COLOR 4
#define QUAD_DRAW_SOURCE_RECT 8
#define QUAD_DRAW_FLIP 0x10
#define QUAD_DRAW_PIVOT 0x20
#define QUAD_DRAW_ROTATE_XY 0x40

struct Unk020771b8;
struct Unk020771b8B;
struct ImageQuadSource;
struct Unk020771b8D;

struct Unk020771b8 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 mUnk_0a;
    /* b */ u8 mUnk_0b;
};

struct Unk020771b8B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ struct Unk020771b8D *mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
};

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

enum QuadTexFormat {
    UNK020771B8D_08_0,
    UNK020771B8D_08_1,
    UNK020771B8D_08_2,
    UNK020771B8D_08_3,
    UNK020771B8D_08_4,
};

struct Unk020771b8D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ enum QuadTexFormat mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ s32 mUnk_10;
};

extern s32 gQuadDrawMask;
extern u16 gQuadPolygonId;

void DrawImageQuad(void *quad);
s32 GetQuadDrawMaskBits(s32 bits);
void SetQuadDrawMask(s32 mask);
void SetupOrthoProjection(void);
void DrawImageQuadEx(struct Unk020771b8 *placement, struct Unk020771b8B *texture, struct ImageQuadSource *source);
