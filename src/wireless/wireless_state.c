#include "wireless/wireless_state.h"
#include "wireless/wireless_link_level_and_static_init.h"

s32 GetWirelessState(void) {
    if (gWireless == NULL) {
        return 0;
    }
    return gWireless->mState;
}
