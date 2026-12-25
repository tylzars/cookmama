#pragma once

#include "types.h"
#include "code_020091a8.h"

struct Unk020082e8Y;
struct Unk020082e8Z;
struct Unk02008574Z;
struct Unk02009c90;

struct Unk020082e8Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk020082e8Y {
    /* 00 */ s32 pad_00[3];
    /* 0c */ struct Unk020082e8Z mUnk_0c;
    /* 10 */ s32 pad_10[3];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[3];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[6];
    /* 50 */ s32 (*mUnk_50)();
    /* 54 */ s32 (*mUnk_54)();
    /* 58 */ s32 mUnk_58;
};

struct Unk02008574Z {
    /* 00 */ s32 pad_00[1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 pad_08[1];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14[128];
};

struct Unk02009c90 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ struct Unk020082e8Y *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ struct Unk02008574Z *mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[4];
};

extern s32 (*const data_02080a84[9])();

s32 func_020082e8(FSFile *a0, u32 a1);
