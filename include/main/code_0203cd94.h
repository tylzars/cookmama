#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0203cd94X;
struct Unk020d34c4;

struct Unk0203cd94X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x20];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mUnk_32[3][4];
    /* 4a */ s16 mUnk_4a[3][4];
    /* 62 */ u8 pad_62[0x6];
    /* 68 */ s16 mUnk_68;
    /* 6a */ s16 mUnk_6a;
};

extern struct Unk020d34c4 data_0210d650;
extern struct Unk020d34c4 data_0210d6b8;

void func_0203cd94(void);
