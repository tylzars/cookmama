#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0201aac4_109;
struct Unk0210bc6c;

struct Unk0201aac4_109 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28[5];
    /* 3c */ s32 mUnk_3c[5];
    /* 50 */ struct Unk0210bc6c *mUnk_50[5];
};

extern struct PictureFiles data_020d3594;

void func_0201aac4(void);
