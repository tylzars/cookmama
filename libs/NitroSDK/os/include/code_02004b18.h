#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

struct Unk020050f8;
struct Unk0200563c;

struct Unk020050f8 {
    /* 0 */ struct Unk0200563c *mUnk_00;
    /* 4 */ struct Unk0200563c *mUnk_04;
};

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32);

void OS_WakeupThread(OSThreadQueue *a0);
void OS_SleepThread(OSThreadQueue *a0);
void func_02004bec(void);
void OSi_ExitThread(u32 a0);
