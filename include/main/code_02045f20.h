#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk02045f20Z;
struct Unk0204654cY;
struct Unk0204654cZ;
struct Unk020465b8X;
struct Unk02046654X;
struct Unk02046654Y;
struct Unk02046654Z;
struct Unk0204684cZ;
struct Unk020468ccT;
struct Unk020468ccZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02045f20Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
};

struct Unk0204654cZ {
    /* 0 */ u8 pad_00[0x2];
};

struct Unk0204654cY {
    /* 00 */ struct Unk0204654cZ mUnk_00[18];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u8 pad_34[0x4];
    /* 38 */ u16 mUnk_38[0x14];
};

struct Unk020465b8X {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk02046654Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02046654X {
    /* 0 */ struct Unk02046654Z mUnk_00;
};

struct Unk02046654Y {
    /* 0 */ struct Unk02046654Z mUnk_00;
};

struct Unk0204684cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
};

struct Unk020468ccT {
    /* 00 */ struct Unk0210bc6c *mUnk_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
};

struct Unk020468ccZ {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 pad_24[0x2];
    /* 26 */ s16 mUnk_26;
};

extern struct Unk02046654X data_02082e58;
extern struct Unk020465b8X data_02082e74;
extern s16 data_020b8c10[];
extern struct Unk020d34c4 data_0210efd4;
extern struct Unk020d34c4 data_0210f0a4;
extern u8 data_0210f10c[];
extern struct Unk020468ccT data_0210f174;

void func_02045f20(void);
void func_0204624c(void);
s32 func_0204642c(void);
void func_02046440(void);
void func_0204654c(void);
void func_020465b8(void);
s32 func_02046654(void);
void func_020466c0(void);
void func_02046750(void);
void func_02046818(void);
void func_0204684c(void);
void func_020468cc(void);
