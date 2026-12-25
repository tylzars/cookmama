#include "code_0200e5a0.h"
#include "code_0200c540.h"
#include "code_0200e04c.h"

extern u32 tgid_bak;
s32 RTC_GetTime(void *time);
s32 func_0200e3ac(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 size);
extern WMArm9Buf *wm9buf;

u16 WM_GetNextTgid(void) {
    u32 time[3];
    u32 tgid;

    if (tgid_bak == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(time) == 0) {
            tgid_bak = (u16) (time[2] + (time[1] << 8));
        }
    }
    tgid = (u16) (tgid_bak + 1);
    tgid_bak = tgid;
    return tgid;
}

// Sets up the system buffer for the DMA channel dmaNo and clears WMArm9Buf.mScanOnlyFlag.
s32 WM_Init(void *wmSysBuf, u16 dmaNo) {
    s32 result;

    result = func_0200e3ac(wmSysBuf, dmaNo, 0xf00);
    if (result == 0) {
        wm9buf->mScanOnlyFlag = 0;
    }
    return result;
}
