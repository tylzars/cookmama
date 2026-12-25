#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0204b8b4Z;
struct Unk0204b978X;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0204b8b4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
};

struct Unk0204b978X {
    /* 0 */ struct Unk020226d0 mUnk_00[7];
};

extern struct Unk0204b978X data_020832c8;
extern struct Unk020d34c4 data_0210fbe8;
extern u8 data_0210fc50[];
extern u8 data_0210fcb8[];
extern u8 data_0210fdf0[];
extern u8 data_0210fe58[];

void func_0204b3a0(void);
struct Unk0210bc6c *func_0204b79c(void);
void func_0204b890(void);
void func_0204b8b4(void);
void func_0204b944(void);
void func_0204b978(void);
