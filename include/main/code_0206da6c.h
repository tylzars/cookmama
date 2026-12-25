#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk0202e6ac;
struct Unk0206da6cX;
struct Unk0206da6cY;
struct Unk0206dbb0Z;
struct Unk0206de84Z;
struct Unk0206df2cX;
struct Unk0206df94W;
struct Unk0206df94X;
struct Unk0206df94Y;
struct Unk0206df94Z;
struct Unk0206e0b4Y;
struct Unk0206e0b4Z;
struct Unk0206e1f0X;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk02113940;
struct Unk0211396c;
struct Unk02113978;

struct Unk0206da6cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206da6cY {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206dbb0Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206de84Z {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ u8 *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0206df2cX {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0206df94W {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206df94Z *mUnk_1c;
    /* 20 */ struct Unk0206df94Y *mUnk_20;
    /* 24 */ struct Unk0206df94X *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206df94X {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206df94Y {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206df94Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206e0b4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206e0b4Z *mUnk_1c;
    /* 20 */ struct Unk0206e0b4Z *mUnk_20;
    /* 24 */ struct Unk0206e0b4Z *mUnk_24;
};

struct Unk0206e0b4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206e1f0X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02113940 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

struct Unk0211396c {
    /* 0 */ s32 (*mUnk_00)();
    /* 4 */ s32 mUnk_04;
};

struct Unk02113978 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ struct Unk0202e6ac *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

extern struct Unk0206df2cX data_02084a4c;
extern struct Unk0206e1f0X data_02084a74;
extern s32 (*data_021138d4)();
extern struct Unk020d34c4 data_021138d8;
extern struct Unk02113940 data_02113940;
extern u16 data_02113948[];
extern s8 data_02113960;
extern struct Unk0202e6ac *data_02113964;
extern s32 data_02113968;
extern struct Unk0211396c data_0211396c;
extern struct Unk02113978 data_02113978;

void func_0206da6c(void);
void func_0206dbb0(s32 a0, s32 a1);
void func_0206dc78(s32 a0);
void func_0206dc88(s32 a0, s32 a1, s32 a2, s32 a3);
void func_0206dd34(s32 a0, s32 a1, s32 a2);
void func_0206dd48(s32 a0, s32 a1);
void func_0206dd58(s32 a0, s32 a1, s32 a2);
void func_0206dd6c(s32 a0, s32 a1);
void func_0206dd7c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_0206de68(s32 a0, s32 a1, s32 a2, s32 a3);
void func_0206de84(void *a0, s32 a1);
void func_0206df04(s32 a0);
void func_0206df1c(void *a0);
void func_0206df2c(void);
void func_0206df94(void);
void func_0206e090(void);
void func_0206e0b4(void);
void func_0206e1bc(void);
void func_0206e1dc(void);
void func_0206e1f0(void);
s32 func_0206e238(void);
void func_0206e294(void);
void func_0206e2ac(void);
void func_0206e2e8(void);
s32 func_0206e37c(s32 a0);
void func_0206e390(void);
void func_0206e494(void);
void func_0206e510(void);
s32 func_0206e53c(void);
void func_0206e54c(void);
void func_0206e5b0(void);
void func_0206e5d4(void);
void func_0206e630(void);
void func_0206e644(void);
