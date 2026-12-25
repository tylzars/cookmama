#pragma once

#include "types.h"

struct Unk0210bc6c;

struct Unk02020080 {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 pad_14[0xc];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44[10];
};

extern u8 data_020d4228[];

void func_02020080(void);
