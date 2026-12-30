#include "wireless/wireless_link_level_and_static_init.h"
#include "wireless_link_level.h"
#include "wireless/wireless_session.h"
#include "wireless/multiboot.h"

s32 GetWirelessLinkLevel(void) {
    if (!gWireless) {
        return 0;
    }
    return (u16) WM_GetLinkLevel();
}

void ClearAidDataSize(s32 aid) {
    SaveAndDisableInterrupts();
    gAidDataSizes[aid] = 0;
    RestoreSavedInterrupts();
}

void __call_static_initializers(void) {
    void (**entry)(void);

    for (entry = __sinit__; entry != NULL && *entry != NULL; entry++) {
        (*entry)();
    }
}
