#include "microphone_pxi_sampling_commands.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
extern MICWork micWork;

BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags) {
    if (PXI_SendWordByFifo(9, flags | 0x2004100, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(9, ((u32) buf >> 16) | 0x10000, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(9, ((u32) buf & 0xffff) | 0x20000, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(9, (size >> 16) | 0x30000, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(9, (size & 0xffff) | 0x40000, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(9, (span >> 16) | 0x50000, 0) < 0) {
        return FALSE;
    }
    return PXI_SendWordByFifo(9, (span & 0xffff) | 0x1060000, 0) >= 0;
}

// Sends the stop command word.
BOOL MicStopAutoSampling(void) {
    return PXI_SendWordByFifo(9, 0x3004200, 0) >= 0;
}

void MicGetResultCallback(u32 result, u32 arg) {
    micWork.mCommonResult = result;
}
