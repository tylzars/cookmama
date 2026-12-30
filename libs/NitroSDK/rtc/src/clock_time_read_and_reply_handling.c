#include "clock_day_of_week.h"
#include "clock_time_read_and_reply_handling.h"
#include "clock_bcd_convert_and_result_callback.h"
#include "clock_time_request.h"
#include "clock_init_and_status_write.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"

s32 RTC_GetTime(void *time) {
    s32 result = RTC_GetTimeAsync(time, RtcGetResultCallback, (void *) 0);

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
    if (status == CLOCK_REPLY_STATUS_SUCCESS) {
        result = RTC_RESULT_SUCCESS;
        switch (rtcWork.mSequence) {
            case CLOCK_REQUEST_READ_DATE:
                buffer = rtcWork.mBuffer[0];
                buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mYear);
                buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mMonth);
                buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mDate.mDay);
                buffer[3] = RTC_GetDayOfWeek((RTCDate *) buffer);
                break;
            case CLOCK_REQUEST_READ_TIME:
                buffer = rtcWork.mBuffer[0];
                buffer[0] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mHour);
                buffer[1] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mMinute);
                buffer[2] = RtcBCD2HEX(SYSTEM_WORK_PTR->mRealTimeClock.mTime.mValue.mSecond);
                break;
            case CLOCK_REQUEST_READ_DATE_TIME:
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
            case CLOCK_REQUEST_READ_ALARM1_STATUS:
                buffer = rtcWork.mBuffer[0];
                switch (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode) {
                    case CLOCK_ALARM_INTR_MODE_ALARM1:
                        buffer[0] = 1;
                        break;
                    default:
                        buffer[0] = 0;
                        break;
                }
                break;
            case CLOCK_REQUEST_READ_ALARM2_STATUS:
                buffer = rtcWork.mBuffer[0];
                if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntr2Mode) {
                    buffer[0] = 1;
                } else {
                    buffer[0] = 0;
                }
                break;
            case CLOCK_REQUEST_READ_ALARM_PARAM:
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
            case CLOCK_REQUEST_WRITE_ALARM1_STATUS:
                if (rtcWork.mIndex == 0) {
                    buffer = rtcWork.mBuffer[0];
                    if (buffer[0] == 1) {
                        if (SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode != CLOCK_ALARM_INTR_MODE_ALARM1) {
                            rtcWork.mIndex++;
                            SYSTEM_WORK_PTR->mRealTimeClock.mStatus2.mValue.mIntrMode = CLOCK_ALARM_INTR_MODE_ALARM1;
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
            case CLOCK_REQUEST_WRITE_ALARM2_STATUS:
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
            case CLOCK_REQUEST_WRITE_DATE:
            case CLOCK_REQUEST_WRITE_TIME:
            case CLOCK_REQUEST_WRITE_DATE_TIME:
            case CLOCK_REQUEST_WRITE_ALARM1_PARAM:
            case CLOCK_REQUEST_WRITE_ALARM2_PARAM:
            case CLOCK_REQUEST_WRITE_HOUR_FORMAT:
            case CLOCK_REQUEST_WRITE_STATUS2:
            case CLOCK_REQUEST_WRITE_ADJUST:
                break;
            default:
                rtcWork.mIndex = 0;
                result = RTC_RESULT_INVALID_COMMAND;
                break;
        }
    } else {
        rtcWork.mIndex = 0;
        switch (status) {
            case CLOCK_REPLY_STATUS_INVALID_COMMAND:
                result = RTC_RESULT_INVALID_COMMAND;
                break;
            case CLOCK_REPLY_STATUS_ILLEGAL_STATUS:
                result = RTC_RESULT_ILLEGAL_STATUS;
                break;
            case CLOCK_REPLY_STATUS_BUSY:
                result = RTC_RESULT_BUSY;
                break;
            case CLOCK_REPLY_STATUS_SUCCESS:
            case CLOCK_REPLY_STATUS_FATAL_ERROR:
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
