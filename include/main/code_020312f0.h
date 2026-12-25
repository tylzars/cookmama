#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk020317b8Z;
struct Unk02031a8cZ;
struct Unk02031ac0W;
struct Unk02031ac0Y;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc68;
struct Unk0210b584;
struct Unk0210bc6c;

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

struct Unk0210b584 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[56];
    /* e0 */ struct Unk0210bc6c *mUnk_e0;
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

struct Unk02081b68B {
    /* 00 */ s32 mUnk_00[7];
};

struct Unk02081b68 {
    /* 00 */ struct Unk02081b68B mUnk_00[2];
};

struct Unk02081ba0 {
    /* 00 */ struct Unk020226d0 mUnk_00[6];
};

extern struct Unk02081b68 data_02081b68;
extern struct Unk02081ba0 data_02081ba0;
extern u8 data_020b05e4[];
extern struct Unk02031ac0W data_020b061c[];
extern struct Unk020d34c4 data_0210b2d8;
extern struct Unk020d34c4 data_0210b478;
extern u8 data_0210b4e0[];
extern s32 data_0210b54c;
extern s16 data_0210b550[];
extern struct Unk0210b584 data_0210b584;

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
