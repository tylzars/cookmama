#include "clock_time_request.h"

extern RTCWork rtcWork;
u32 OS_RestoreInterrupts(u32 enabled);
u32 OS_DisableInterrupts(void);
BOOL RTCi_ReadRawTimeAsync(void);

RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg) {
    u32 enabled = OS_DisableInterrupts();

    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = 1;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}
