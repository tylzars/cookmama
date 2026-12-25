#include "code_0200c540.h"
#include "clock_chip_access_2.h"
#include "code_0200622c.h"
#include "real_time_clock_requests.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
void func_02007f64(void);
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
BOOL PXI_IsCallbackReady(s32 fifotag, s32 proc);
extern u16 gRtcInitialized;
extern RTCWork rtcWork;

// Sends the command that writes status register 2.
BOOL RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}

// Sends command number command on tag 5; TRUE when the FIFO took the word.
BOOL RtcSendPxiCommand(u32 command) {
    return PXI_SendWordByFifo(5, (command << 8) & 0x7f00, 0) >= 0;
}

void RTC_Init(void) {
    if (gRtcInitialized != 0) {
        return;
    }
    gRtcInitialized = 1;
    rtcWork.mLock = 0;
    rtcWork.mCallback = 0;
    rtcWork.mInterrupt = 0;
    rtcWork.mBuffer[0] = 0;
    rtcWork.mBuffer[1] = 0;
    func_02007f64();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
