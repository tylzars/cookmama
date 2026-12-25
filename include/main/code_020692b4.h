#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020552c0Z;
struct Unk020692b4X;
struct Unk020692b4Y;
struct Unk020693dcZ;
struct Unk02069640Z;
struct Unk020696c0Z;
struct Unk020697acY;
struct Unk02069abcT;
struct Unk02069abcU;
struct Unk02069abcV;
struct Unk02069abcW;
struct Unk02069abcX;
struct Unk02069abcY;
struct Unk02069abcZ;
struct Unk02069bacX;
struct Unk02069bacY;
struct Unk02069bacZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020692b4X {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Unk020692b4Y *mUnk_2c;
    /* 30 */ s32 pad_30[4];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ s32 mUnk_54;
};

struct Unk020692b4Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020693dcZ {
    /* 00 */ s32 pad_00[13];
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk02069640Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[15];
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
};

struct Unk020696c0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[13];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[2];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[1];
    /* 54 */ s32 mUnk_54;
};

struct Unk020697acY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020552c0Z *mUnk_1c;
    /* 20 */ struct Unk020552c0Z *mUnk_20;
    /* 24 */ struct Unk020552c0Z *mUnk_24;
    /* 28 */ struct Unk020552c0Z *mUnk_28;
    /* 2c */ struct Unk020552c0Z *mUnk_2c;
    /* 30 */ struct Unk020552c0Z *mUnk_30;
};

struct Unk02069abcZ {
    /* 0 */ s32 pad_00[4];
};

struct Unk02069abcT {
    /* 0 */ struct Unk02069abcZ mUnk_00;
};

struct Unk02069abcU {
    /* 00 */ s32 pad_00[2];
    /* 08 */ struct Unk02069abcX *mUnk_08;
    /* 0c */ struct Unk02069abcW *mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ struct Unk02069abcV *mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk02069abcV {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02069abcW {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02069abcX {
    /* 00 */ u8 pad_00[0x16];
    /* 16 */ u8 mUnk_16;
};

struct Unk02069abcY {
    /* 00 */ struct Unk02069abcZ mUnk_00;
    /* 10 */ s32 pad_10[6];
};

struct Unk02069bacZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk02069bacX {
    /* 0 */ struct Unk02069bacZ mUnk_00;
};

struct Unk02069bacY {
    /* 00 */ struct Unk02069bacZ mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

extern struct Unk02069bacX data_02084760;
extern struct Unk02069abcT data_0208477c;
extern s32 (*data_020be66c[])();
extern u8 data_020be864[];
extern s32 (*data_02113100)();
extern struct Unk020d34c4 data_02113108;
extern struct Unk020d34c4 data_021131d8;
extern u8 data_02113240[];
extern struct Unk020d34c4 data_021132ac;

void func_020692b4(void);
void func_020693dc(void);
void func_02069640(void);
void func_020696c0(void);
void func_0206977c(void);
void func_020697ac(void);
void func_02069a00(void);
void func_02069a88(void);
void func_02069abc(void);
s32 func_02069bac(void);
void func_02069c34(void);
void func_02069c50(void);
void func_02069c8c(void);
void func_02069d40(s32 a0);
