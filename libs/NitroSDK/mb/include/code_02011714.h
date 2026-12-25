#pragma once

#include "types.h"

struct Unk020098f8;
struct Unk02011b80Z;

struct Unk02011b80Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[3];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[9];
};

extern u8 data_02084eac[];
extern u8 data_02084eb0[];

s32 func_02011714(struct Unk020098f8 *a0, u8 *a1, u32 a2);
s32 func_02011b80(struct Unk020098f8 *a0);
