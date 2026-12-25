#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0201e4c8;
struct Unk0201efb8Y;
struct Unk0201f118Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0201e4c8 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ struct Unk0210bc6c *mUnk_60;
    /* 64 */ s32 pad_64[1];
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 pad_6c[5];
    /* 80 */ void (*mUnk_80)();
};

struct Unk020aa3ec {
    /* 0 */ s8 mUnk_00;
    /* 1 */ u8 pad_01[0x1];
    /* 2 */ s16 mUnk_02;
    /* 4 */ void (*mUnk_04)(void);
};

struct Unk0201efb8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

struct Unk0201f118Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

extern struct Unk020aa3ec data_020aa3ec[][4];
extern s32 data_020d3ae8;
extern s32 data_020d3aec;
extern s32 data_020d3af0;
extern struct PictureFiles data_020d3af4[];
extern u8 data_020d3e34[];

void func_0201e4c8(struct Unk0201e4c8 *a0);
void func_0201e78c(struct Unk0201e4c8 *a0);
void func_0201e948(struct Unk0201e4c8 *a0, s32 a1);
void func_0201e9e8(void);
void func_0201ec00(void);
void func_0201ee7c(s32 a0);
void func_0201efb8(void);
void func_0201f118(void);
