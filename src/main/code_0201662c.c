#include "main/code_0201662c.h"
#include "code_0200e794.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"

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
