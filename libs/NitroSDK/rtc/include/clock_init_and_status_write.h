#pragma once

#include "types.h"

void RTC_Init(void);
BOOL RtcSendPxiCommand(u32 command);
BOOL RTCi_WriteRawStatus2Async(void);
