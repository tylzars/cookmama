#include "code_02012298.h"
#include "code_02011c88.h"
#include "multiboot_beacon_and_game_info.h"

void MB_InitSendGameInfoStatus(void) {
    mbss.mUnk_00 = 0;
    mbss.mUnk_04 = 0;
    mbss.mUnk_0c = 1;
    data_020c608c = 0;
    MBi_ClearSendStatus();
}
