#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02067940W;
struct Unk02067940X;
struct Unk02067af4Z;
struct Unk02067e54V;
struct Unk02068368Z;
struct Unk0206dd7c;
struct Unk020be37c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02067940W {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
};

struct Unk02067940X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ struct Unk02067e54V *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk02067af4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02067e54V {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[10];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk02068368Z {
    /* 0 */ s32 mUnk_00[3];
};

struct Unk02068368S {
    /* 0 */ s16 mUnk_00[3];
};

struct Unk020be37c {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ struct Unk02067940W mUnk_04[4];
};

extern struct Unk02068368S data_02084694;
extern struct Unk02068368S data_0208469c;
extern struct Unk02068368Z data_020846a4;
extern u8 *data_020be46c[][12][2];
extern void (*data_02112eec)();
extern s32 data_02112ef0;
extern struct Unk020be37c *data_02112ef4;
extern struct Unk020d34c4 data_02112ef8;
extern struct Unk020d34c4 data_02112fc8[];

void func_02067940(void);
void func_02067af4(void);
void func_02067bcc(s32 a0);
void func_02067d80(void);
void func_02067e54(void);
void func_020682a8(void);
void func_02068368(void);
