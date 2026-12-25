#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02020d60;
struct Unk02021280X;
struct Unk020216ccY;
struct Unk020216ccZ;
struct Unk02021744Z;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0211399c;

struct Unk02020d60 {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

struct Unk02021280X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
};

struct Unk020216ccY {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk020216ccZ {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk02021744Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0211399c {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

extern u8 data_020811e8[];
extern u8 data_02081220[];
extern s32 data_020ae218[];
extern u8 data_020ae408[];
extern s32 data_020d4144;
extern s32 data_020d4148;
extern s32 data_020d4360;
extern s32 data_020d4364;
extern s32 data_020d4368;
extern s32 (*data_020d436c)();
extern struct Unk020d34c4 data_020d4370;
extern u8 data_020d43d8[];
extern u8 data_020d4440[];

void func_02020c84(void);
s32 func_02020d60(struct Unk02020d60 *a0);
void func_02020db0(void);
void func_02021280(void);
void func_020214a4(void);
void func_0202153c();
void func_02021540(void);
void func_020216cc(void);
void func_02021744(void);
s32 func_020217c0(void);
void func_0202181c(void);
void func_0202185c(void);
void func_02021890(void);
