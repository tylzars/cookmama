#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02067940.h"

struct Unk02068688Y;
struct Unk02068688Z;
struct Unk020687c0Z;
struct Unk020689d0X;
struct Unk020689d0Y;
struct Unk020689d0Z;
struct Unk02068a54W;
struct Unk02068a54X;
struct Unk02068a54Y;
struct Unk02068a54Z;
struct Unk02068ae4X;
struct Unk02068ae4Y;
struct Unk02068ae4Z;
struct Unk02068d80Z;
struct Unk02068ddcU;
struct Unk02068ddcV;
struct Unk02068ddcW;
struct Unk02068ddcZ;
struct Unk02068f84X;
struct Unk02068f84Y;
struct Unk02068f84Z;
struct Unk020690b8X;
struct Unk020690b8Y;
struct Unk02069114Y;
struct Unk020be37c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02068688Y {
    /* 00 */ u8 *mUnk_00[10];
};

struct Unk02068688Z {
    /* 00 */ struct Unk02068688Y mUnk_00[3];
};

struct Unk020687c0Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk020689d0X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020689d0Z *mUnk_1c;
    /* 20 */ struct Unk020689d0Y *mUnk_20;
    /* 24 */ s32 pad_24[5];
    /* 38 */ s32 mUnk_38;
};

struct Unk020689d0Y {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020689d0Z {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02068a54W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02068a54Z *mUnk_1c;
    /* 20 */ struct Unk02068a54Y *mUnk_20;
    /* 24 */ struct Unk02068a54X *mUnk_24;
};

struct Unk02068a54X {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[1];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[5];
    /* 5c */ s32 mUnk_5c;
};

struct Unk02068a54Y {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02068a54Z {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02068ae4X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02068ae4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk02068ae4Y *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk02068ae4Y {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[3];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[4];
    /* 5c */ s32 mUnk_5c;
};

struct Unk02068ae4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk02068d80Z {
    /* 00 */ s32 pad_00[13];
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c;
};

struct Unk02068ddcU {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02068ddcV {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02068ddcZ *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ struct Unk02068ddcW *mUnk_30;
    /* 34 */ s32 pad_34[3];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
};

struct Unk02068ddcW {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02068ddcZ {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 pad_08[3];
    /* 14 */ u16 mUnk_14;
};

struct Unk02068f84X {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ void *mUnk_28;
    /* 2c */ struct Unk02068f84Z *mUnk_2c;
    /* 30 */ struct Unk02068f84Y *mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[3];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ s32 mUnk_54;
};

struct Unk02068f84Y {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02068f84Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020690b8X {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Unk020690b8Y *mUnk_2c;
    /* 30 */ s32 pad_30[6];
    /* 48 */ s32 mUnk_48;
};

struct Unk020690b8Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02069114Y {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ u8 pad_28[0xe];
    /* 36 */ u16 mUnk_36;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[1];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[3];
    /* 58 */ s32 mUnk_58;
};

extern u8 data_020846b0[];
extern u8 data_020846e8[];
extern struct Unk020be37c data_020be37c[];
extern u8 data_020be64c[];
extern u8 data_02113030[];
extern u8 data_02113098[];
extern s32 data_02113104;
extern struct Unk020d34c4 data_02113170;

void func_020685ec(void);
void func_02068654(void);
void func_02068688(void);
s32 func_020687c0(void);
void func_02068868(void);
void func_02068888(void);
void func_020688c4(void);
void func_020689c4(void);
void func_020689d0(void);
void func_02068a54(void);
void func_02068ae4(void);
void func_02068be8(void);
void func_02068d80(void);
void func_02068ddc(void);
void func_02068f84(void);
void func_020690b8(void);
void func_02069114(void);
