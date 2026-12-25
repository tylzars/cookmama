#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0203cd94X;
struct Unk0203cd94Y;
struct Unk0203cd94Z;
struct Unk020d34c4;

struct Unk0203cd94Z {
    /* 0 */ u8 pad_00[0x2];
};

struct Unk0203cd94Y {
    /* 0 */ struct Unk0203cd94Z mUnk_00[4];
};

struct Unk0203cd94X {
    /* 00 */ struct Unk0203cd94Y mUnk_00[4];
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s32 pad_2c[15];
    /* 68 */ s16 mUnk_68;
    /* 6a */ s16 mUnk_6a;
};

extern struct Unk020d34c4 data_0210d650;
extern struct Unk020d34c4 data_0210d6b8;

void func_0203cd94(void);
