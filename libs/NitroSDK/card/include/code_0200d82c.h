#pragma once

#include "types.h"
#include "code_0200c754.h"

struct Unk0200d9dcZ;

struct Unk0200d9dcZ {
    /* 000 */ s32 pad_00[65];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[3];
    /* 114 */ s32 mUnk_114;
};

void OS_SpinWait(u32);

s32 func_0200d82c(CARDiCommon *a0, s32 a1, s32 a2);
void func_0200d980(void);
void func_0200d9dc(s32 a0, s32 a1, s32 a2);
