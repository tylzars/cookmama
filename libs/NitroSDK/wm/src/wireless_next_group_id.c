#include "wireless_next_group_id.h"
#include "wireless_library_init_and_messaging.h"
#include "clock_init_and_status_write.h"

u32 tgid_bak = 0x10000;
s32 RTC_GetTime(void *time);
s32 WmInitCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 size);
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
