#include "wireless/wireless_state.h"

extern s32 *gWireless;

s32 GetWirelessState(void) {
    if (gWireless == NULL) {
        return 0;
    }
    return *gWireless;
}
