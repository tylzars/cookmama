#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02031cc4Y;
struct Unk02031cc4Z;
struct Unk02032068Z;
struct Unk02032464Z;
struct Unk02032598;
struct Unk02032598V;
struct Unk02032598W;
struct Unk02032598Y;
struct Unk02032598Z;
struct Unk0203270cW;
struct Unk0203270cY;
struct Unk0203270cZ;
struct Unk020327f8Z;
struct Unk020379c8;
struct Unk0204072c;
struct Unk0204072cB;
struct Unk02040810;
struct Unk02081d30;
struct Unk02081d30B;
struct Unk020b0604;
struct Unk020b0606;
struct Unk020b0618;
struct Unk020b061a;
struct Unk020b21c4;
struct Unk020d3328;
struct Unk020d34c4;
struct Unk0210b8ac;
struct Unk0210bc6c;

struct Unk02031cc4Y {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u16 mUnk_02;
};

struct Unk02031cc4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
};

struct Unk02032068Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ s16 mUnk_34;
};

struct Unk02032464Z {
    /* 00 */ u8 pad_00[0x32];
    /* 32 */ s16 mUnk_32;
};

struct Unk02032598 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s16 mUnk_08;
};

struct Unk02032598V {
    /* 000 */ struct Unk02032598W *mUnk_00[81];
    /* 144 */ struct Unk02032598Y *mUnk_144;
};

struct Unk02032598W {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02032598Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk02032598Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s16 *mUnk_34;
};

struct Unk0203270cW {
    /* 000 */ struct Unk0210bc6c *mUnk_00[78];
    /* 138 */ struct Unk0210bc6c *mUnk_138;
    /* 13c */ s32 pad_13c[2];
    /* 144 */ struct Unk0203270cY *mUnk_144;
};

struct Unk0203270cY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk0203270cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mUnk_24;
    /* 28 */ s32 pad_28[3];
    /* 34 */ s16 *mUnk_34;
};

struct Unk020327f8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
};

struct Unk02081d30B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk020379c8 {
    /* 00 */ struct Unk02081d30B mUnk_00;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 pad_18[4];
};

struct Unk0204072c {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0204072cB {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02040810 {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk02081cc8B {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk02081cc8 {
    /* 00 */ struct Unk02081cc8B mUnk_00[26];
};

struct Unk02081c90B {
    /* 00 */ s32 mUnk_00[7];
};

struct Unk02081c90 {
    /* 00 */ struct Unk02081c90B mUnk_00[2];
};

struct Unk02081d30 {
    /* 00 */ struct Unk020226d0 mUnk_00[5];
};

struct Unk020b0604 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020b0606 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020b0618 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk020b061a {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk020b21c4 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ s16 mUnk_0a;
    /* c */ s16 mUnk_0c;
    /* e */ u8 pad_0e[0x16];
};

struct Unk0210b8ac {
    /* 000 */ struct Unk0210bc6c *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ u8 pad_08[0x24];
    /* 02c */ struct Unk0210bc6c *mUnk_2c;
    /* 030 */ u8 pad_30[0x18];
    /* 048 */ struct Unk0204072c *mUnk_48;
    /* 04c */ s32 mUnk_4c;
    /* 050 */ s32 mUnk_50;
    /* 054 */ s32 mUnk_54;
    /* 058 */ s32 mUnk_58;
    /* 05c */ struct Unk0210bc6c *mUnk_5c;
    /* 060 */ u8 pad_60[0x8];
    /* 068 */ struct Unk0204072cB *mUnk_68;
    /* 06c */ struct Unk0210bc6c *mUnk_6c;
    /* 070 */ s32 mUnk_70;
    /* 074 */ u8 pad_74[0x8];
    /* 07c */ struct Unk02040810 *mUnk_7c;
    /* 080 */ u8 pad_80[0x28];
    /* 0a8 */ s32 mUnk_a8;
    /* 0ac */ s32 mUnk_ac;
    /* 0b0 */ struct Unk0210bc6c *mUnk_b0;
    /* 0b4 */ struct Unk0210bc6c *mUnk_b4;
    /* 0b8 */ struct Unk0210bc6c *mUnk_b8;
    /* 0bc */ struct Unk0210bc6c *mUnk_bc;
    /* 0c0 */ struct Unk0210bc6c *mUnk_c0;
    /* 0c4 */ struct Unk0210bc6c *mUnk_c4;
    /* 0c8 */ struct Unk0210bc6c *mUnk_c8;
    /* 0cc */ struct Unk0210bc6c *mUnk_cc;
    /* 0d0 */ u8 pad_d0[0x8];
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ u8 pad_e4[0x54];
    /* 138 */ struct Unk0210bc6c *mUnk_138;
    /* 13c */ s32 mUnk_13c;
    /* 140 */ s32 mUnk_140;
    /* 144 */ struct Unk02032598 *mUnk_144;
    /* 148 */ struct Unk0210bc6c *mUnk_148;
};

extern struct Unk02081c90 data_02081c90;
extern struct Unk02081cc8 data_02081cc8;
extern struct Unk02081d30 data_02081d30;
extern struct Unk020b0604 data_020b0604[];
extern struct Unk020b0606 data_020b0606[];
extern struct Unk020b0618 data_020b0618[];
extern struct Unk020b061a data_020b061a[];
extern u8 data_020b08b4[];
extern struct Unk020d3328 *data_0210b548;
extern struct Unk020d34c4 data_0210b66c;
extern u8 data_0210b6d4[];
extern struct Unk020d34c4 data_0210b73c;
extern struct Unk020d34c4 data_0210b7a4;
extern u8 data_0210b80c[];
extern s16 data_0210b874;
extern struct Unk020b21c4 *data_0210b87c;
extern struct Unk0210bc6c *data_0210b8ac[0x53];
extern u8 data_0210b9f0[];
extern u8 data_0210ba60[];

void func_02031cc4(void);
void func_02031f18(void);
s32 func_02032024(void);
void func_02032038(void);
void func_02032068(void);
void func_02032140(void);
void func_02032174(void);
s32 func_02032258(void);
void func_02032300(void);
void func_0203233c(void);
s32 func_020323fc(s32 a0);
void func_02032410(s32 a0);
void func_02032430(void);
void func_02032464(void);
void func_020324b4(s32 a0);
void func_02032598(void);
void func_020326c0(void);
void func_0203270c(void);
void func_020327f8(void);
