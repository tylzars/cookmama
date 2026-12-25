#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk020312f0Y;
struct Unk02031694Z;
struct Unk020317b8Z;
struct Unk02031878X;
struct Unk02031918Z;
struct Unk02031a8cZ;
struct Unk02031ac0W;
struct Unk02031ac0Y;
struct Unk02031ac0Z;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc68;
struct Unk0210bc6c;

struct Unk020312f0Y {
    /* 000 */ struct Unk0210bc6c *mUnk_00[1];
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ s32 pad_08[50];
    /* 0d0 */ struct Unk0210bc6c *mUnk_d0;
    /* 0d4 */ struct Unk0210bc6c *mUnk_d4;
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ struct Unk0210bc6c *mUnk_e4;
    /* 0e8 */ struct Unk0210bc6c *mUnk_e8;
    /* 0ec */ struct Unk0210bc6c *mUnk_ec;
    /* 0f0 */ struct Unk0210bc6c *mUnk_f0;
    /* 0f4 */ s32 pad_f4[1];
    /* 0f8 */ struct Unk0210bc6c *mUnk_f8;
    /* 0fc */ struct Unk0210bc6c *mUnk_fc;
    /* 100 */ struct Unk0210bc6c *mUnk_100;
    /* 104 */ s32 pad_104[1];
    /* 108 */ struct Unk0210bc6c *mUnk_108;
};

struct Unk02031694Z {
    /* 00 */ s32 pad_00[2];
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c;
    /* 10 */ s32 pad_10[40];
    /* b0 */ struct Unk0210bc6c *mUnk_b0;
    /* b4 */ struct Unk0210bc6c *mUnk_b4;
};

struct Unk020317b8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
};

struct Unk02031878X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02031918Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02031a8cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
};

struct Unk02031ac0W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk02031ac0Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[5];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 *mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 *mUnk_34;
    /* 38 */ s16 mUnk_38;
};

struct Unk02031ac0Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0210bc68 {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ u8 *mUnk_28;
    /* 2c */ u8 *mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
};

extern u8 data_02081b68[];
extern struct Unk02031878X data_02081ba0;
extern u8 data_020b05e4[];
extern struct Unk02031ac0W data_020b061c[];
extern struct Unk020d34c4 data_0210b2d8;
extern struct Unk020d34c4 data_0210b478;
extern u8 data_0210b4e0[];
extern s32 data_0210b54c;
extern u16 data_0210b550[];
extern struct Unk0206dd7c *data_0210b584[];

void func_020312f0(void);
struct Unk0210bc6c *func_02031694(void);
void func_02031788(void);
void func_020317b8(void);
void func_02031844(void);
void func_02031878(void);
s32 func_02031918(void);
void func_020319c0(void);
void func_02031a00(void);
void func_02031a8c(void);
void func_02031ac0(void);
