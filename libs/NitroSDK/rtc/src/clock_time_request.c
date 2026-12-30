#include "thread_scheduler.h"
#include "clock_time_request.h"
#include "clock_init_and_status_write.h"
#include "clock_raw_time_request.h"

RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg) {
    u32 enabled = OS_DisableInterrupts();

    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = CLOCK_REQUEST_READ_TIME;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}
