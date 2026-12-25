#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk020552c0Y;
struct Unk020552c0Z;
struct Unk020553c0W;
struct Unk020553c0X;
struct Unk020553c0Y;
struct Unk020553c0Z;
struct Unk020554ecX;
struct Unk02055558X;
struct Unk02055558Y;
struct Unk02055558Z;
struct Unk020556d0Y;
struct Unk0205575cX;
struct Unk0205575cY;
struct Unk0205580cY;
struct Unk0205588cZ;
struct Unk020558bcY;
struct Unk0205596cZ;
struct Unk02055a6cT;
struct Unk02055a6cX;
struct Unk02055a6cY;
struct Unk02055ddcZ;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk020552c0Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020552c0Z *mUnk_1c;
    /* 20 */ struct Unk020552c0Z *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
};

struct Unk020553c0W {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020553c0Z *mUnk_1c[16];
};

struct Unk020553c0X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk020553c0Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk020553c0Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
};

struct Unk020554ecX {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk02055558Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02055558X {
    /* 0 */ struct Unk02055558Z mUnk_00;
};

struct Unk02055558Y {
    /* 00 */ struct Unk02055558Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk020556d0Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk0205575cX {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0205575cY *mUnk_20;
};

struct Unk0205575cY {
    /* 00 */ s32 pad_00[8];
    /* 20 */ void *mUnk_20;
    /* 24 */ s32 pad_24[5];
    /* 38 */ s32 mUnk_38;
};

struct Unk0205580cY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
};

struct Unk0205588cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
};

struct Unk020558bcY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22;
};

struct Unk0205596cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[6];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[2];
    /* 40 */ s32 mUnk_40;
};

struct Unk02055a6cT {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s16 mUnk_20;
    /* 22 */ u16 mUnk_22;
};

struct Unk02055a6cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ struct Unk02055a6cY *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

struct Unk02055a6cY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk02055ddcZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[4];
    /* 40 */ s32 mUnk_40;
};

extern struct Unk02055558X data_02083c00;
extern struct Unk020554ecX data_02083c1c;
extern struct Unk020553c0X data_020bb8e0[];
extern u8 data_020bb920[];
extern struct Unk020d34c4 data_02111488;
extern u8 data_021114f0[];
extern struct Unk020d34c4 data_02111558;
extern s32 data_021115c0;
extern s32 (*data_021115c4)();
extern struct Unk020d34c4 data_021115c8;

void func_020552c0(void);
void func_020553c0(void);
void func_02055474(void);
void func_020554b8(void);
void func_020554ec(void);
s32 func_02055558(void);
void func_020555e4(void);
void func_02055600(void);
void func_0205563c(void);
void func_020556d0(void);
void func_0205575c(void);
void func_0205580c(void);
void func_0205588c(void);
void func_020558bc(void);
void func_0205596c(void);
void func_02055a6c(void);
void func_02055ddc(void);
void func_02055e20(void);
