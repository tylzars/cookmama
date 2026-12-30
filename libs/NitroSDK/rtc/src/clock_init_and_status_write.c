#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "clock_init_and_status_write.h"
#include "clock_time_read_and_reply_handling.h"
#include "reset_owner_info_and_mac_address.h"
#include "clock_bcd_convert_and_result_callback.h"

u16 gRtcInitialized;
RTCWork rtcWork;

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
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
