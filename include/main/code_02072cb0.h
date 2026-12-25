#pragma once

#include "types.h"
#include "main/code_020717b0.h"

struct Unk020722b8S;
struct Unk020722b8T;
struct Unk02072cb0Z;
struct Unk02072e2cX;
struct Unk02072e2cY;
struct Unk02072e2cZ;
struct Unk02072f10W;
struct Unk02072f10X;

struct Unk02072cb0Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk02072e2cZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk02072e2cX {
    /* 0 */ struct Unk02072e2cZ mUnk_00;
};

struct Unk02072e2cY {
    /* 00 */ struct Unk02072e2cZ mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02072f10W {
    /* 00 */ s32 mUnk_00[1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[1];
};

struct Unk02072f10X {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

extern struct Unk02072f10X data_02084c24;
extern struct Unk02072e2cX data_02084c38;
extern u8 data_02084c54[];
extern struct Unk020722b8T *data_020c18ac[];
extern struct Unk020722b8S data_020c23e8[];
extern u8 data_020c2aa8[];
extern u8 data_020c2ab4[];
extern u8 data_020c2ac0[];
extern u8 data_020c2acc[];
extern u8 data_020c2ad8[];
extern u8 data_020c2ae4[];
extern u8 data_020c2af0[];

void func_02072cb0(void);
s32 func_02072e2c(void);
void func_02072eb4(void);
void func_02072ed4(void);
void func_02072f10(void);
void func_02073068(void);
