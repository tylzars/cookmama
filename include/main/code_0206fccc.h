#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0206e6a4.h"

struct Unk0206fdf0Z;
struct Unk0206ff90Y;
struct Unk020701fcV;
struct Unk020701fcW;
struct Unk020bf1b4;
struct Unk020bfaf8;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0206fdf0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206ff90Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk020701fcV {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk020701fcW *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk020701fcW {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[8];
    /* 40 */ s16 mUnk_40;
    /* 42 */ s16 mUnk_42;
    /* 44 */ s32 mUnk_44[4];
    /* 54 */ s8 mUnk_54[4];
    /* 58 */ s16 mUnk_58;
    /* 5a */ s16 mUnk_5a;
    /* 5c */ s16 mUnk_5c;
    /* 5e */ u16 mUnk_5e;
    /* 60 */ s32 pad_60[3];
    /* 6c */ s32 mUnk_6c;
};

struct Unk020bfaf8 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ s16 mUnk_06[4];
    /* e */ u16 mUnk_0e[5];
    /* 18 */ char *mUnk_18[4];
};

extern s32 data_020bf000[];
extern struct Unk020bf1b4 data_020bf1b4[];
extern struct Unk020bf1b4 data_020bf254[];
extern s32 data_020bf708[];
extern struct Unk020bfaf8 *data_02113b5c;
extern struct PictureFiles data_02113b6c;

void func_0206fccc(void);
void func_0206fdf0(void);
void func_0206ff18(void);
void func_0206ff90(void);
void func_0206fff8(void);
void func_020701b0(void);
void func_020701fc(void);
void func_020706b4(void);
