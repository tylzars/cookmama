#pragma once

#include "types.h"

struct Unk02012ed8;
struct Unk02084ec4B;

struct Unk02012ed8 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ u16 mUnk_02[1];
};

struct Unk02084ec4B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 mUnk_02[0x4];
};

extern struct Unk02084ec4B *data_02084ec4;

s32 func_02012ed8(s32 a0, struct Unk02012ed8 *a1, s32 a2, s32 a3, s32 a4);
