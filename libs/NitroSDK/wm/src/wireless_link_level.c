#include "wireless_link_level.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "wireless_library_init_and_messaging.h"

s32 WM_GetLinkLevel(void) {
    WMArm9Buf *work;
    WMStatus *status;
    s32 state;

    work = WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(work->mStatusArea, 2);
    status = work->mStatusArea;
    state = status->mState;
    switch (state) {
        case 9:
            DC_InvalidateRange(&status->mConnectedChildren, 2);
            status = work->mStatusArea;
            if (status->mConnectedChildren == 0) {
                return 0;
            }
        case 0xa:
        case 0xb:
            DC_InvalidateRange(&status->mLinkLevel, 2);
            return work->mStatusArea->mLinkLevel;
        default:
            return 0;
    }
}
