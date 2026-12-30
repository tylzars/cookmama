#pragma once

#include "real_time_clock_requests.h"
#include "types.h"

void RTC_Init(void);
BOOL RtcSendPxiCommand(u32 command);
BOOL RTCi_WriteRawStatus2Async(void);

extern RTCWork rtcWork;
