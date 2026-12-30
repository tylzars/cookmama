#pragma once

#include "types.h"

// Values of RTCWork.mSequence: the request in flight.
enum {
    CLOCK_REQUEST_READ_DATE = 0,
    CLOCK_REQUEST_READ_TIME = 1,
    CLOCK_REQUEST_READ_DATE_TIME = 2,
    CLOCK_REQUEST_WRITE_DATE = 3,
    CLOCK_REQUEST_WRITE_TIME = 4,
    CLOCK_REQUEST_WRITE_DATE_TIME = 5,
    CLOCK_REQUEST_READ_ALARM1_STATUS = 6,
    CLOCK_REQUEST_READ_ALARM2_STATUS = 7,
    CLOCK_REQUEST_READ_ALARM_PARAM = 8,
    CLOCK_REQUEST_WRITE_ALARM1_STATUS = 9,
    CLOCK_REQUEST_WRITE_ALARM2_STATUS = 10,
    CLOCK_REQUEST_WRITE_ALARM1_PARAM = 11,
    CLOCK_REQUEST_WRITE_ALARM2_PARAM = 12,
    CLOCK_REQUEST_WRITE_HOUR_FORMAT = 13,
    CLOCK_REQUEST_WRITE_STATUS2 = 14,
    CLOCK_REQUEST_WRITE_ADJUST = 15,
};

// Status byte of a reply about the clock.
enum {
    CLOCK_REPLY_STATUS_SUCCESS = 0,
    CLOCK_REPLY_STATUS_INVALID_COMMAND = 1,
    CLOCK_REPLY_STATUS_ILLEGAL_STATUS = 2,
    CLOCK_REPLY_STATUS_BUSY = 3,
    CLOCK_REPLY_STATUS_FATAL_ERROR = 4,
};

// mIntrMode of the second status register while the first alarm raises the interrupt.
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
