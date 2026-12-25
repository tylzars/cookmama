#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0206e6a4.h"

struct Unk020553c0Y;
struct Unk0206fdf0Y;
struct Unk0206fdf0Z;
struct Unk0206ff18Y;
struct Unk0206ff90Y;
struct Unk0206fff8Y;
struct Unk0206fff8Z;
struct Unk020701b0Z;
struct Unk020701fcV;
struct Unk020701fcW;
struct Unk020701fcX;
struct Unk020701fcY;
struct Unk020706b4W;
struct Unk020706b4X;
struct Unk020706b4Y;
struct Unk020bf1b4;
struct Unk020bfaf8;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206fdf0Y {
    /* 00 */ s32 pad_00[8];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ s32 mUnk_24;
};

struct Unk0206fdf0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206ff18Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ s32 mUnk_28;
};

struct Unk0206ff90Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22;
    /* 24 */ s32 mUnk_24;
};

struct Unk0206fff8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206fff8Z *mUnk_1c;
    /* 20 */ s32 pad_20[3];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s32 mUnk_34;
};

struct Unk0206fff8Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk020701b0Z {
    /* 00 */ s32 pad_00[13];
    /* 34 */ s32 mUnk_34;
};

struct Unk020701fcV {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk020701fcY *mUnk_20;
    /* 24 */ struct Unk020701fcW *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk020701fcW {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020701fcX *mUnk_1c;
    /* 20 */ s32 pad_20[8];
    /* 40 */ s16 mUnk_40;
    /* 42 */ s16 mUnk_42;
    /* 44 */ s32 mUnk_44[4];
    /* 54 */ s8 mUnk_54[10];
    /* 5e */ u16 mUnk_5e;
    /* 60 */ s32 pad_60[3];
    /* 6c */ s32 mUnk_6c;
};

struct Unk020701fcX {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk020701fcY {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x6];
    /* 10 */ u16 mUnk_10;
};

struct Unk020706b4W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk020706b4Y *mUnk_20;
    /* 24 */ struct Unk020706b4X *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk020706b4X {
    /* 00 */ s32 pad_00[22];
    /* 58 */ s16 mUnk_58;
    /* 5a */ s16 mUnk_5a;
    /* 5c */ s16 mUnk_5c;
};

struct Unk020706b4Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020bfaf8 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ s16 mUnk_06[1];
    /* 8 */ u8 pad_08[0x6];
    /* e */ u16 mUnk_0e[13];
};

extern s32 data_020bf000[];
extern struct Unk020bf1b4 data_020bf1b4[];
extern struct Unk020bf1b4 data_020bf254[];
extern s32 data_020bf708[];
extern struct Unk020bfaf8 *data_02113b5c;
extern struct Unk020d34c4 data_02113b6c;

void func_0206fccc(void);
void func_0206fdf0(void);
void func_0206ff18(void);
void func_0206ff90(void);
void func_0206fff8(void);
void func_020701b0(void);
void func_020701fc(void);
void func_020706b4(void);
