#include "clock_init_and_status_write.h"
#include "clock_bcd_convert_and_result_callback.h"

u32 RtcBCD2HEX(u32 bcd) {
    u32 hex;
    u32 scale;
    s32 digitIndex;

    hex = 0;
    for (digitIndex = 0; digitIndex < 8; digitIndex++) {
        if (((bcd >> (digitIndex * 4)) & 0xf) >= 10) {
            return 0;
        }
    }
    scale = 1;
    for (digitIndex = 0; digitIndex < 8; digitIndex++) {
        hex += scale * ((bcd >> (digitIndex * 4)) & 0xf);
        scale *= 10;
    }
    return hex;
}

void RtcGetResultCallback(RTCResult result, void *arg) {
    rtcWork.mCommonResult = result;
}
