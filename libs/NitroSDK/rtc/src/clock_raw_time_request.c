#include "clock_raw_time_request.h"
#include "clock_init_and_status_write.h"

BOOL RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
