#pragma once

#include "types.h"

struct Unk0203285cU;
struct Unk0203285cZ;
struct Picture;

struct Unk0203285cU {
    /* 00 */ struct Picture *mPictures[56];
    /* e0 */ struct Picture *mStirPicture;
};

struct Unk0203285cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mShownSetCount;
};

void StewCheckStir(void);
