#include "wireless_link_level_and_channels.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

s32 WMi_CheckInitialized(void);

u16 WM_GetAllowedChannel(void) {
    if (WMi_CheckInitialized() != 0) {
        return 0x8000;
    }
    return SYSTEM_WORK_PTR->mNvramUserInfo.mAllowedChannel;
}
