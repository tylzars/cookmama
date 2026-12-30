#include "wireless_link_level.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_scan_end.h"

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
        case WIRELESS_UNIT_PHASE_PARENT_WITH_MP:
            DC_InvalidateRange(&status->mConnectedChildren, 2);
            status = work->mStatusArea;
            if (status->mConnectedChildren == 0) {
                return 0;
            }
        case WIRELESS_UNIT_PHASE_CHILD_WITH_MP:
        case WIRELESS_UNIT_PHASE_CHILD_WITH_DCF:
            DC_InvalidateRange(&status->mLinkLevel, 2);
            return work->mStatusArea->mLinkLevel;
        default:
            return 0;
    }
}
