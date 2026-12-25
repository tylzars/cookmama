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

void func_02004d2c(OSThread *a0, void (*a1)(), void *a2, void *a3, u32 a4, u32 a5);
void func_02004e34(void);
