#pragma once

#include "types.h"

struct Unk0203285cU;
struct Picture;

struct Unk0203285cU {
    /* 00 */ struct Picture *mPictures[56];
    /* e0 */ struct Picture *mStirPicture;
};

void StewCheckStir(void);
