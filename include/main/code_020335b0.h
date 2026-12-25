#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk020335b0W;
struct Unk02033b1cZ;
struct Unk02033c40Z;
struct Unk02033d64X;
struct Unk02033e20Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020335b0W {
    /* 000 */ struct Unk0210bc6c *mUnk_00[44];
    /* 0b0 */ struct Unk0210bc6c *mUnk_b0;
    /* 0b4 */ struct Unk0210bc6c *mUnk_b4;
    /* 0b8 */ struct Unk0210bc6c *mUnk_b8;
    /* 0bc */ struct Unk0210bc6c *mUnk_bc;
    /* 0c0 */ struct Unk0210bc6c *mUnk_c0;
    /* 0c4 */ struct Unk0210bc6c *mUnk_c4;
    /* 0c8 */ struct Unk0210bc6c *mUnk_c8;
    /* 0cc */ struct Unk0210bc6c *mUnk_cc;
    /* 0d0 */ s32 pad_d0[2];
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ s32 pad_e4[21];
    /* 138 */ struct Unk0210bc6c *mUnk_138;
    /* 13c */ s32 pad_13c[3];
    /* 148 */ struct Unk0210bc6c *mUnk_148;
};

struct Unk02033b1cZ {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ s32 pad_08[40];
    /* a8 */ struct Unk0210bc6c *mUnk_a8;
    /* ac */ struct Unk0210bc6c *mUnk_ac;
};

struct Unk02033c40Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
    /* 40 */ s16 mUnk_40;
    /* 42 */ s16 mUnk_42;
    /* 44 */ s16 mUnk_44;
    /* 46 */ s16 mUnk_46;
    /* 48 */ s16 mUnk_48[24];
};

struct Unk02033d64X {
    /* 0 */ struct Unk020226d0 mUnk_00[6];
};

struct Unk02033e20Z {
    /* 0 */ s32 mUnk_00[14];
};

extern u8 data_02081df8[];
extern struct Unk02033d64X data_02081e30;
extern u8 data_020b45c4[];
extern struct Unk020d34c4 data_0210b9f8;
extern struct Unk020d34c4 data_0210bac8;
extern struct Unk020d34c4 data_0210bb98;
extern u8 data_0210bc00[];

void func_020335b0(void);
struct Unk0210bc6c *func_02033b1c(void);
void func_02033c10(void);
void func_02033c40(void);
void func_02033d30(void);
void func_02033d64(void);
s32 func_02033e20(void);
void func_02033ec8(void);
