#pragma once

#include "types.h"

struct Unk020232a0X;
struct Unk0210bc6c;

struct Unk020232a0X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ void (*mUnk_40)();
    /* 44 */ struct Unk0210bc6c *mUnk_44;
};

extern void (*data_020d4578)();
extern s32 data_020d457c;
extern s32 data_020d4580;
extern s32 data_020d4588;
extern s32 data_020d4594;
extern s32 data_020d4598;

void func_020232a0(void);
