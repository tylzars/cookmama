#pragma once

#include "types.h"

struct Unk0210bc6c;

struct Unk0201f504Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38[9];
};

extern u8 data_020d400c[];

void func_0201f504(void);
