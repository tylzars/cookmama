#pragma once

#include "types.h"

struct Unk020098f8;
struct Unk02011714X;
struct Unk02011714Y;
struct Unk02011714Z;
struct Unk02011b80Z;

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

struct Unk02011714Z {
    /* 000 */ s32 pad_00[8];
    /* 020 */ s32 mUnk_20;
    /* 024 */ s32 pad_24[1];
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 pad_34[2];
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[8];
    /* 060 */ s32 mUnk_60;
    /* 064 */ s32 pad_64[7];
    /* 080 */ s32 mUnk_80;
};

struct Unk02011b80Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[3];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[8];
};

extern struct Unk02011714Y *data_02084eac;
extern const char data_02084eb0[];

s32 func_02011714(struct Unk020098f8 *a0, void *a1, u32 a2);
s32 func_02011b80(struct Unk020098f8 *a0);
