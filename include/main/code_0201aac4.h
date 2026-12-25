#pragma once

#include "types.h"

struct Unk0201aac4S;
struct Unk0201aac4W;
struct Unk0201aac4X;
struct Unk0201aac4Y;
struct Unk0201aac4_108;
struct Unk0201aac4_109;
struct Unk0201aac4_110;

struct Unk0201aac4S {
    /* 0 */ s32 pad_00[1];
};

struct Unk0201aac4W {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0201aac4X {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0201aac4Y {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0201aac4_108 {
    /* 0 */ s32 pad_00[1];
};

struct Unk0201aac4_109 {
    /* 00 */ struct Unk0201aac4S mUnk_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[10];
    /* 50 */ struct Unk0201aac4_108 mUnk_50;
};

struct Unk0201aac4_110 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 pad_08[4];
    /* 18 */ s32 mUnk_18;
};

extern u8 data_020d3594[];

void func_0201aac4(void);
