#pragma once

#include "types.h"

typedef struct {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ void *mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ void *mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ char mUnk_24[0x18];
} Unk02000b4c;

extern Unk02000b4c BuildInfo;
extern u8 data_020c2ec0[];
extern u8 data_020c2ed8[];
