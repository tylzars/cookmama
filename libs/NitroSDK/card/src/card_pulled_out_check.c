#include "card_pulled_out_check.h"
#include "thread_scheduler.h"
#include "card_pulled_out_callbacks.h"
#include "console_type_detection.h"

void CARDi_CheckPulledOutCore(u32 id) {
    volatile u32 cur;
    u32 savedInterrupts;
    u32 *idPtr;

    if (SYSTEM_WORK_PTR->mDebuggerSwitch == 0) {
        idPtr = (u32 *) 0x027ff800;
    } else {
        idPtr = (u32 *) SYSTEM_WORK_PTR;
    }
    cur = *idPtr;
    if (id == cur) {
        return;
    }
    savedInterrupts = OS_DisableInterrupts();
    CARDi_PulledOutCallback(14, 17, 0);
    OS_RestoreInterrupts(savedInterrupts);
}
