#pragma once

#include "types.h"

#define CLOCK_YEAR_COUNT 100
#define CLOCK_MONTH_MAX 12
#define CLOCK_DAY_MAX 31
#define CLOCK_LEAP_YEAR_MASK 3
#define CLOCK_MARCH 3
#define RTC_PXI_TAG 5
#define RAW_DATE ((RTCRawDate *) 0x027ffde8)
#define RAW_TIME ((RTCRawTime *) 0x027ffdec)
#define RAW_STAT ((RTCRawStat *) 0x027ffdea)
#define RAW_ALARM ((RTCRawAlarm *) 0x027ffdec)
#define CLOCK_ALARM_INTR_MODE_NONE 0
#define CLOCK_ALARM_INTR_MODE_ALARM1 4

typedef enum RTCResult {
    RTC_RESULT_SUCCESS = 0,
    RTC_RESULT_BUSY,
    RTC_RESULT_ILLEGAL_PARAMETER,
    RTC_RESULT_SEND_ERROR,
    RTC_RESULT_INVALID_COMMAND,
    RTC_RESULT_ILLEGAL_STATUS,
    RTC_RESULT_FATAL_ERROR,
    RTC_RESULT_MAX
} RTCResult;

typedef void (*RTCCallback)(RTCResult result, void *arg);

typedef void (*RTCInterrupt)(void);

// The real time clock request being handled: mLock, mCallback with mCallbackArg, the mBuffer result words, mSequence,
// mIndex, mInterrupt and mCommonResult.
typedef struct RTCWork {
    // Nonzero while a request is in flight.
    /* 00 */ vu32 mLock;
    // Called once with the result and mCallbackArg when the request finishes (cleared first).
    /* 04 */ RTCCallback mCallback;
    /* 08 */ void *mBuffer[2];
    /* 10 */ void *mCallbackArg;
    // Which request is in flight.
    /* 14 */ u32 mSequence;
    // Nonzero between sending a status register write and its reply.
    /* 18 */ u32 mIndex;
    // Called without arguments when command 0x30 arrives.
    /* 1c */ RTCInterrupt mInterrupt;
    // Result of the last waiting call.
    /* 20 */ RTCResult mCommonResult;
} RTCWork;

void RtcGetResultCallback(RTCResult result, void *arg);
u32 RtcBCD2HEX(u32 bcd);

void RtcWaitBusy(void);
