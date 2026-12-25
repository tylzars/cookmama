#include "code_0200a600.h"
#include "code_02007f70.h"
#include "code_020091a8.h"

extern TouchPanelState gTouchPanelState;
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);

void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize) {
    OSIntrMode enabled;
    u32 isSent;
    u32 index;

    gTouchPanelState.mAutoSampleBuffer = samplingBufs;
    gTouchPanelState.mAutoSampleIndex = 0;
    gTouchPanelState.mFrequence = frequence;
    gTouchPanelState.mAutoSampleBufferCount = bufSize;
    for (index = 0; index < bufSize; index++) {
        gTouchPanelState.mAutoSampleBuffer[index].mTouch = 0;
    }
    enabled = OS_DisableInterrupts();
    if (PXI_SendWordByFifo(6, (frequence & 0xff) | 0x02000100, 0) < 0) {
        isSent = 0;
    } else {
        if (PXI_SendWordByFifo(6, vcount | 0x01010000, 0) < 0) {
            isSent = 0;
        } else {
            isSent = 1;
        }
    }
    if ((u8) isSent == 0) {
        OS_RestoreInterrupts(enabled);
        gTouchPanelState.mErrorFlags |= 2;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(1, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 2;
        gTouchPanelState.mErrorFlags &= ~2;
        OS_RestoreInterrupts(enabled);
    }
}
