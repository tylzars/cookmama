#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0201e4c8;
struct Unk0201ec00S;
struct Unk0201ec00T;
struct Unk0201ec00U;
struct Unk0201ec00V;
struct Unk0201ec00W;
struct Unk0201ec00_108;
struct Unk0201efb8Y;
struct Unk0201f118Z;
struct Unk020d34c4;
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
    /* 80 */ s32 (*mUnk_80)();
};

struct Unk0201ec00S {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk0201ec00U {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk0201ec00T {
    /* 0 */ struct Unk0201ec00U mUnk_00[4];
};

struct Unk0201ec00W {
    /* 0 */ s8 mUnk_00;
    /* 1 */ u8 pad_01[0x7];
};

struct Unk0201ec00V {
    /* 0 */ struct Unk0201ec00W mUnk_00[4];
};

struct Unk0201ec00_108 {
    /* 0 */ struct Unk0201ec00S mUnk_00[4];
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

extern struct Unk0201ec00V data_020aa3ec[];
extern struct Unk0201ec00T data_020aa3ee[];
extern struct Unk0201ec00_108 data_020aa3f0[];
extern s32 data_020d3ae8;
extern s32 data_020d3aec;
extern s32 data_020d3af0;
extern struct Unk020d34c4 data_020d3af4[];
extern u8 data_020d3e34[];

void func_0201e4c8(struct Unk0201e4c8 *a0);
void func_0201e78c(struct Unk0201e4c8 *a0);
void func_0201e948(struct Unk0201e4c8 *a0, s32 a1);
void func_0201e9e8(void);
void func_0201ec00(void);
void func_0201ee7c(s32 a0);
void func_0201efb8(void);
void func_0201f118(void);
