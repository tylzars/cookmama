#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02060ab8Y;
struct Unk02060d5cY;
struct Unk02060de0Z;
struct Unk02060fd0V;
struct Unk02061590W;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02060ab8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
};

struct Unk02060d5cY {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk02060de0Z {
    /* 0 */ s32 mUnk_00[2][7];
};

struct Unk02060fd0V {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[3];
    /* 28 */ struct Unk0206191cZ *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02061590W {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0206191cZ *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

extern struct Unk02060de0Z data_02084230;
extern struct Unk02060d5cY data_02084268;
extern u8 data_020bd024[];
extern struct Unk020d34c4 data_02112460[];
extern struct Unk020d34c4 data_021124c8[];
extern struct Unk020d34c4 data_02112530[];
extern struct Unk020d34c4 data_021125dc;

void func_02060ab8(void);
void func_02060ccc(void);
void func_02060d28(void);
void func_02060d5c(void);
s32 func_02060de0(void);
void func_02060e88(void);
void func_02060ea4(void);
void func_02060ee0(void);
void func_02060f74(void);
void func_02060fd0(void);
void func_02061218(void);
void func_020612bc(void);
void func_020612c8(void);
void func_02061374(void);
void func_020613f4(void);
void func_020614ec(void);
void func_02061590(void);
