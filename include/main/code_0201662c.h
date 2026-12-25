#pragma once

#include "types.h"

struct Unk020c6274B;

struct Unk020c6274B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
};

extern struct Unk020c6274B *data_020c6274;
extern u16 data_020c6294[];
extern void (*__sinit__[])(void);

void func_0201662c(void);
void func_0201665c(s32 a0);
s32 func_02016684(void);
