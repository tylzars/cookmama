#include "code_0200e320.h"
#include "code_0200622c.h"

extern u16 wmInitialized;
void WmClearFifoRecvFlag(void);
s32 WMi_CheckInitialized(void);
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
extern WMArm9Buf *wm9buf;
s32 WMi_CheckStateEx(s32 paramNum, ...);

s32 WM_Finish(void) {
    s32 result;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    result = WMi_CheckStateEx(1, 0);
    if (result != 0) {
        return result;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(10, NULL);
    wm9buf = NULL;
    wmInitialized = 0;
    return 0;
}

void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback) {
    wm9buf->mCommandCallbacks[id] = callback;
}
