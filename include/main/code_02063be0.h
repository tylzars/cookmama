#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0205ba0cY;
struct Unk0210bc6c;
struct Unk0202f35c;
struct Unk02063be0Y;
struct Unk02064454X;
struct Unk02064668Y;
struct Unk020d34c4;

struct Unk02063be0Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02064454X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk02064668Y *mUnk_1c[5];
    /* 30 */ struct Unk0205ba0cY *mUnk_30;
    /* 34 */ s32 pad_34[8];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ u16 mUnk_68;
    /* 6a */ u16 mUnk_6a;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u16 mUnk_6e;
    /* 70 */ u16 mUnk_70;
};

struct Unk02064668Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

extern void (*data_020bd638[])();
extern void (*data_0211298c)();
extern struct Unk020d34c4 data_021129fc;

void func_02063be0(void);
void func_02063c4c(void);
void func_02063f5c(void);
void func_0206424c(struct Unk0205ba0cY *a0);
void func_0206425c(void);
void func_02064344(void);
void func_020643b8(void);
void func_02064454(void);
void func_020644e0(void);
void func_0206458c(void);
void func_020645fc(void);
void func_0206462c(struct Unk02064668Y *a0);
void func_0206463c(void);
void func_02064668(void);
void func_020646ec(void);
