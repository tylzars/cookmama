#pragma once

#include "types.h"

struct Unk020b4cf4;
struct Unk020b5354;
struct Unk020b5354B;

struct Unk020b4cf4 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ s16 mUnk_0a;
    /* c */ s16 mUnk_0c;
    /* e */ u8 pad_0e[0x2];
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
    /* 18 */ u8 pad_18[0xc];
};

struct Unk020b5354B {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 mUnk_04;
};

struct Unk020b5354 {
    /* 0 */ struct Unk020b5354B mUnk_00[20];
};

extern s16 data_020b4818[];
extern s16 data_020b4938[];
extern u8 *data_020b4ea4[5][12][5];
extern struct Unk020b4cf4 *data_0210bc74;
extern struct Unk020b5354 *data_0210bc88;
extern s16 data_0210bc8c[];
extern struct PictureFiles data_0210bf0c;
extern struct PictureFiles data_0210bf74;

void func_020352f4(void);
