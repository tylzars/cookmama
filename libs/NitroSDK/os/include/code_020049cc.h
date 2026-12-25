#pragma once

#include "types.h"
#include "code_020048dc.h"

s32 OS_GetProcMode(void);
OSThread *OS_SaveContext(OSThread *a0);
extern u32 OSi_RescheduleCount;
extern OSThreadInfo OSi_ThreadInfo;
extern s32 (*data_020c2c08)();
extern OSThread **data_020c2c0c;
void OS_LoadContext(u8 *);

void OSi_RescheduleThread(void);
