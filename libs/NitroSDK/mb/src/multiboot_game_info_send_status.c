#include "multiboot_game_info_send_status.h"
#include "multiboot_volatile_beacon_send.h"
#include "multiboot_beacon_and_game_info.h"

void MB_InitSendGameInfoStatus(void) {
    mbss.mFirst = NULL;
    mbss.mCurrent = NULL;
    mbss.mState = 1;
    data_020c608c = NULL;
    MBi_ClearSendStatus();
}
