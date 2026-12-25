#pragma once

#include "types.h"
#include "code_0200b980.h"
#include "code_0200ba3c.h"
#include "thread_scheduler_2.h"

extern u32 PMi_LCDCount;
extern PMData16 PMi_RegisterBuffer[4];
extern volatile s32 PMi_SleepEndFlag;
extern volatile s32 PMi_SyncFlag;
extern PMiWork PMi_Work;
extern u16 data_020c4c0c;
extern OSMutex data_020c4c34;

void PMi_CommonCallback(s32 tag, s32 data, s32 err, s32 a3);
void PM_Init(void);
