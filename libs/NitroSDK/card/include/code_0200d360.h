#pragma once

#include "types.h"

struct Unk0200d69cZ;
struct Unk0200d794Z;

struct Unk0200d69cZ {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s32 mUnk_04;
};

s32 IC_InvalidateRange(s32 a0, s32 a1);
s32 OS_GetDTCMAddress(void);
s32 OS_IrqHandler(s32 a0);
void DC_StoreRange(const void *, u32);

void func_0200d360(struct Unk0200d794Z *a0);
s32 func_0200d460(struct Unk0200d794Z *a0);
void func_0200d5bc(void);
void func_0200d69c(void);
