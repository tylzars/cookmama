#pragma once

#include "types.h"

struct Unk02022cdcX;
struct Unk0210bc6c;

struct Unk02022cdcX {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

extern s32 data_020d458c;
extern s32 data_020d459c;
extern s32 data_020d45a0;
extern s16 data_020d45a8[];

void func_02022cdc(void);
void *func_0202304c(s32 a0);
