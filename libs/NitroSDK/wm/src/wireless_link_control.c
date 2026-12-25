#include "wireless_link_control.h"
#include "wireless_library_init_and_messaging.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
WMArm9Buf *WMi_GetSystemWork(void);

s32 WM_GetMPSendBufferSize(void) {
    WMArm9Buf *work;

    work = WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    if (work->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpMaxSendSize, 4);
    return (work->mStatusArea->mMpMaxSendSize + 31) & ~31;
}
