#pragma once

#include "types.h"

struct Unk02028818W;
struct Unk02028818X;
struct Unk02028818Y;
struct Unk02081774;

struct Unk02028818W {
    /* 0 */ s8 mUnk_00;
    /* 1 */ u8 pad_01[0x2];
};

struct Unk02028818X {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ struct Unk02028818W mUnk_02[1];
};

struct Unk02028818Y {
    /* 00 */ u8 pad_00[0xae];
    /* ae */ struct Unk02028818X mUnk_ae;
};

struct Unk02081774 {
    /* 0 */ char *mUnk_00[11];
};

extern struct Unk02081774 data_02081774;
extern u8 data_020d5228[];

void func_02028818(void);
