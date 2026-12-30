#include "card_enable_and_async_wait.h"
#include "thread_scheduler.h"

s32 CARDi_EnableFlag;

void CARD_Enable(s32 enable) {
    CARDi_EnableFlag = enable;
}

s32 CARDi_WaitAsync(void) {
    CardCommonView *common;
    s32 enabled;
    OSThreadQueue *busyQ;

    common = (CardCommonView *) (&gAccessState);
    enabled = OS_DisableInterrupts();
    if ((common->mFlag & ACCESS_FLAG_BUSY) != 0) {
        busyQ = &common->mBusyQ;
        do {
            OS_SleepThread(busyQ);
        } while ((common->mFlag & ACCESS_FLAG_BUSY) != 0);
    }
    OS_RestoreInterrupts(enabled);
    return *common->mCmd == 0;
}
