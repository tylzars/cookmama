#pragma once

#include "types.h"
struct Picture;

struct Unk020123bcZ;

struct Unk020123bcZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[7];
};

u32 MBi_ReadIconInfo(const u8 *a0, void *a1, s32 a2);
