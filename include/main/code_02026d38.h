#pragma once

#include "types.h"

struct Unk02026d38V;
struct Unk02026d38W;
struct Unk02026d38X;
struct Unk02026d38Y;
struct Unk0210bc6c;

struct Unk02026d38W {
    /* 0 */ s32 pad_00[1];
};

struct Unk02026d38V {
    /* 00 */ struct Unk02026d38W mUnk_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ s32 pad_48[8];
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
};

struct Unk02026d38X {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk02026d38Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

extern u8 data_020d4d48[];
extern u8 data_020d4e18[];

void func_02026d38(void);
