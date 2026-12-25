#include "wireless_link_control.h"
#include "code_0200e04c.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
WMArm9Buf *func_0200e16c(void);

s32 WM_GetMPSendBufferSize(void) {
    WMArm9Buf *w;

    w = func_0200e16c();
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
