#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0205849cX;
struct Unk0205849cZ;
struct Unk0205891cZ;
struct Unk0205899cZ;
struct Unk02058a78Z;
struct Unk02058ac0X;
struct Unk02058ac0Y;
struct Unk02058ac0Z;
struct Unk02058d94Z;
struct Unk02058e5cY;
struct Unk02058e5cZ;
struct Unk02058f10X;
struct Unk02058f10Y;
struct Unk02058f10Z;
struct Unk02059084Y;
struct Unk02059084Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205849cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205849cZ *mUnk_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[17];
    /* 68 */ s32 mUnk_68;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u16 mUnk_6e;
    /* 70 */ s32 pad_70[4];
    /* 80 */ s32 mUnk_80;
};

struct Unk0205849cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0205891cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[21];
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 pad_6c[5];
    /* 80 */ s32 mUnk_80;
};

struct Unk0205899cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[25];
    /* 68 */ s32 mUnk_68;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u8 pad_6e[0x16];
    /* 84 */ s32 mUnk_84;
};

struct Unk02058a78Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[32];
    /* 84 */ s32 mUnk_84;
};

struct Unk02058ac0Y {
    /* 0 */ s32 pad_00[1];
};

struct Unk02058ac0X {
    /* 00 */ struct Unk02058ac0Y mUnk_00[7];
    /* 1c */ struct Unk02058ac0Z *mUnk_1c;
    /* 20 */ struct Unk02058ac0Z *mUnk_20;
    /* 24 */ struct Unk02058ac0Z *mUnk_24;
};

struct Unk02058ac0Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk02058d94Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[25];
    /* 68 */ u8 mUnk_68[0x1c];
    /* 84 */ s32 mUnk_84;
};

struct Unk02058e5cY {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk02058e5cZ {
    /* 0 */ s32 mUnk_00[4];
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
    /* 1c */ struct Unk02059084Z *mUnk_1c;
    /* 20 */ s32 pad_20[3];
    /* 2c */ s32 mUnk_2c;
};

struct Unk02059084Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

extern struct Unk02058f10X data_02083dc0;
extern u8 data_02083ddc[];
extern s32 (*data_020bbd60[])();
extern s32 (*data_02111914)();
extern struct Unk020d34c4 data_02111918;
extern u8 data_02111980[];
extern u8 data_021119e8[];
extern u8 data_02111a50[];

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
