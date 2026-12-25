#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "double_int_convert.h"

struct Unk0201fbf8Z;
struct Unk0201fe1cY;
struct Unk0201fe1cZ;
struct Unk0201fea8X;
struct Unk0201fea8Y;
struct Unk0201fea8Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0201fbf8Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

struct Unk0201fe1cY {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk0201fe1cZ {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0201fea8Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0201fea8X {
    /* 0 */ struct Unk0201fea8Z mUnk_00;
};

struct Unk0201fea8Y {
    /* 00 */ struct Unk0201fea8Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

s32 _dls(s32 a0);
extern struct Unk0201fea8X data_02081020;
extern u8 data_0208103c[];
extern s32 data_020d3f04;
extern s32 (*data_020d3f08)();
extern s32 data_020d3f0c;
extern s32 data_020d3f10;
extern u8 data_020d3f14[];
extern struct Unk020d34c4 data_020d3f3c;
extern u8 data_020d3fa4[];
extern u8 data_020d4074[];
extern u8 data_020d40dc[];

void func_0201fbd4(void);
void func_0201fbf8(struct Unk0201fbf8Z *a0);
void func_0201fcb0(void);
void func_0201fe1c(void);
void func_0201fea8(void);
s32 func_0201fee8(void);
void func_0201ff44(void);
void func_0201ff84(void);
void func_0201ffb8(void);
