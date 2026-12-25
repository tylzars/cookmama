#include "code_02012298.h"
#include "code_02011c88.h"
#include "multiboot_beacon_and_game_info.h"

void MB_InitSendGameInfoStatus(void) {
    mbss.mFirst = NULL;
    mbss.mCurrent = NULL;
    mbss.mState = 1;
    data_020c608c = NULL;
    MBi_ClearSendStatus();
}
