#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02021928Z;
struct Unk020226d0;
struct Unk02081298;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02021928Z {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
};

struct Unk02081298 {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

extern struct Unk02081298 data_02081298;
extern u8 data_020ae538[];
extern struct Unk020d34c4 data_020d44a8;

void func_02021928(struct Unk02021928Z *a0);
void func_020219f4(void);
void func_02021ae8(struct Unk02021928Z *a0);
