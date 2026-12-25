#pragma once

#include "registers.h"

void OSi_SetTimerReserved(u32 timerNum);
void OSi_CountUpTick(void);
void OS_InitTick(void);
void OS_InitVAlarm(void);
