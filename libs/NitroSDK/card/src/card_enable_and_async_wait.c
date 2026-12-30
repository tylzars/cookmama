#include "card_enable_and_async_wait.h"
#include "thread_scheduler.h"

s32 data_020c4c9c;

void CARD_Enable(s32 enable) {
    data_020c4c9c = enable;
}

s32 CARDi_WaitAsync(void) {
    struct Unk0200c768Y *common;
    s32 enabled;
    struct Unk0200c768Z *busyQ;

    common = (struct Unk0200c768Y *) (&gAccessState);
    enabled = OS_DisableInterrupts();
    if ((common->mFlag & 4) != 0) {
        busyQ = &common->mBusyQ;
        do {
            OS_SleepThread((OSThreadQueue *) busyQ);
        } while ((common->mFlag & 4) != 0);
    }
    OS_RestoreInterrupts(enabled);
    return *common->mCmd == 0;
}
