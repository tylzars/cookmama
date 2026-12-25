#pragma once

#include "types.h"
#include "main/code_0201c690.h"
#include "main/code_020194b8.h"

struct Unk02066decV;
struct Unk02067134Y;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02066decV {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk02067134Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk02067134Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

extern void (*data_020bd994[])();
extern void (*data_02112d48)();
extern struct Unk020d34c4 data_02112d4c;
extern struct Unk020d34c4 data_02112db4[];
extern struct Unk020d34c4 data_02112e1c[];
extern struct Unk020d34c4 data_02112e84[];
extern struct Unk020d34c4 data_02112f60[];

void func_02066cf4(void);
void func_02066d10(void);
void func_02066d4c(void);
void func_02066de0(void);
void func_02066dec(void);
void func_02066e98(void);
void func_02066ff8(void);
void func_02067134(void);
void func_0206732c(void);
void func_020673d8(void);
void func_02067444(void);
void func_02067480(void);
void func_02067560(void);
void func_02067608(void);
void func_0206763c(void);
s32 func_020676c0(void);
void func_02067748(void);
void func_02067764(void);
void func_020677a0(void);
void func_02067848(void);
void func_020678d8(void);
