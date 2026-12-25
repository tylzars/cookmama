#pragma once

#include "types.h"
#include "main/code_0206fccc.h"

struct Unk0202bc6cY;
struct Unk02071984X;
struct Unk02071984Y;
struct Unk02071af4X;
struct Unk02071af4Y;
struct Unk02071ba8X;
struct Unk02071ba8Y;
struct Unk02071ba8Z;
struct Unk02071cb8X;
struct Unk02071cb8Y;
struct Unk02071cb8Z;
struct Unk02071e7c;
struct Unk02071e7cY;
struct Unk02072024Y;
struct Unk02072024Z;
struct Unk020722b8S;
struct Unk020722b8T;
struct Unk020722b8U;
struct Unk020bfaf8;
struct Unk0210bc6c;
struct Unk02113de4B;

struct Unk02071984X {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0202bc6cY *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk02071984Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02071984Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24[8];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[3];
    /* 54 */ s32 mUnk_54;
};

struct Unk02071af4X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0202bc6cY *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk02071af4Y *mUnk_24;
};

struct Unk02071af4Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24[8];
    /* 44 */ s32 mUnk_44;
};

struct Unk02071ba8X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk02071ba8Z *mUnk_20;
    /* 24 */ struct Unk02071ba8Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02071ba8Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
};

struct Unk02071ba8Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
};

struct Unk02071cb8X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk02071cb8Z *mUnk_20;
    /* 24 */ struct Unk02071cb8Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02071cb8Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
};

struct Unk02071cb8Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
};

struct Unk02071e7c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[5];
};

struct Unk02071e7cY {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02072024Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ struct Unk02072024Z *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
};

struct Unk02072024Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020722b8S {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
    /* 8 */ s32 pad_08[7];
};

struct Unk020722b8U {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 *mUnk_04[6];
};

struct Unk020722b8T {
    /* 0 */ s32 pad_00[1];
    /* 4 */ struct Unk020722b8U mUnk_04[1];
};

struct Unk02113de4B {
    /* 0 */ struct Unk02071e7c mUnk_00[1];
};

extern struct Unk020bfaf8 data_020bfaf8[];
extern u8 data_020c1fb4[];
extern s32 data_02113ddc;
extern struct Unk020722b8T *data_02113de4;
extern struct Unk020722b8S *data_02113de8;
extern u8 data_02113e54[];
extern u8 data_02113ebc[];
extern u8 data_02113f24[];
extern u8 data_02113ff4[];

void func_020717b0(void);
void func_020717ec(void);
void *func_020718dc(void);
void func_02071984(void);
void func_02071af4(void);
void func_02071ba8(void);
void func_02071cb8(void);
void func_02071e7c(void);
void func_02072024(void);
