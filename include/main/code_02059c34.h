#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk020553c0Y;
struct Unk02059c34X;
struct Unk02059e0cZ;
struct Unk02059e98W;
struct Unk02059e98X;
struct Unk02059e98Y;
struct Unk0205a0ccX;
struct Unk0205a134;
struct Unk0205a134B;
struct Unk0205a134C;
struct Unk0205a134Z;
struct Unk0205a2c4Y;
struct Unk0205a2c4Z;
struct Unk0205a37cY;
struct Unk0205a37cZ;
struct Unk0205a6c0Z;
struct Unk0205a720Y;
struct Unk0205a720Z;
struct Unk0205a794Y;
struct Unk02083ef0;
struct Unk02083ef0B;
struct Unk020bc3f8;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02059c34X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[10];
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 pad_5c[1];
    /* 60 */ s32 mUnk_60;
};

struct Unk02059e0cZ {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk02059e98X {
    /* 0 */ s32 pad_00[1];
};

struct Unk02059e98W {
    /* 00 */ struct Unk02059e98X mUnk_00[19];
    /* 4c */ struct Unk020553c0Y *mUnk_4c;
};

struct Unk02059e98Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk0205a0ccX {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0205a134 {
    /* 00 */ u8 pad_00[0x17];
    /* 17 */ u8 mUnk_17;
};

struct Unk0205a134B {
    /* 00 */ u8 pad_00[0x17];
    /* 17 */ u8 mUnk_17;
};

struct Unk0205a134C {
    /* 00 */ u8 pad_00[0x17];
    /* 17 */ u8 mUnk_17;
};

struct Unk02083ef0B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ struct Unk0205a134 *mUnk_04;
    /* 08 */ struct Unk0205a134B *mUnk_08;
    /* 0c */ struct Unk0205a134C *mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
};

struct Unk0205a134Z {
    /* 0 */ struct Unk02083ef0B mUnk_00;
};

struct Unk0205a2c4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205a2c4Z *mUnk_1c;
    /* 20 */ s32 pad_20[4];
    /* 30 */ s32 mUnk_30;
};

struct Unk0205a2c4Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
};

struct Unk0205a37cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205a37cZ *mUnk_1c;
    /* 20 */ s32 pad_20[4];
    /* 30 */ s32 mUnk_30;
};

struct Unk0205a37cZ {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0205a6c0Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[4];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk0205a720Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205a720Z *mUnk_1c;
    /* 20 */ s32 pad_20[6];
    /* 38 */ s32 mUnk_38;
};

struct Unk0205a720Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0205a794Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk02083ef0 {
    /* 0 */ struct Unk02083ef0B mUnk_00;
};

struct Unk020bc3f8 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03[0x1];
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
};

extern u8 data_02083edc[];
extern struct Unk02083ef0 data_02083ef0;
extern struct Unk0205a0ccX data_02083f0c;
extern s32 data_020bc168[];
extern u8 data_02111bf8[];
extern struct Unk020d34c4 data_02111c18;
extern u8 data_02111c80[];
extern s32 data_02111cec;
extern struct Unk020bc3f8 *data_02111cf0;
extern struct Unk020d34c4 data_02111d5c;

void func_02059c34(void);
void func_02059e0c(void);
void func_02059e98(void);
void func_0205a034(void);
void func_0205a098(void);
void func_0205a0cc(void);
s32 func_0205a134(void);
void func_0205a1d8(void);
void func_0205a1f4(void);
void func_0205a230(void);
void func_0205a2c4(void);
void func_0205a37c(void);
void func_0205a448(void);
void func_0205a54c(void);
void func_0205a618(void);
void func_0205a6b4(void);
void func_0205a6c0(void);
void func_0205a720(void);
void func_0205a794(void);
