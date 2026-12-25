#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0204de70;
struct Unk0204de70S;
struct Unk0204de70U;
struct Unk0204de70W;
struct Unk0204de70_108;
struct Unk0204de70_109;
struct Unk0204de70_110;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0204de70S {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
};

struct Unk0204de70U {
    /* 00 */ s32 pad_00[7];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 pad_20[1];
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u16 mUnk_2c;
};

struct Unk0204de70W {
    /* 00 */ struct Unk0210bc6c *mUnk_00[6];
    /* 18 */ struct Unk0210bc6c *mUnk_18;
    /* 1c */ s32 pad_1c[22];
    /* 74 */ struct Unk0204de70 *mUnk_74;
};

struct Unk0204de70_108 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0204de70_109 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0204de70_110 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

extern struct Unk0204de70_109 data_020ba80a[];
extern struct Unk0204de70_110 data_020ba80c[];
extern u8 data_02110334[];
extern struct Unk020d34c4 data_021103e0;

void func_0204de70(void);
