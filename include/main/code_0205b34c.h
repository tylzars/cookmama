#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02059c34.h"

struct Unk02025f2cZ;
struct Unk02052234Z;
struct Unk0205b34cX;
struct Unk0205b6ccW;
struct Unk0205b6ccX;
struct Unk0205b7b8Z;
struct Unk0205ba0cX;
struct Unk0205ba0cY;
struct Unk0205bba8Y;
struct Unk0205bc1cX;
struct Unk0205bc1cY;
struct Unk0205bc1cZ;
struct Unk0205bc78W;
struct Unk0205bc78X;
struct Unk0205bc78Y;
struct Unk020bc3f8;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk0205b34cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ struct Unk0210c0bc *mUnk_20;
    /* 24 */ struct Unk0210c0bc *mUnk_24;
    /* 28 */ struct Unk0210c0bc *mUnk_28;
    /* 2c */ struct Unk0210c0bc *mUnk_2c;
};

struct Unk0205b6ccW {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0205b6ccX {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk0205b7b8Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0205ba0cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0205ba0cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk0205bba8Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk02052234Z *mUnk_1c;
};

struct Unk0205bc1cX {
    /* 00 */ s32 pad_00[18];
    /* 48 */ struct Unk0205bc1cY *mUnk_48;
};

struct Unk0205bc1cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205bc1cZ *mUnk_1c;
};

struct Unk0205bc1cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0205bc78W {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[11];
    /* 48 */ struct Unk0205bc78X *mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[1];
    /* 54 */ u16 mUnk_54;
    /* 56 */ u16 mUnk_56;
    /* 58 */ u16 mUnk_58;
    /* 5a */ u16 mUnk_5a;
    /* 5c */ u16 mUnk_5c;
    /* 5e */ u8 pad_5e[0x6];
    /* 64 */ s32 mUnk_64;
};

struct Unk0205bc78X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205bc78Y *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk0205bc78Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

extern u8 data_02083f34[];
extern struct Unk0205b6ccW data_02083f6c;
extern s32 data_020bc244[];
extern struct Unk020bc3f8 data_020bc3f8[];
extern struct Unk020bc3f8 data_020bc45c[];
extern u8 data_020bc5d8[];
extern u8 data_020bc5e4[];
extern u8 data_020bc5f0[];
extern u8 data_020bc5fc[];
extern u8 data_020bc608[];
extern struct Unk020d34c4 data_02111cf4;
extern u8 data_02111dc4[];
extern struct Unk020d34c4 data_02111e98;

void func_0205b34c(void);
void func_0205b630(void);
void func_0205b698(void);
void func_0205b6cc(void);
s32 func_0205b7b8(void);
void func_0205b87c(void);
void func_0205b898(void);
void func_0205b8d4(void);
void func_0205b9fc(s32 a0);
void func_0205ba0c(void);
void func_0205bba8(void);
void func_0205bc1c(s32 a0);
void func_0205bc78(void);
