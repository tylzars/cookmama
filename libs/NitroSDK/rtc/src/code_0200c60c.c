#include "code_0200c60c.h"
#include "code_0200c540.h"

BOOL RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
