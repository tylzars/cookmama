#pragma once

#include "types.h"
#include "code_0200563c.h"

struct Unk020057c8;
struct Unk0200bbe0X;
struct Unk0200bbe0Y;
struct Unk0200bbe0Z;
struct Unk020c4c24;

struct Unk0200bbe0X {
    /* 0 */ u16 *mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk0200bbe0Y {
    /* 0 */ s32 pad_00[3];
    /* c */ s32 *mUnk_0c;
};

struct Unk0200bbe0Z {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk020c4c24 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 (*mUnk_04)();
    /* 8 */ s32 mUnk_08;
};

extern s32 PMi_LCDCount;
extern struct Unk0200bbe0Z PMi_RegisterBuffer[];
extern s32 PMi_SleepEndFlag;
extern s32 PMi_SyncFlag;
extern struct Unk0200bbe0Y PMi_Work;
extern u16 data_020c4c0c;
extern struct Unk020057c8 data_020c4c34;
extern struct Unk0200bbe0X data_020c4c50[];

void func_0200bbe0(s32 a0, s32 a1, s32 a2, s32 a3);
void PM_Init(void);
