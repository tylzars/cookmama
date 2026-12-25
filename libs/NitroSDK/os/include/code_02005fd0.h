#pragma once

#include "registers.h"

#define THREAD_STATE_PARKED 0
#define THREAD_STATE_RUNNABLE 1
#define THREAD_STATE_FINISHED 2
#define MEM_REGION_MAIN_RAM 0
#define MEM_REGION_MAIN_RAM_EXTRA 2
#define MEM_REGION_ITCM 3
#define MEM_REGION_DTCM 4
#define MEM_REGION_SHARED 5
#define MEM_REGION_WRAM 6

void OSi_SetTimerReserved(u32 timerNum);
void OSi_CountUpTick(void);
void OS_InitTick(void);
void OS_InitVAlarm(void);
