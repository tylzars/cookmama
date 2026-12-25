#pragma once

#include "types.h"

struct Unk02008cf8B;
struct Unk0201b204;
struct Unk0201b420X;
struct Unk0201b420Y;
struct Unk0201b96cY;
struct Unk0201b96cZ;
struct Unk0201b9cc;
struct Unk020d3328;
struct Unk0210bc6c;

struct Unk0201b204 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 (*mUnk_50)();
    /* 54 */ struct Unk0210bc6c *mUnk_54;
};

struct Unk0201b420Y {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0201b420X {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 pad_1c[3];
    /* 28 */ struct Unk02008cf8B *mUnk_28;
    /* 2c */ s32 pad_2c[3];
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 pad_3a[0x2];
    /* 3c */ struct Unk0201b420Y mUnk_3c[1];
};

struct Unk0201b96cZ {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk0201b96cY {
    /* 00 */ s32 pad_00[15];
    /* 3c */ struct Unk0201b96cZ mUnk_3c[1];
};

struct Unk0201b9cc {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

extern s32 data_020d34b4;
extern s32 data_020d34bc;
extern s32 data_020d34c0;
extern u8 data_020d352c[];

void func_0201b204(struct Unk0201b204 *a0);
void func_0201b420(void);
void func_0201b96c(s32 a0);
s32 func_0201b9cc(struct Unk0201b9cc *a0, struct Unk020d3328 *a1);
void func_0201ba0c(void);
void func_0201bdf0(void);
