#pragma once

#include "types.h"

struct Unk0200d5bcZ;
struct Unk0200d69cY;
struct Unk0200d69cZ;
struct Unk0200d794Z;

struct Unk0200d5bcZ {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[6];
    /* 01c */ s32 mUnk_1c;
    /* 020 */ s32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 pad_2c[3];
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mUnk_44[0xc8];
    /* 10c */ u8 mUnk_10c[0x8];
    /* 114 */ s32 mUnk_114;
};

struct Unk0200d69cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0200d69cZ {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s32 mUnk_04;
};

s32 IC_InvalidateRange(s32 a0, s32 a1);
s32 OS_GetDTCMAddress(void);
s32 OS_IrqHandler(s32 a0);
void DC_StoreRange(const void *, u32);

void func_0200d360(struct Unk0200d794Z *a0);
s32 func_0200d460(s32 a0);
void func_0200d5bc(void);
void func_0200d69c(void);
