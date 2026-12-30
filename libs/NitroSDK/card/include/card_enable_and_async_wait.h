#pragma once

#include "types.h"
#include "thread_scheduler.h"
#include "card_result_code.h"

extern s32 CARDi_EnableFlag;
extern CARDiCommon gAccessState;

s32 CARDi_WaitAsync(void);
void CARD_Enable(s32 enable);
