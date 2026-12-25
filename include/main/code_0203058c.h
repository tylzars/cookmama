#pragma once

#include "types.h"

struct Unk0203058cZ;
struct Unk020306d0Z;
struct Unk020b0234;
struct Unk0210b1cc;
struct Unk0210bc6c;

struct Unk0203058cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
};

struct Unk020306d0Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
};

struct Unk0210b1cc {
    /* 000 */ struct Unk0210bc6c *mUnk_00[67];
};

struct Unk020b0234 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

extern struct Unk020b0234 data_020b0234;
extern s32 data_0210b1a0;
extern struct Unk0210b1cc data_0210b1cc;

void func_0203058c(void);
void func_020306d0(void);
