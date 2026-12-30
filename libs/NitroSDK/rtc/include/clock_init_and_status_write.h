#pragma once

#include "clock_bcd_convert_and_result_callback.h"
#include "types.h"

void RTC_Init(void);
BOOL RtcSendPxiCommand(u32 command);
BOOL RTCi_WriteRawStatus2Async(void);

extern RTCWork rtcWork;
