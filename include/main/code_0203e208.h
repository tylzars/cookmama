#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

struct Unk0203e208X;
struct Unk0203e208Y;
struct Unk0203e208Z;
struct Unk0203e42cU;
struct Unk0203e42cY;
struct Unk0203e42cZ;
struct Unk0203e42c_108;
struct Unk0203e768Y;
struct Unk0203e9b4Z;
struct Unk0203eb8cZ;
struct Unk02081d30B;
struct Unk02082740;
struct Unk020b77b0;
struct Unk020b77b4;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210db58;
struct Unk0210db6c;
struct Unk0210ddc4;

struct Unk0203e208X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 *mUnk_20;
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 *mUnk_2c;
};

struct Unk0203e208Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk0203e208Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203e42cU {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 *mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 *mUnk_2c;
};

struct Unk0203e42cY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
};

struct Unk0203e42cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203e42c_108 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

struct Unk0203e768Y {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0203e9b4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
};

struct Unk0203eb8cZ {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02082740 {
    /* 0 */ struct Unk02081d30B mUnk_00;
};

struct Unk020b77b0 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk020b77b4 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0210db58 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

struct Unk0210db6c {
    /* 00 */ struct Unk0210bc6c *mUnk_00[14];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

struct Unk0210ddc4 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ u8 pad_2c[0x28];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ struct Unk0210bc6c *mUnk_60;
    /* 64 */ struct Unk0210bc6c *mUnk_64;
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ struct Unk0210bc6c *mUnk_74;
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ struct Unk0210bc6c *mUnk_7c;
    /* 80 */ struct Unk0210bc6c *mUnk_80;
    /* 84 */ struct Unk0210bc6c *mUnk_84;
    /* 88 */ struct Unk0210bc6c *mUnk_88;
};

extern u8 data_02082708[];
extern struct Unk02082740 data_02082740;
extern u8 data_020b77b2[];
extern struct Unk020b77b4 data_020b77b4[];
extern u8 data_020b77e8[];
extern struct Unk0203e42c_108 data_0210db5a[];
extern struct Unk0210db6c data_0210db6c;
extern struct Unk020d34c4 data_0210dba8;
extern struct Unk020d34c4 data_0210dc78;
extern struct Unk020d34c4 data_0210dce0;
extern u8 data_0210dd48[];
extern struct Unk0210bc6c *data_0210ddc4[];

void func_0203e208(void);
void func_0203e42c(void);
void func_0203e768(void);
struct Unk0210bc6c *func_0203e904(void);
void func_0203e984(void);
void func_0203e9b4(void);
void func_0203ea6c(void);
void func_0203eaa0(void);
s32 func_0203eb8c(void);
void func_0203ec34(void);
void func_0203ec70(void);
s32 func_0203ed34(s32 a0, s32 a1);
void func_0203edf4(void);
