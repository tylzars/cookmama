#pragma once

#include "types.h"

struct Unk0203285cU;
struct Unk0203285cZ;
struct Unk0210bc6c;

struct Unk0203285cU {
    /* 00 */ struct Unk0210bc6c *mPictures[56];
    /* e0 */ struct Unk0210bc6c *mStirPicture;
};

struct Unk0203285cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mShownSetCount;
};

void StewCheckStir(void);
