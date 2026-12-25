#pragma once

#include "types.h"

struct Unk0202692cY;
struct Unk0210bc6c;

struct Unk0202692cY {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[2];
    /* 2c */ struct Unk0210bc6c *mUnk_2c[1];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

extern s32 data_020d4c64;
extern s32 data_020d4c6c;
extern u8 data_020d4ce0[];

void func_0202692c(void);
