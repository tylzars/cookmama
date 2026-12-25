#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

extern char SDK_IRQ_STACKSIZE[];
extern char SDK_SYS_STACKSIZE[];
extern OSThread OSi_IdleThread;
extern u8 OSi_Initialized[];
extern s32 data_020c2c10;
extern OSThread data_020c2ce4;
void ThreadInitContext(OSThread *, void (*)(u32), u8 *);

void OS_CreateThread(OSThread *thread, void (*func)(), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_InitThread(void);
