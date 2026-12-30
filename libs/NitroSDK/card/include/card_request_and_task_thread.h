#pragma once

#include "types.h"
#include "card_result_code.h"

void OS_SpinWait(u32);

s32 CARDi_Request(CARDiCommon *common, s32 reqType, s32 retryCount);
void CARDi_TaskThread(void);
void CARDi_OnFifoRecv(s32 tag, s32 data, s32 err);
