#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020552c0Z;
struct Unk02066decV;
struct Unk02066decW;
struct Unk02066decX;
struct Unk02066decY;
struct Unk02066decZ;
struct Unk02066ff8W;
struct Unk02066ff8X;
struct Unk02066ff8Z;
struct Unk02067134Y;
struct Unk0206732cZ;
struct Unk020673d8Z;
struct Unk0206763cY;
struct Unk0206763cZ;
struct Unk020676c0X;
struct Unk020676c0Y;
struct Unk020676c0Z;
struct Unk02067848Y;
struct Unk020678d8Y;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02066decV {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02066decZ *mUnk_1c;
    /* 20 */ struct Unk02066decY *mUnk_20;
    /* 24 */ struct Unk02066decW *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk02066decW {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk02066decX *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk02066decX {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02066decY {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02066decZ {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02066ff8W {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02066ff8X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02066ff8Z *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[3];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk02066ff8Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 pad_08[3];
    /* 14 */ u16 mUnk_14;
};

struct Unk02067134Y {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk0206732cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[9];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk020673d8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ s32 mUnk_38;
};

struct Unk0206763cY {
    /* 00 */ s32 mUnk_00[10];
};

struct Unk0206763cZ {
    /* 00 */ struct Unk0206763cY mUnk_00[3];
};

struct Unk020676c0Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk020676c0X {
    /* 0 */ struct Unk020676c0Z mUnk_00;
};

struct Unk020676c0Y {
    /* 00 */ struct Unk020676c0Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02067848Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk020678d8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020552c0Z *mUnk_1c;
};

extern struct Unk020676c0X data_02084600;
extern u8 data_0208461c[];
extern s32 (*data_020bd994[])();
extern s32 (*data_02112d48)();
extern struct Unk020d34c4 data_02112d4c;
extern u8 data_02112db4[];
extern u8 data_02112e1c[];
extern u8 data_02112e84[];
extern u8 data_02112f60[];

void func_02066cf4(void);
void func_02066d10(void);
void func_02066d4c(void);
void func_02066de0(void);
void func_02066dec(void);
void func_02066e98(void);
void func_02066ff8(void);
void func_02067134(void);
void func_0206732c(void);
void func_020673d8(void);
void func_02067444(void);
void func_02067480(void);
void func_02067560(void);
void func_02067608(void);
void func_0206763c(void);
s32 func_020676c0(void);
void func_02067748(void);
void func_02067764(void);
void func_020677a0(void);
void func_02067848(void);
void func_020678d8(void);
