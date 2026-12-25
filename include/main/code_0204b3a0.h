#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0204b3a0Y;
struct Unk0204b79cZ;
struct Unk0204b8b4Z;
struct Unk0204b978X;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0204b3a0Y {
    /* 000 */ struct Unk0210bc6c *mUnk_00[1];
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ s32 pad_08[50];
    /* 0d0 */ struct Unk0210bc6c *mUnk_d0;
    /* 0d4 */ struct Unk0210bc6c *mUnk_d4;
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ struct Unk0210bc6c *mUnk_e4;
    /* 0e8 */ struct Unk0210bc6c *mUnk_e8;
    /* 0ec */ struct Unk0210bc6c *mUnk_ec;
    /* 0f0 */ struct Unk0210bc6c *mUnk_f0;
    /* 0f4 */ struct Unk0210bc6c *mUnk_f4;
    /* 0f8 */ struct Unk0210bc6c *mUnk_f8;
    /* 0fc */ struct Unk0210bc6c *mUnk_fc;
    /* 100 */ struct Unk0210bc6c *mUnk_100;
    /* 104 */ struct Unk0210bc6c *mUnk_104;
    /* 108 */ s32 pad_108[1];
    /* 10c */ struct Unk0210bc6c *mUnk_10c;
};

struct Unk0204b79cZ {
    /* 00 */ s32 pad_00[2];
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c;
    /* 10 */ s32 pad_10[40];
    /* b0 */ struct Unk0210bc6c *mUnk_b0;
    /* b4 */ struct Unk0210bc6c *mUnk_b4;
};

struct Unk0204b8b4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
};

struct Unk0204b978X {
    /* 0 */ struct Unk020226d0 mUnk_00[7];
};

extern struct Unk0204b978X data_020832c8;
extern struct Unk020d34c4 data_0210fbe8;
extern u8 data_0210fc50[];
extern u8 data_0210fcb8[];
extern u8 data_0210fdf0[];
extern u8 data_0210fe58[];

void func_0204b3a0(void);
struct Unk0210bc6c *func_0204b79c(void);
void func_0204b890(void);
void func_0204b8b4(void);
void func_0204b944(void);
void func_0204b978(void);
