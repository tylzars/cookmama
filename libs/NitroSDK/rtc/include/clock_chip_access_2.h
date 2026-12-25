#pragma once

#include "types.h"

typedef struct RTCDate {
    /* 00 */ s32 mYear;
    /* 04 */ s32 mMonth;
    /* 08 */ s32 mDay;
} RTCDate;

typedef struct Unk020c4c78 {
    /* 00 */ volatile s32 mUnk_00;
    /* 04 */ void (*mUnk_04)();
    /* 08 */ s32 *mUnk_08;
    /* 0c */ s32 *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ void (*mUnk_1c)(void);
    /* 20 */ s32 mUnk_20;
} Unk020c4c78;

void RtcCommonCallback(s32 tag, u32 data, s32 err);
s32 RTC_GetTime(void *time);
