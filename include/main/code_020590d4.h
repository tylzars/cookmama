#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020553c0Y;
struct Unk020590d4X;
struct Unk020590d4Y;
struct Unk020590d4Z;
struct Unk02059208X;
struct Unk02059208Y;
struct Unk02059408Y;
struct Unk02059408Z;
struct Unk020594ccZ;
struct Unk020595a8Y;
struct Unk020595a8Z;
struct Unk020597acX;
struct Unk020597acY;
struct Unk02059918S;
struct Unk02059918T;
struct Unk02059918U;
struct Unk02059918V;
struct Unk02059918W;
struct Unk02059918X;
struct Unk02059918Y;
struct Unk02059918Z;
struct Unk020599c8Z;
struct Unk02059b8cZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020590d4X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020590d4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020590d4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0x6];
    /* 2c */ s32 mUnk_2c;
};

struct Unk020590d4Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02059208X {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk02059208Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s32 mUnk_30;
};

struct Unk02059408Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02059408Z *mUnk_1c;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22;
    /* 24 */ s16 mUnk_24;
};

struct Unk02059408Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk020594ccZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[16];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk020595a8Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk020595a8Z *mUnk_20[12];
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 pad_58[1];
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

struct Unk020595a8Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mUnk_28;
};

struct Unk020597acX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ struct Unk020597acY *mUnk_20[1];
};

struct Unk020597acY {
    /* 00 */ s32 pad_00[8];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ u16 mUnk_24;
};

struct Unk02059918Y {
    /* 0 */ s32 pad_00[4];
};

struct Unk02059918S {
    /* 0 */ struct Unk02059918Y mUnk_00;
};

struct Unk02059918T {
    /* 00 */ s32 pad_00[2];
    /* 08 */ struct Unk02059918W *mUnk_08;
    /* 0c */ struct Unk02059918V *mUnk_0c;
    /* 10 */ s32 pad_10[1];
    /* 14 */ struct Unk02059918U *mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk02059918U {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02059918V {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02059918W {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02059918X {
    /* 00 */ struct Unk02059918Y mUnk_00;
    /* 10 */ s32 pad_10[6];
};

struct Unk02059918Z {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
};

struct Unk020599c8Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02059b8cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[14];
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 pad_58[1];
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

extern u8 data_02083e54[];
extern struct Unk02059918S data_02083e8c;
extern u8 data_020bc0d0[];
extern s32 (*data_02111ab8)();
extern struct Unk020d34c4 data_02111abc;
extern struct Unk020d34c4 data_02111b24;
extern u8 data_02111b8c[];
extern void (*data_02111bf4)();

void func_020590d4(void);
void func_020591b0(void);
void func_02059208(void);
void func_02059408(void);
void func_020594cc(void);
void func_020595a8(void);
void func_02059768(void);
void func_020597ac(void);
void func_02059850(void);
void func_020598e4(void);
void func_02059918(void);
s32 func_020599c8(void);
void func_02059a8c(void);
void func_02059aa8(void);
void func_02059ae4(void);
void func_02059b8c(void);
