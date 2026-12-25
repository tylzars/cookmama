#pragma once

#include "types.h"

struct Unk02025208Y;
struct Unk020257d8Z;
struct Unk02025820Z;
struct Unk0210bc6c;

struct Unk02025208Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
};

struct Unk020257d8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ struct Unk0210bc6c *mUnk_24[1];
};

struct Unk02025820Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

extern u8 data_020d4b94[];

void func_02025208(void);
void func_0202544c(void);
void func_0202577c(void);
void func_020257d8(struct Unk020257d8Z *a0);
void func_02025820(struct Unk02025820Z *a0);
void func_02025a3c(void);
