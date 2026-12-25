#pragma once

#include "types.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "main/code_020194b8.h"

struct Unk0201a04cY;
struct Unk0201a3b0;
struct Unk0201a7bcY;
struct Unk0202b4b8X;
struct Unk0202b4b8;
struct Unk0202b544;
struct Unk0202bb50;
struct Unk0202beb4;
struct Unk0202bf38;
struct Unk0206dd7c;
struct Unk02076bc0;
struct Unk02076dacB;
struct Unk02076e58;
struct Unk02076ee4;
struct Unk0207754c;
struct Unk020775bc;
struct Unk02077834;
struct Unk020788f8;
struct Unk02078a18D;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk021127ec;

struct Unk0201a04cY {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

struct Unk0201a3b0 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ struct Unk0210bc6c *mUnk_40;
};

struct Unk0201a7bcY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 (*mUnk_2c)();
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk0202b3f8 {
    /* 00 */ u8 pad_00[0xb];
    /* 0b */ u8 mUnk_0b;
    /* 0c */ struct Unk0202b4b8 *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u8 pad_1c[0x10];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0202b4b8 {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk0202b544 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c[0xe];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0202bb50 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 mUnk_04;
};

struct Unk0202beb4 {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
};

struct Unk0202bf38 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0206dd7c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s32 pad_10[1];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u8 pad_18[0x2];
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u8 pad_1e[0x6];
    /* 24 */ struct Unk0202b4b8X *mUnk_24;
    /* 28 */ struct Unk0207754c *mUnk_28;
};

struct Unk02076bc0 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ NNSG2dAnimSequenceData *mUnk_04;
};

struct Unk02076dacB {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ struct Unk02078a18D *mUnk_04;
};

struct Unk02076e58 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ struct Unk0202bb50 *mUnk_04;
    /* 8 */ struct Unk0202bf38 mUnk_08;
};

struct Unk02076ee4 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ void *mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ struct Unk02076dacB *mUnk_0c;
    /* 10 */ u8 pad_10[0x4];
    /* 14 */ void *mUnk_14;
};

struct Unk020775bc {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 (*mUnk_08)();
    /* c */ u16 mUnk_0c;
    /* e */ u8 pad_0e[0x2];
};

struct Unk020788f8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u8 pad_14[0x8];
};

struct Unk0207754c {
    /* 00 */ u32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ struct Unk02077834 *mUnk_18;
    /* 1c */ struct Unk020775bc mUnk_1c;
    /* 2c */ struct Unk02076e58 *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ struct Unk020788f8 mUnk_38;
};

struct Unk02077834 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ s32 mUnk_08;
    /* c */ struct Unk0202beb4 *mUnk_0c;
};

struct Unk0210bc6c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ struct Unk021127ec *mUnk_20;
    /* 24 */ struct Unk0202b4b8X *mUnk_24;
    /* 28 */ struct Unk0207754c *mUnk_28;
};

struct Unk021127ec {
    /* 00 */ s32 pad_00[8];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
    /* 24 */ struct Unk02076bc0 *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ struct Unk0202b4b8 mUnk_34;
    /* 35 */ u8 pad_35[0x17];
    /* 4c */ u8 mUnk_4c[0x8];
    /* 54 */ s32 mUnk_54;
};

extern s32 data_020d34a8;
extern s32 data_020d34ac;
extern s32 data_020d34b0;
extern s32 (*data_020d34b8)();
extern struct Unk020d34c4 data_020d34c4;
extern u8 data_020d36cc[];
extern u8 data_020d3734[];

void func_0201a04c(void);
void func_0201a3b0(struct Unk0201a3b0 *a0);
void func_0201a50c(void);
void func_0201a7bc(void);
