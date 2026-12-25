#pragma once

#include "types.h"

struct Unk020771b8;
struct Unk020771b8B;
struct Unk020771b8C;
struct Unk020771b8D;

struct Unk020771b8 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 mUnk_0a;
    /* b */ u8 mUnk_0b;
};

struct Unk020771b8B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ struct Unk020771b8D *mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
};

struct Unk020771b8C {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
};

enum Unk020771b8D_08 {
    UNK020771B8D_08_0,
    UNK020771B8D_08_1,
    UNK020771B8D_08_2,
    UNK020771B8D_08_3,
    UNK020771B8D_08_4,
};

struct Unk020771b8D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ enum Unk020771b8D_08 mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ s32 mUnk_10;
};

extern s32 data_02115578;
extern u16 data_02115574;

void func_02077104(void *a0);
s32 func_02077118(s32 a0);
void func_0207712c(s32 a0);
void func_0207713c(void);
void func_020771b8(struct Unk020771b8 *a0, struct Unk020771b8B *a1, struct Unk020771b8C *a2);
