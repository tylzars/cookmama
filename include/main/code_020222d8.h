#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020222d8Z;
struct Unk020225acZ;
struct Unk0202262cW;
struct PictureFileNames;
struct Unk0202274c;
struct Unk020227c4X;
struct Unk020227c4Y;
struct Unk020228b4Y;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk020222d8Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk020225acZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0202262cW {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x7];
    /* 8 */ u8 mUnk_08;
    /* 9 */ u8 pad_09[0xf];
};

struct Unk020227c4Y {
    /* 0 */ u8 mUnk_00;
    /* 1 */ s8 mUnk_01;
};

struct Unk020227c4X {
    /* 0 */ s32 pad_00[3];
    /* c */ struct Unk020227c4Y mUnk_0c[1];
};

struct Unk020228b4Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

extern s32 data_020d4590;
extern s32 data_020d45a4;
extern struct PictureFiles data_020d471c[6];

void func_020222d8(void);
void func_020225ac(void);
s32 func_0202262c(s32 a0);
s32 func_020226d0(struct PictureFileNames *a0, s32 a1);
void func_0202274c(struct Unk0202274c *a0, s32 a1);
s32 func_020227c4(s32 a0, s32 a1);
void func_020228b4(void);
