#pragma once

#include "types.h"
#include "code_02005850.h"

struct Unk0200c910Z;
struct Unk0200c9b4Z;
struct Unk0200c9b4Y;

struct Unk0200c910Z {
    /* 00 */ s32 *mUnk_00;
    /* 04 */ s32 pad_04[1];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10[0x8];
    /* 18 */ s32 mUnk_18;
};

struct Unk0200c9b4Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200c9b4Y {
    /* 00 */ s32 *mUnk_00;
    /* 04 */ s32 pad_04[1];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ struct Unk0200c9b4Z mUnk_10;
    /* 14 */ s32 pad_14[1];
    /* 18 */ s32 mUnk_18;
};

extern u8 data_020c4ca0[];
extern s32 data_020c5320;
void MIi_CpuClearFast(u32, void *, u32);

s32 func_0200c800(void);
void func_0200c810(void);
void func_0200c910(u32 a0, u32 a1);
void func_0200c9b4(u32 a0, u32 a1);
void func_0200ca50(void (*a0)());
