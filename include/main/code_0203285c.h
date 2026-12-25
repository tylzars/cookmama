#pragma once

#include "types.h"

struct Unk0203285cU;
struct Unk0203285cZ;
struct Unk0210bc6c;

struct Unk0203285cU {
    /* 00 */ struct Unk0210bc6c *mUnk_00[56];
    /* e0 */ struct Unk0210bc6c *mUnk_e0;
};

struct Unk0203285cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mUnk_3e;
};

void func_0203285c(void);
