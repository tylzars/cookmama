#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "main/code_0201a04c.h"

struct Unk02062284Y;
struct Unk02062548Y;
struct Unk02062548Z;
struct Unk02062a74Z;
struct Unk0206dd7c;
struct Unk0210bc6c;
struct Unk021127ec;

struct Unk02062284Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk02062548Y {
    /* 0 */ s16 mUnk_00[4];
};

struct Unk02062548Z {
    /* 0 */ s16 mUnk_00[4];
};

struct Unk02062a74Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[11];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

extern struct Unk02062548Z data_020843b0;
extern struct Unk02062548Y data_020843b8;
extern s32 data_0211277c;
extern struct Unk021127ec data_021127ec;
extern struct Unk021127ec data_02112854;

void func_02062284(void);
void func_02062348(s32 a0);
void func_02062548(s32 a0);
void func_020626dc(void);
void func_020628cc(void);
void func_02062a74(void);
void func_02062d18(void);
