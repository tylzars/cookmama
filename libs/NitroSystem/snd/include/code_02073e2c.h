#pragma once

#include "types.h"
#include "main/code_0202ec14.h"

struct Unk02075e58;
struct Unk02114a14;

struct Unk02114a14 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u8 pad_30[0xc];
    /* 3c */ struct Unk02075e58 mUnk_3c;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
};

extern struct Unk02114a14 sCapParam;

void func_02073e2c(void);
void func_02073f10(s32 a0);
void func_0207400c(void);
