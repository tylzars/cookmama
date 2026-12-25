#pragma once

#include "types.h"

struct Unk0207150c;
struct Unk0207150cB;
struct Unk0207150cV;
struct Unk0207150cW;
struct Unk0207150cX;
struct Unk0207150cY;
struct Unk0207150cZ;
struct Unk020716e8Z;
struct Unk02084b84;
struct Unk02084b84B;

struct Unk0207150c {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk0207150cB {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk0207150cV {
    /* 00 */ s32 pad_00[1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 pad_08[1];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 pad_10[1];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk0207150cW {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk02084b84B {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct Unk0207150c *mUnk_08;
    /* c */ struct Unk0207150cB *mUnk_0c;
};

struct Unk0207150cX {
    /* 00 */ struct Unk02084b84B mUnk_00;
    /* 10 */ struct Unk0207150cZ *mUnk_10;
    /* 14 */ struct Unk0207150cY *mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk0207150cY {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk0207150cZ {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk020716e8Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02084b84 {
    /* 0 */ struct Unk02084b84B mUnk_00;
};

extern u8 data_02084b4c[];
extern struct Unk02084b84 data_02084b84;
extern u8 data_020bfeb8[];
extern u8 data_020bfec4[];
extern u8 data_020bfed0[];
extern u8 data_020bfedc[];
extern u8 data_020bfee8[];
extern u8 data_020bfef4[];
extern u8 data_020bff00[];
extern u8 data_020bff0c[];

void func_0207150c(void);
s32 func_020716e8(void);
