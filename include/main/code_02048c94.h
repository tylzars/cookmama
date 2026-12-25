#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02048c94W;
struct Unk02048c94X;
struct Unk020492e4Z;
struct Unk02049388X;
struct Unk02049408X;
struct Unk02049408Y;
struct Unk02049408Z;
struct Unk02049594Z;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210f8a8;

struct Unk02048c94W {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ s32 pad_08[27];
    /* 74 */ struct Unk02048c94X *mUnk_74;
    /* 78 */ s32 pad_78[27];
    /* e4 */ struct Unk0210bc6c *mUnk_e4;
};

struct Unk02048c94X {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk020492e4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u8 pad_34[0x1e];
    /* 52 */ u16 mUnk_52;
};

struct Unk02049388X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02049408Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02049408X {
    /* 0 */ struct Unk02049408Z mUnk_00;
};

struct Unk02049408Y {
    /* 0 */ struct Unk02049408Z mUnk_00;
};

struct Unk02049594Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
    /* 20 */ s16 *mUnk_20;
    /* 24 */ s32 *mUnk_24;
};

struct Unk0210f8a8 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[20];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
};

extern struct Unk02049408X data_020830dc;
extern struct Unk02049388X data_020830f8;
extern struct Unk020d34c4 data_0210f7d8;
extern u8 data_0210f840[];
extern struct Unk0210f8a8 data_0210f8a8;
extern struct Unk020d34c4 data_0210f968;

void func_02048c94(void);
s32 func_02049288(void);
void func_0204929c(void);
void func_020492e4(void);
void func_02049354(void);
void func_02049388(void);
s32 func_02049408(void);
void func_02049474(void);
void func_020494b0(void);
void func_0204953c(void);
void func_02049560(void);
void func_02049594(void);
