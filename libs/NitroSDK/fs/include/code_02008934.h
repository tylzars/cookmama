#pragma once

#include "types.h"

struct Unk020082e8Y;
struct Unk020084d0;
struct Unk02008934Z;
struct Unk02008b50Z;
struct Unk02008c60;
struct Unk02008c60B;
struct Unk02008c60C;
struct Unk02008c60Z;
struct Unk02008d68;
struct Unk02008d9c;
struct Unk02009c90;

struct Unk02008934Z {
    /* 0 */ s32 mUnk_00[3];
};

struct Unk02008b50Z {
    /* 00 */ struct Unk020082e8Y *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14[1];
};

struct Unk02008c60B {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 mUnk_08;
};

struct Unk02008c60C {
    /* 0 */ struct Unk02008c60B mUnk_00;
};

struct Unk02008c60 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ struct Unk020082e8Y *mUnk_08;
    /* 0c */ u8 pad_0c[0x14];
    /* 20 */ struct Unk02008c60B mUnk_20;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ struct Unk02008c60C mUnk_30;
};

struct Unk02008c60Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

s32 func_02008934(void *a0);
s32 func_02008b50(struct Unk02009c90 *a0);
s32 func_02008c60(struct Unk02008c60 *a0);
void func_02008cf8(struct Unk020084d0 *a0);
void func_02008d30(struct Unk020084d0 *a0);
void func_02008d68(struct Unk02008d68 *a0, s32 a1);
void func_02008d9c(struct Unk02008d9c *a0, void *a1, s32 a2);
