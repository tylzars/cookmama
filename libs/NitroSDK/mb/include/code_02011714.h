#pragma once

#include "types.h"

struct Unk020098f8;
struct Unk02011714X;
struct Unk02011714Y;

struct Unk02011714X {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 pad_0c[1];
};

struct Unk02011714Y {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

extern struct Unk02011714Y *data_02084eac;
extern const char data_02084eb0[];

s32 func_02011714(struct Unk020098f8 *a0, void *a1, u32 a2);
s32 func_02011b80(struct Unk020098f8 *a0);
