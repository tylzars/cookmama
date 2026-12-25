#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0203bc00Z;
struct Unk0203bcb0X;
struct Unk0203bd34X;
struct Unk0203bd34Y;
struct Unk0203bd34Z;
struct Unk0203be8cZ;
struct Unk0203bf5cW;
struct Unk0203bf5cX;
struct Unk0203bf5cY;
struct Unk0203bf5cZ;
struct Unk0203c058Z;
struct Unk0203c10cZ;
struct Unk0203c170;
struct Unk020d34c4;
struct Unk0210b878B;
struct Unk0210bc6c;
struct Unk0210d364;

struct Unk0203bc00Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ u8 pad_3e[0x2];
    /* 40 */ s32 mUnk_40;
};

struct Unk0203bcb0X {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk0203bd34Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0203bd34X {
    /* 0 */ struct Unk0203bd34Z mUnk_00;
};

struct Unk0203bd34Y {
    /* 00 */ struct Unk0203bd34Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0203be8cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0203bf5cW {
    /* 0 */ struct Unk0203bf5cY *mUnk_00[1];
    /* 4 */ struct Unk0203bf5cX *mUnk_04;
};

struct Unk0203bf5cX {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203bf5cY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203bf5cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[12];
    /* 34 */ s16 mUnk_34;
};

struct Unk0203c058Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ s16 mUnk_34;
};

struct Unk0203c10cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0203c170 {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0210d364 {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ struct Unk0203c170 *mUnk_04;
    /* 8 */ struct Unk0210bc6c *mUnk_08;
    /* c */ struct Unk0210bc6c *mUnk_0c;
};

extern struct Unk0203bd34X data_020824b8;
extern struct Unk0203bcb0X data_020824d4;
extern u8 data_020b7100[];
extern struct Unk020d34c4 data_0210d1c0;
extern u8 data_0210d228[];
extern struct Unk020d34c4 data_0210d290;
extern u8 data_0210d2f8[];
extern struct Unk0210b878B *data_0210d360;
extern struct Unk0210bc6c *data_0210d364[];
extern u8 data_0210d36c[];
extern u8 data_0210d370[];

void func_0203b950(void);
s32 func_0203bbbc(void);
void func_0203bbd0(void);
void func_0203bc00(void);
void func_0203bc7c(void);
void func_0203bcb0(void);
s32 func_0203bd34(void);
void func_0203bdc0(void);
void func_0203bdfc(void);
void func_0203be8c(void);
void func_0203bf28(void);
void func_0203bf5c(void);
void func_0203c058(void);
void func_0203c10c(void);
