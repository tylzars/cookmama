#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0204de70S;
struct PictureFiles;

struct Unk0204de70S {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
    /* 40 */ u8 pad_40[0x2];
    /* 42 */ s16 mUnk_42;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
};

extern struct PictureFiles data_021103e0;

void func_0204de70(void);
