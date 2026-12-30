#pragma once

#include "types.h"

typedef struct RTCDate {
    /* 00 */ s32 mYear;
    /* 04 */ s32 mMonth;
    /* 08 */ s32 mDay;
} RTCDate;

void RtcCommonCallback(s32 tag, u32 data, s32 err);
s32 RTC_GetTime(void *time);
