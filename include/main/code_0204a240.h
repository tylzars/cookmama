#pragma once

#include "types.h"

struct Unk0204a240U;
struct Unk0204a240X;
struct Unk0204a240Y;
struct Unk0204a5b4V;
struct Unk0204a5b4W;
struct Unk0204a5b4Z;
struct Unk0210bc6c;

struct Unk0204a240U {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0204a240X *mUnk_04;
    /* 08 */ s32 pad_08[50];
    /* d0 */ struct Unk0204a240Y *mUnk_d0;
};

struct Unk0204a240X {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk0204a240Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk0204a5b4V {
    /* 00 */ s32 pad_00[52];
    /* d0 */ struct Unk0204a5b4W *mUnk_d0;
};

struct Unk0204a5b4W {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0204a5b4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mUnk_3e;
};

extern s32 data_0210faa8;
extern s32 data_0210faac;
extern u8 data_0210fbcc[];

void func_0204a240(void);
void func_0204a3c8(void);
void func_0204a5b4(void);
