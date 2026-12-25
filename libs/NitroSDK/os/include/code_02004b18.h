#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32);

void OS_WakeupThread(OSThreadQueue *a0);
void OS_SleepThread(OSThreadQueue *a0);
void func_02004bec(void);
void OSi_ExitThread(u32 a0);
