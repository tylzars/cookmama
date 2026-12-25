#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02024c68X;
struct Unk02024f6cY;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02024c68X {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[10];
    /* 50 */ struct Unk0210bc6c *mUnk_50[1];
    /* 54 */ u8 mUnk_54[0x4];
    /* 58 */ u8 mUnk_58[0x4];
    /* 5c */ u8 mUnk_5c[0x4];
};

struct Unk02024f6cY {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

extern struct Unk020d34c4 data_020d464c;
extern u8 data_020d49f4[];
extern u8 data_020d4a5c[];

void func_02024c68(void);
void func_02024e64(s32 a0);
void func_02024f6c(void);
