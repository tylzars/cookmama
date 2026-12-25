#pragma once

#include "types.h"

struct Unk0202e6ac;
struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk0206c5e8W;
struct Unk0206c5e8X;

struct Unk0202e6ac {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0202f35c {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ struct Unk0202f35c *mUnk_04;
    /* 08 */ struct Unk0202f35c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 *mUnk_1c;
    /* 20 */ struct Unk0206c5e8W *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 *mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ s16 *mUnk_34;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u8 pad_3a[0x2e];
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
};

struct Unk020552c0Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u8 pad_0c[0xe];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c5e8X {
    /* 0 */ s32 (*mUnk_00)();
};

struct Unk0206c5e8W {
    /* 00 */ struct Unk0206c5e8X mUnk_00[12];
    /* 30 */ struct Unk020552c0Z *mUnk_30;
    /* 34 */ struct Unk020552c0Z *mUnk_34;
    /* 38 */ s32 pad_38[2];
    /* 40 */ s32 mUnk_40;
};

extern u8 data_0210aca0[];
extern u16 data_0210adb0;

s32 func_02000b44(s32 a0);
s32 func_02000b48(s32 a0);
void main(void);
