#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "main/code_0201a04c.h"

struct Unk02062284Y;
struct Unk02062348T;
struct Unk02062348V;
struct Unk02062348X;
struct Unk02062348Y;
struct Unk02062348Z;
struct Unk02062548Y;
struct Unk02062548Z;
struct Unk020626dcV;
struct Unk020626dcW;
struct Unk020628ccS;
struct Unk020628ccT;
struct Unk020628ccU;
struct Unk020628ccV;
struct Unk020628ccW;
struct Unk020628ccX;
struct Unk020628ccY;
struct Unk020628cc_108;
struct Unk02062a74Z;
struct Unk02062d18T;
struct Unk02062d18U;
struct Unk02062d18V;
struct Unk02062d18W;
struct Unk02062d18X;
struct Unk02062d18Y;
struct Unk0206dd7c;
struct Unk0210bc6c;
struct Unk021127ec;

struct Unk02062284Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk02062348V {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk02062348T {
    /* 0 */ s32 pad_00[2];
    /* 8 */ struct Unk02062348V mUnk_08;
};

struct Unk02062348X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02062348Y *mUnk_1c[1];
};

struct Unk02062348Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x6];
    /* 20 */ struct Unk02062348Z *mUnk_20;
};

struct Unk02062348Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
};

struct Unk02062548Y {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u8 mUnk_02[0x2];
    /* 4 */ u8 mUnk_04[0x2];
    /* 6 */ u8 mUnk_06[0x4];
};

struct Unk02062548Z {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u8 mUnk_02[0x2];
    /* 4 */ u8 mUnk_04[0x2];
    /* 6 */ u8 mUnk_06[0x4];
};

struct Unk020626dcV {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020626dcW {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[14];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

struct Unk020628ccS {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[1];
    /* 20 */ struct Unk020628ccY *mUnk_20;
    /* 24 */ struct Unk020628ccX *mUnk_24;
    /* 28 */ struct Unk020628ccW *mUnk_28;
    /* 2c */ struct Unk020628ccV *mUnk_2c;
    /* 30 */ struct Unk020628ccU *mUnk_30;
    /* 34 */ struct Unk020628ccT *mUnk_34;
    /* 38 */ s32 pad_38[10];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

struct Unk020628ccT {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk020628ccU {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk020628ccV {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk020628ccW {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk020628ccX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020628ccY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk020628cc_108 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02062a74Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[11];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 pad_60[2];
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

struct Unk02062d18T {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[2];
    /* 24 */ struct Unk02062d18Y *mUnk_24;
    /* 28 */ struct Unk02062d18X *mUnk_28;
    /* 2c */ struct Unk02062d18W *mUnk_2c;
    /* 30 */ struct Unk02062d18V *mUnk_30;
    /* 34 */ struct Unk02062d18U *mUnk_34;
    /* 38 */ s32 pad_38[4];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[1];
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 pad_58[4];
    /* 68 */ s32 mUnk_68;
};

struct Unk02062d18U {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02062d18V {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02062d18W {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02062d18X {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02062d18Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

extern struct Unk02062548Z data_020843b0;
extern struct Unk02062548Y data_020843b8;
extern s32 data_0211277c;
extern u8 data_021127ec[];
extern struct Unk021127ec data_02112854;

void func_02062284(void);
void func_02062348(s32 a0);
void func_02062548(s32 a0);
void func_020626dc(void);
void func_020628cc(void);
void func_02062a74(void);
void func_02062d18(void);
