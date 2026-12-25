#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk02047e58X;
struct Unk02047ef8X;
struct Unk02047ef8Y;
struct Unk02047ef8Z;
struct Unk02048194Z;
struct Unk020481f0Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02047e58X {
    /* 0 */ struct Unk020226d0 mUnk_00[6];
};

struct Unk02047ef8Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02047ef8X {
    /* 0 */ struct Unk02047ef8Z mUnk_00;
};

struct Unk02047ef8Y {
    /* 0 */ struct Unk02047ef8Z mUnk_00;
};

struct Unk02048194Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[12];
    /* 34 */ s16 mUnk_34[1];
};

struct Unk020481f0Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[3];
    /* 34 */ s16 mUnk_34[14];
    /* 50 */ s16 mUnk_50;
    /* 52 */ s16 mUnk_52;
    /* 54 */ s32 pad_54[7];
    /* 70 */ s16 mUnk_70;
};

extern struct Unk02047ef8X data_02082fd0;
extern struct Unk02047e58X data_02082fec;
extern struct Unk020d34c4 data_0210f398;
extern u8 data_0210f468[];
extern struct Unk020d34c4 data_0210f4d0;
extern struct Unk020d34c4 data_0210f538;
extern u8 data_0210f5a0[];
extern struct Unk0210bc6c *data_0210f608[0x40];

void func_02047844(void);
void func_02047904(void);
void func_02047aac(void);
struct Unk0210bc6c *func_02047d1c(void);
void func_02047da4(void);
void func_02047dd4(void);
void func_02047e24(void);
void func_02047e58(void);
s32 func_02047ef8(void);
void func_02047f64(void);
void func_02047fa0(void);
void func_02048044(void);
void func_02048160(void);
void func_02048194(void);
void func_020481f0(void);
