#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02067940V;
struct Unk02067940W;
struct Unk02067940X;
struct Unk02067940Y;
struct Unk02067af4;
struct Unk02067af4Y;
struct Unk02067af4Z;
struct Unk02067bccY;
struct Unk02067bccZ;
struct Unk02067d80Z;
struct Unk02067e54S;
struct Unk02067e54T;
struct Unk02067e54U;
struct Unk02067e54V;
struct Unk02067e54W;
struct Unk02067e54X;
struct Unk02067e54Y;
struct Unk02067e54Z;
struct Unk020682a8Z;
struct Unk02068368Z;
struct Unk0206dd7c;
struct Unk020be37c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02067940W {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
};

struct Unk02067940V {
    /* 0 */ s32 pad_00[1];
    /* 4 */ struct Unk02067940W mUnk_04[1];
};

struct Unk02067940X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ struct Unk02067940Y *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk02067940Y {
    /* 00 */ s32 pad_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ s32 pad_2c[6];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[1];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
};

struct Unk02067af4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02067af4Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02067af4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk02067af4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02067bccY {
    /* 00 */ s32 pad_00[10];
    /* 28 */ struct Unk02067bccZ *mUnk_28;
};

struct Unk02067bccZ {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

struct Unk02067d80Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[14];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[1];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk02067e54S {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02067e54T {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk02067e54V *mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk02067e54U {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk02067e54V {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02067e54Z *mUnk_1c;
    /* 20 */ struct Unk02067e54Y *mUnk_20;
    /* 24 */ struct Unk02067e54X *mUnk_24;
    /* 28 */ struct Unk02067e54W *mUnk_28;
    /* 2c */ s32 pad_2c[6];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk02067e54W {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk02067e54X {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk02067e54Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk02067e54Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk020682a8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[21];
    /* 58 */ s32 mUnk_58;
};

struct Unk02068368Z {
    /* 0 */ s32 mUnk_00[3];
};

struct Unk02068368S {
    /* 0 */ s16 mUnk_00[3];
};

struct Unk02068368X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020553c0Y *mUnk_1c[10];
};

struct Unk020be37c {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ struct Unk02067af4 mUnk_06[3];
    /* 12 */ u8 pad_12[0x2];
};

extern u8 data_02084694[];
extern u8 data_0208469c[];
extern u8 data_020846a4[];
extern u8 data_020be46c[];
extern s32 (*data_02112eec)();
extern s32 data_02112ef0;
extern struct Unk020be37c *data_02112ef4;
extern struct Unk020d34c4 data_02112ef8;
extern u8 data_02112fc8[];

void func_02067940(void);
void func_02067af4(void);
void func_02067bcc(s32 a0);
void func_02067d80(void);
void func_02067e54(void);
void func_020682a8(void);
void func_02068368(void);
