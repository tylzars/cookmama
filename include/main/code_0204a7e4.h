#pragma once

#include "types.h"

struct Unk0204a7e4X;
struct Unk0204a7e4Z;
struct Unk020b9878;
struct Unk020b9878B;

struct Unk0204a7e4X {
    /* 00 */ u8 *mUnk_00[5];
};

struct Unk0204a7e4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
};

struct Unk020b9878B {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk020b9878 {
    /* 0 */ struct Unk020b9878B mUnk_00[20];
};

extern struct Unk0204a7e4X data_02083254;
extern struct Unk0204a7e4X data_02083268;
extern struct Unk0204a7e4X data_0208327c;
extern s16 data_020b94c4[];
extern s16 data_0210faa0;
extern struct Unk020b9878 *data_0210faa4;
extern s16 data_0210fab0[];
extern u8 data_0210fd20[];
extern u8 data_0210fd88[];

void func_0204a7e4(void);
