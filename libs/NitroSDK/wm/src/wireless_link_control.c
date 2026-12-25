#include "wireless_link_control.h"
#include "wireless_library_init_and_messaging.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
WMArm9Buf *WMi_GetSystemWork(void);

s32 WM_GetMPSendBufferSize(void) {
    WMArm9Buf *w;

    w = WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&w->mStatusArea->mMpFlag, 4);
    if (w->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&w->mStatusArea->mUnk_3c, 4);
    return (w->mStatusArea->mUnk_3c + 31) & ~31;
}
