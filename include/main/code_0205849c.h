#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205849cX;
struct Unk02058f10X;
struct Unk02058f10Y;
struct Unk02058f10Z;
struct Unk02059084Y;
struct Unk02083ddc;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205849cX {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[19];
    /* 68 */ s32 mUnk_68;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u16 mUnk_6e;
    /* 70 */ s32 pad_70[4];
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
};

struct Unk02083ddc {
    /* 00 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk02058f10Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02058f10X {
    /* 0 */ struct Unk02058f10Z mUnk_00;
};

struct Unk02058f10Y {
    /* 00 */ struct Unk02058f10Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02059084Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[3];
    /* 2c */ s32 mUnk_2c;
};

extern struct Unk02058f10X data_02083dc0;
extern struct Unk02083ddc data_02083ddc;
extern s32 (*data_020bbd60[])();
extern void (*data_02111914)();
extern struct Unk020d34c4 data_02111918;
extern struct Unk020d34c4 data_02111980;
extern struct Unk020d34c4 data_021119e8;
extern struct Unk020d34c4 data_02111a50;

s32 func_0205849c(void);
void func_0205891c(void);
void func_0205899c(void);
void func_02058a78(void);
void func_02058ac0(void);
void func_02058d94(void);
void func_02058e28(void);
void func_02058e5c(void);
s32 func_02058f10(void);
void func_02058f98(void);
void func_02058fb4(void);
void func_02058ff0(void);
void func_02059084(void);
