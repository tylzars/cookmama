#pragma once

#include "types.h"

struct Unk0205b010V;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk0205b010V {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

extern void (*data_02111ce8)();

void func_0205a8b0(void);
void func_0205adb8(void);
void func_0205aed8(void);
void func_0205b010(void);
void func_0205b1c4(void);
