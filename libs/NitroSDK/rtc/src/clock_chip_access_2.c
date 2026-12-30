#include "clock_chip_access_2.h"
#include "real_time_clock_requests.h"
#include "clock_time_request.h"
#include "clock_init_and_status_write.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"

extern RTCWork rtcWork;
void RtcWaitBusy(void);
s32 RTC_GetDayOfWeek(RTCDate *date);

s32 RTC_GetTime(void *time) {
    s32 result = RTC_GetTimeAsync(time, (RTCCallback) RtcGetResultCallback, (void *) 0);

    rtcWork.mCommonResult = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return rtcWork.mCommonResult;
}

void RtcCommonCallback(s32 tag, u32 data, s32 err) {
    s32 *buffer;
    s32 result;
    u8 pxiCommand;
    s32 status;

    if (err) {
        if (rtcWork.mIndex) {
            rtcWork.mIndex = 0;
        }
        if (rtcWork.mLock) {
            rtcWork.mLock = 0;
        }
        if (rtcWork.mCallback) {
            RTCCallback callback = rtcWork.mCallback;
            rtcWork.mCallback = NULL;
            callback(RTC_RESULT_FATAL_ERROR, rtcWork.mCallbackArg);
        }
        return;
    }
    status = data & 0xff;
    pxiCommand = (data & 0x7f00) >> 8;
    if (pxiCommand == 0x30) {
        if (rtcWork.mInterrupt) {
            rtcWork.mInterrupt();
        }
        return;
    }
    if (status == 0) {
        result = RTC_RESULT_SUCCESS;
        switch (rtcWork.mSequence) {
        case 0:
            buffer = rtcWork.mBuffer[0];
            buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mYear);
            buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mMonth);
            buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mDay);
            buffer[3] = RTC_GetDayOfWeek((RTCDate *) buffer);
            break;
        case 1:
            buffer = rtcWork.mBuffer[0];
            buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mHour);
            buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mMinute);
            buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mSecond);
            break;
        case 2:
            buffer = rtcWork.mBuffer[0];
            buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mWords[0] & 0xff);
            buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mMonth);
            buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mDay);
            buffer[3] = RTC_GetDayOfWeek((RTCDate *) buffer);
            buffer = rtcWork.mBuffer[1];
            buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mHour);
            buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mMinute);
            buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mSecond);
            break;
        case 6:
            buffer = rtcWork.mBuffer[0];
            switch (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode) {
                case 4:
                    buffer[0] = 1;
                    break;
                default:
                    buffer[0] = 0;
                    break;
            }
            break;
        case 7:
            buffer = rtcWork.mBuffer[0];
            if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode) {
                buffer[0] = 1;
            } else {
                buffer[0] = 0;
            }
            break;
        case 8:
            buffer = rtcWork.mBuffer[0];
            buffer[0] = SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mWeek;
            buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mHour);
            buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mMinute);
            buffer[3] = 0;
            if (SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mWe) {
                buffer[3] += 1;
            }
            if (SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mHe) {
                buffer[3] += 2;
            }
            if (SYSTEM_WORK_PTR->mRealTimeClock.mAlarm.mValue.mMe) {
                buffer[3] += 4;
            }
            break;
        case 9:
            if (rtcWork.mIndex == 0) {
                buffer = rtcWork.mBuffer[0];
                if (buffer[0] == 1) {
                    if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode != 4) {
                        rtcWork.mIndex++;
                        SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode = 4;
                        if (!RTCi_WriteRawStatus2Async()) {
                            rtcWork.mIndex = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode != 0) {
                    rtcWork.mIndex++;
                    SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode = 0;
                    if (!RTCi_WriteRawStatus2Async()) {
                        rtcWork.mIndex = 0;
                        result = RTC_RESULT_SEND_ERROR;
                    }
                }
            } else {
                rtcWork.mIndex = 0;
            }
            break;
        case 10:
            if (rtcWork.mIndex == 0) {
                buffer = rtcWork.mBuffer[0];
                if (buffer[0] == 1) {
                    if (!SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode) {
                        rtcWork.mIndex++;
                        SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode = 1;
                        if (!RTCi_WriteRawStatus2Async()) {
                            rtcWork.mIndex = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode) {
                    rtcWork.mIndex++;
                    SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode = 0;
                    if (!RTCi_WriteRawStatus2Async()) {
                        rtcWork.mIndex = 0;
                        result = RTC_RESULT_SEND_ERROR;
                    }
                }
            } else {
                rtcWork.mIndex = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            rtcWork.mIndex = 0;
            result = RTC_RESULT_INVALID_COMMAND;
            break;
        }
    } else {
        rtcWork.mIndex = 0;
        switch (status) {
            case 1:
                result = RTC_RESULT_INVALID_COMMAND;
                break;
            case 2:
                result = RTC_RESULT_ILLEGAL_STATUS;
                break;
            case 3:
                result = RTC_RESULT_BUSY;
                break;
            case 0:
            case 4:
            default:
                result = RTC_RESULT_FATAL_ERROR;
                break;
        }
    }
    if (rtcWork.mIndex == 0) {
        if (rtcWork.mLock) {
            rtcWork.mLock = 0;
        }
        if (rtcWork.mCallback) {
            RTCCallback callback = rtcWork.mCallback;
            rtcWork.mCallback = NULL;
            callback(result, rtcWork.mCallbackArg);
        }
    }
}
