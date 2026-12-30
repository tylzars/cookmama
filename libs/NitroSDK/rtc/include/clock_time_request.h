#pragma once

#include "types.h"
#include "clock_bcd_convert_and_result_callback.h"

// The time of day as plain numbers.
typedef struct RTCTime {
    /* 00 */ u32 mHour;
    /* 04 */ u32 mMinute;
    /* 08 */ u32 mSecond;
} RTCTime;

RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg);
