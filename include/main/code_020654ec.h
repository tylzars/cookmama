#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202f35c;
struct Unk020553c0Y;
struct Unk020654ecW;
struct Unk020654ecX;
struct Unk020654ecY;
struct Unk020654ecZ;
struct Unk0206565cZ;
struct Unk020656c4Y;
struct Unk020656c4Z;
struct Unk02065820Z;
struct Unk02065a18;
struct Unk02065a18B;
struct Unk02065a18X;
struct Unk02065a18Y;
struct Unk02065a18Z;
struct Unk02065ac8Z;
struct Unk02065cfcY;
struct Unk02065d74X;
struct Unk02065e78Z;
struct Unk02084544;
struct Unk02084544B;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020654ecW {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020654ecZ *mUnk_1c;
    /* 20 */ s32 pad_20[5];
    /* 34 */ struct Unk020654ecY *mUnk_34;
    /* 38 */ struct Unk020654ecX *mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[5];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
};

struct Unk020654ecX {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
};

struct Unk020654ecY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk020654ecZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0206565cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[14];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mUnk_44;
};

struct Unk020656c4Y {
    /* 00 */ s32 (*mUnk_00[14])();
    /* 38 */ struct Unk0202f35c *mUnk_38;
    /* 3c */ s32 pad_3c[7];
    /* 58 */ s32 mUnk_58;
};

struct Unk020656c4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk02065820Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[13];
    /* 38 */ struct Unk0202f35c *mUnk_38;
};

struct Unk02065a18 {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02065a18B {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02084544B {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct Unk02065a18 *mUnk_08;
    /* c */ struct Unk02065a18B *mUnk_0c;
};

struct Unk02065a18X {
    /* 00 */ struct Unk02084544B mUnk_00;
    /* 10 */ struct Unk02065a18Z *mUnk_10;
    /* 14 */ struct Unk02065a18Y *mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk02065a18Y {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02065a18Z {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02065ac8Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02065cfcY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
};

struct Unk02065d74X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u8 pad_42[0x4];
    /* 46 */ u16 mUnk_46;
};

struct Unk02065e78Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ s32 pad_34[2];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u16 mUnk_42;
    /* 44 */ u8 pad_44[0x2];
    /* 46 */ u16 mUnk_46;
};

struct Unk02084544 {
    /* 0 */ struct Unk02084544B mUnk_00;
};

extern u8 data_020844fc[];
extern u8 data_0208450c[];
extern struct Unk02084544 data_02084544;
extern s32 (*data_020bd658[])();
extern u8 data_020bd810[];
extern u8 data_02112ba4[];
extern struct Unk020d34c4 data_02112c10;

void func_020654ec(void);
void func_0206565c(void);
void func_020656c4(void);
void func_02065820(void);
void func_02065864(void);
void func_02065958(void);
void func_020659e4(void);
void func_02065a18(void);
s32 func_02065ac8(void);
void func_02065b8c(void);
void func_02065ba8(void);
void func_02065be4(void);
void func_02065ca4(void);
void func_02065cfc(void);
void func_02065d68(void);
void func_02065d74(void);
void func_02065e78(void);
