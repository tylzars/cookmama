#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_020352f4.h"

struct Unk020226d0;
struct Unk020366e0Z;
struct Unk020367f0X;
struct Unk020368f4Z;
struct Unk02036b74X;
struct Unk02036f34;
struct Unk02036f34B;
struct Unk020b4cf4;
struct Unk020b5354;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210c0b0;
struct Unk0210c0bc;

struct Unk020366e0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mUnk_3e;
    /* 40 */ u16 mUnk_40;
};

struct Unk020367f0X {
    /* 0 */ struct Unk020226d0 mUnk_00[7];
};

struct Unk020368f4Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02036b74X {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk02036f34 {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk02036f34B {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0210c0b0 {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ struct Unk0210bc6c *mUnk_04;
    /* 8 */ struct Unk0210bc6c *mUnk_08;
};

extern u8 data_02081f20[];
extern struct Unk020367f0X data_02081f58;
extern struct Unk020b4cf4 data_020b4cf4[];
extern struct Unk020b5354 data_020b5354[];
extern u8 data_020b58f4[];
extern u8 data_0210bfdc[];
extern u8 data_0210c044[];
extern struct Unk0210c0b0 data_0210c0b0;
extern struct Unk0210bc6c *data_0210c0bc[0x12];
extern s16 data_0210c104[0x50];
extern struct Unk020d34c4 data_0210c20c;
extern struct Unk0210bc6c *data_0210c344[0x168];

void func_020365a4(void);
void func_02036698(void);
void func_020366e0(void);
void func_020367bc(void);
void func_020367f0(void);
s32 func_020368f4(void);
void func_0203699c(void);
void func_020369dc(void);
void func_02036b74(void);
void func_02036eb8(void);
