#pragma once

#include "types.h"

struct Unk0200d82c;
struct Unk0200d980Y;
struct Unk0200d980Z;
struct Unk0200d9dcZ;

struct Unk0200d980Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200d980Y {
    /* 000 */ s32 pad_00[16];
    /* 040 */ s32 (*mUnk_40)();
    /* 044 */ struct Unk0200d980Z mUnk_44;
    /* 048 */ s32 pad_48[47];
    /* 104 */ struct Unk0200d980Z *mUnk_104;
    /* 108 */ s32 pad_108[3];
    /* 114 */ s32 mUnk_114;
};

struct Unk0200d9dcZ {
    /* 000 */ s32 pad_00[65];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[3];
    /* 114 */ s32 mUnk_114;
};

void OS_SpinWait(u32);

s32 func_0200d82c(struct Unk0200d82c *a0, s32 a1, s32 a2);
void func_0200d980(void);
void func_0200d9dc(s32 a0, s32 a1, s32 a2);
