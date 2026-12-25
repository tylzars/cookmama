#pragma once

#include "types.h"

s32 OS_EnableInterrupts(void);
void OS_Halt(void);

void OSi_IdleThreadProc(void);
