#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

typedef struct Unk0200fbc4F {
    /* 00 */ struct Unk0200fbc4F *mUnk_00;
    /* 04 */ u32 mUnk_04a : 1;
    /* 04 */ u32 mUnk_04b : 31;
    /* 08 */ void (*mUnk_08)();
    /* 0c */ void (*mUnk_0c)();
    /* 10 */ u8 mUnk_10[0x10];
} Unk0200fbc4F;

typedef struct Unk02011324D {
    /* 00 */ OSThread mUnk_00;
    /* c0 */ Unk0200fbc4F *volatile mUnk_c0;
    /* c4 */ Unk0200fbc4F mUnk_c4;
    /* e4 */ u8 mUnk_e4[4];
} Unk02011324D;

u32 MBi_IsTaskBusy(Unk0200fbc4F *a);
void MBi_InitTaskInfo(void *a);
s32 MBi_IsTaskAvailable(void);
