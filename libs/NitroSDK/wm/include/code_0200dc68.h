#pragma once

#include "types.h"

struct Unk0200dc68Z;

struct Unk0200dc68Z {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u8 mUnk_02[0x2];
    /* 04 */ u8 mUnk_04[0x2];
    /* 06 */ u8 mUnk_06[0x2];
    /* 08 */ u8 mUnk_08[0x4];
    /* 0c */ u8 mUnk_0c[0x4];
    /* 10 */ u8 mUnk_10[0x2];
    /* 12 */ u8 mUnk_12[0x8];
    /* 1a */ u8 mUnk_1a[0x2];
    /* 1c */ u8 mUnk_1c[0x4];
    /* 20 */ u8 mUnk_20[0x2];
    /* 22 */ u8 mUnk_22[0x1a];
    /* 3c */ u8 mUnk_3c[0x4];
    /* 40 */ u8 mUnk_40[0x2];
    /* 42 */ u8 mUnk_42[0x4];
};

extern struct Unk0200dc68Z data_020c55b8;
extern u8 data_020c55cc[];
extern u8 data_020c55dc[];
extern u16 wmInitialized;

void func_0200dc68(s32 a0, s32 a1, s32 a2);
