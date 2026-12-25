#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02049618X;
struct Unk02049618Z;
struct Unk02049bb8Y;
struct Unk02049bb8Z;
struct Unk02049c14X;
struct Unk02049c94X;
struct Unk02049c94Y;
struct Unk02049c94Z;
struct Unk02049f80Z;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210fad8;

struct Unk02049618X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s16 *mUnk_20;
    /* 24 */ s32 *mUnk_24;
};

struct Unk02049618Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e[20];
    /* 56 */ s16 mUnk_56;
    /* 58 */ s16 mUnk_58;
    /* 5a */ s16 mUnk_5a;
};

struct Unk02049bb8Z {
    /* 0 */ u8 pad_00[0x2];
};

struct Unk02049bb8Y {
    /* 00 */ struct Unk02049bb8Z mUnk_00[18];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x28];
    /* 56 */ u16 mUnk_56;
    /* 58 */ u16 mUnk_58;
    /* 5a */ u16 mUnk_5a;
};

struct Unk02049c14X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02049c94Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02049c94X {
    /* 0 */ struct Unk02049c94Z mUnk_00;
};

struct Unk02049c94Y {
    /* 0 */ struct Unk02049c94Z mUnk_00;
};

struct Unk02049f80Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 *mUnk_30;
};

struct Unk0210fad8 {
    /* 000 */ struct Unk0210bc6c *mUnk_00;
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ s32 mUnk_0c;
    /* 010 */ u8 pad_10[0xa0];
    /* 0b0 */ s32 mUnk_b0;
    /* 0b4 */ s32 mUnk_b4;
    /* 0b8 */ u8 pad_b8[0x18];
    /* 0d0 */ struct Unk0210bc6c *mUnk_d0;
    /* 0d4 */ struct Unk0210bc6c *mUnk_d4;
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ struct Unk0210bc6c *mUnk_e4;
    /* 0e8 */ struct Unk0210bc6c *mUnk_e8;
    /* 0ec */ struct Unk0210bc6c *mUnk_ec;
    /* 0f0 */ struct Unk0210bc6c *mUnk_f0;
    /* 0f4 */ struct Unk0210bc6c *mUnk_f4;
    /* 0f8 */ struct Unk0210bc6c *mUnk_f8;
    /* 0fc */ struct Unk0210bc6c *mUnk_fc;
    /* 100 */ struct Unk0210bc6c *mUnk_100;
    /* 104 */ struct Unk0210bc6c *mUnk_104;
    /* 108 */ struct Unk0210bc6c *mUnk_108;
    /* 10c */ struct Unk0210bc6c *mUnk_10c;
};

extern struct Unk02049c94X data_02083198;
extern struct Unk02049c14X data_020831b4;
extern struct Unk020d34c4 data_0210f900;
extern struct Unk020d34c4 data_0210f9d0;
extern u8 data_0210fa38[];
extern struct Unk0210bc6c *data_0210fad8[];
extern u8 data_0210fbe0[];

void func_02049618(void);
void func_02049a00(void);
s32 func_02049b1c(void);
void func_02049b30(void);
void func_02049bb8(void);
void func_02049c14(void);
s32 func_02049c94(void);
void func_02049d00(void);
void func_02049d90(void);
void func_02049e3c(void);
void func_02049f80(void);
void func_0204a1a0(void);
