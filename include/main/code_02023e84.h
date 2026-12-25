#pragma once

#include "types.h"

struct Unk02023e84Y;
struct Unk020241f0;
struct Unk0210bc6c;

struct Unk02023e84Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[8];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
};

struct Unk020241f0 {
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
    /* 4c */ s16 mUnk_4c;
    /* 4e */ s16 mUnk_4e;
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ u8 mUnk_58[0x4];
    /* 5c */ u8 mUnk_5c[0x4];
};

extern u8 data_020d4b2c[];

void func_02023e84(void);
void func_020241f0(struct Unk020241f0 *a0);
void func_02024340(struct Unk020241f0 *a0);
