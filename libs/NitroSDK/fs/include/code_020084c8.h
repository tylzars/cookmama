#pragma once

#include "types.h"

struct Unk020082e8Y;
struct Unk020084d0;
struct Unk020084f8Y;
struct Unk020084f8Z;
struct Unk02008574;
struct Unk02008574C;
struct Unk02008574Z;
struct Unk02008cf8B;
struct Unk02008d68;
struct Unk02008d9c;
struct Unk02009c90;

struct Unk020084d0 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ struct Unk02008cf8B *mUnk_08;
    /* 0c */ u8 pad_0c[0x14];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk020084f8Y {
    /* 0 */ struct Unk020082e8Y *mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[1];
};

struct Unk020084f8Z {
    /* 0 */ struct Unk02008574Z *mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk02008574C {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u32 mUnk_04;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02008574 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u32 *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0x10];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 pad_26[0xa];
    /* 30 */ struct Unk02008574C mUnk_30;
};

struct Unk02008cf8B {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[1];
    /* 08 */ s32 (*mUnk_08)();
    /* 0c */ s32 pad_0c[2];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 (*mUnk_1c)();
    /* 20 */ s32 pad_20[10];
    /* 48 */ s32 (*mUnk_48)();
    /* 4c */ s32 (*mUnk_4c)();
};

struct Unk02008d68 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0x20];
    /* 30 */ s32 mUnk_30;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ s32 mUnk_38;
};

struct Unk02008d9c {
    /* 0 */ struct Unk020082e8Y *mUnk_00;
    /* 4 */ s32 mUnk_04;
};

extern u8 data_02084e9c[];
void MI_CpuCopy8(const void *, void *, u32);

s32 func_020084c8(void);
s32 func_020084d0(struct Unk020084d0 *a0);
s32 func_020084f8(struct Unk02009c90 *a0);
s32 func_02008574(struct Unk02008574 *a0);
