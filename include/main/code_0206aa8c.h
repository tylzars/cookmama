#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0206aa8cX;
struct Unk0206abe4Z;
struct Unk0206ac78Y;
struct Unk0206af00X;
struct Unk0206b12cW;
struct Unk0206c5e8W;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206aa8cX {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ struct Unk0206b12cW *mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk0206abe4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ struct Unk0206c5e8W *mUnk_20;
};

struct Unk0206ac78Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk0206af00X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0206b12cW *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206b12cW {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0206ac78Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u8 pad_40[0x2];
    /* 42 */ s16 mUnk_42;
};

extern void (*data_020be964[])();
extern void (*data_0211337c)();
extern struct Unk020d34c4 data_02113380;
extern struct Unk020d34c4 data_021133e8[];
extern struct Unk020d34c4 data_02113450[];

void func_0206aa8c(void);
void func_0206ab88(void);
void func_0206abe4(void);
void func_0206ac34(void);
void func_0206ac78(void);
void func_0206ad64(void);
void func_0206add4(void);
void func_0206af00(void);
void func_0206af60(void);
void func_0206b084(void);
void func_0206b090(void);
void func_0206b12c(void);
void func_0206b364(void);
void func_0206b3b8(void);
void func_0206b464(void);
void func_0206b4b8(void);
void func_0206b594(void);
void func_0206b5f4(void);
void func_0206b624(void);
