#pragma once

#include "types.h"

struct Unk0203f31cV;
struct Unk0203f31cW;
struct Unk0203f31cY;

struct Unk0203f31cV {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
};

struct Unk0203f31cW {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0203f31cY {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mUnk_1a;
};

extern s16 data_0210ddb0[];
extern u8 data_0210deb8[];

void func_0203f31c(void);
