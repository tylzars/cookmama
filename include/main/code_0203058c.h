#pragma once

#include "types.h"

struct Unk0203058cZ;
struct Unk020306d0Z;
struct Unk020b0234;
struct Unk0210b1cc;
struct Unk0210bc6c;

struct Unk0203058cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
};

struct Unk020306d0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[4];
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
};

struct Unk020b0234 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0210b1cc {
    /* 000 */ struct Unk0210bc6c *mUnk_00;
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ s32 mUnk_0c;
    /* 010 */ u8 pad_10[0xa0];
    /* 0b0 */ s32 mUnk_b0;
    /* 0b4 */ s32 mUnk_b4;
    /* 0b8 */ u8 pad_b8[0x18];
    /* 0d0 */ struct Unk0210bc6c *mUnk_d0;
    /* 0d4 */ struct Unk0210bc6c *mUnk_d4;
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ struct Unk0210bc6c *mUnk_e4;
    /* 0e8 */ struct Unk0210bc6c *mUnk_e8;
    /* 0ec */ struct Unk0210bc6c *mUnk_ec;
    /* 0f0 */ struct Unk0210bc6c *mUnk_f0;
    /* 0f4 */ u8 pad_f4[0x4];
    /* 0f8 */ struct Unk0210bc6c *mUnk_f8;
    /* 0fc */ struct Unk0210bc6c *mUnk_fc;
    /* 100 */ struct Unk0210bc6c *mUnk_100;
    /* 104 */ u8 pad_104[0x4];
    /* 108 */ struct Unk0210bc6c *mUnk_108;
};

extern struct Unk020b0234 data_020b0234;
extern s32 data_0210b1a0;
extern struct Unk0210bc6c *data_0210b1cc[];

void func_0203058c(void);
void func_020306d0(void);
