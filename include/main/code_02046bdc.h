#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk02046bdcY;
struct Unk02046e6cZ;
struct Unk02046ef8X;
struct Unk02046f78X;
struct Unk02046f78Y;
struct Unk02046f78Z;
struct Unk0204729cZ;
struct Unk020474f0Z;
struct Unk02047768Z;
struct Unk020d3328;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210f358;

struct Unk02046bdcY {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ s32 pad_0c[7];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
};

struct Unk02046e6cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
};

struct Unk02046ef8X {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk02046f78Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02046f78X {
    /* 0 */ struct Unk02046f78Z mUnk_00;
};

struct Unk02046f78Y {
    /* 0 */ struct Unk02046f78Z mUnk_00;
};

struct Unk0204729cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
};

struct Unk020474f0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mUnk_32;
};

struct Unk02047768Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[11];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
};

struct Unk0210f358 {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ u8 pad_0c[0x18];
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

extern struct Unk02046f78X data_02082f14;
extern struct Unk02046ef8X data_02082f30;
extern struct Unk020d34c4 data_0210f1b4;
extern struct Unk020d34c4 data_0210f21c;
extern struct Unk020d34c4 data_0210f284;
extern u8 data_0210f2ec[];
extern struct Unk020d3328 *data_0210f354;
extern struct Unk0210f358 data_0210f358;
extern u8 data_0210f384[];
extern u8 data_0210f400[];

void func_02046bdc(void);
s32 func_02046e28(void);
void func_02046e3c(void);
void func_02046e6c(void);
void func_02046ec4(void);
void func_02046ef8(void);
s32 func_02046f78(void);
void func_02046fe4(void);
void func_02047020(void);
void func_020470ac(void);
void func_020470e0(void);
void func_02047148(void);
void func_0204729c(void);
void func_02047404(void);
void func_020474f0(void);
void func_02047768(void);
