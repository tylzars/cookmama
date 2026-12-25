#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0203fac4Y;
struct Unk0203feccZ;
struct Unk0203ff3cX;
struct Unk0203fff4Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0203fac4Y {
    /* 00 */ struct Unk0210bc6c *mUnk_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ s32 pad_2c[10];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ struct Unk0210bc6c *mUnk_60;
    /* 64 */ struct Unk0210bc6c *mUnk_64;
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ struct Unk0210bc6c *mUnk_74;
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ struct Unk0210bc6c *mUnk_7c;
    /* 80 */ struct Unk0210bc6c *mUnk_80;
    /* 84 */ struct Unk0210bc6c *mUnk_84;
    /* 88 */ struct Unk0210bc6c *mUnk_88;
};

struct Unk0203feccZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
};

struct Unk0203ff3cX {
    /* 0 */ struct Unk020226d0 mUnk_00[5];
};

struct Unk0203fff4Z {
    /* 0 */ s32 mUnk_00[14];
};

extern u8 data_02082808[];
extern struct Unk0203ff3cX data_02082840;
extern u8 data_020b7aa8[];
extern struct Unk020d34c4 data_0210de50;
extern u8 data_0210df20[];
extern u8 data_0210df88[];
extern u8 data_0210dff0[];
extern s32 data_0210e058;
extern struct Unk0210bc6c *data_0210e0b4[];

void func_0203fac4(void);
s32 func_0203fe88(void);
void func_0203fe9c(void);
void func_0203fecc(void);
void func_0203ff08(void);
void func_0203ff3c(void);
s32 func_0203fff4(void);
void func_020400b0(void);
void func_020400ec(void);
s32 func_0204017c(s32 a0, s32 a1);
void func_02040258(void);
