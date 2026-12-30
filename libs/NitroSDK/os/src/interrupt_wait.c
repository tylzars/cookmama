#include "console_type_detection.h"
#include "interrupt_wait.h"
#include "thread_scheduler.h"
#include "interrupt_dispatch_table.h"

void OS_WaitIrq(s32 clear, s32 irqFlags) {
    u32 enabled = OS_DisableInterrupts();
    struct IrqCheckView *dtcm;
    u32 *pendingFlags;

    if (clear != 0) {
        ((struct IrqCheckView *) HW_DTCM)->mCheckFlags &= ~irqFlags;
    }
    OS_RestoreInterrupts(enabled);
    dtcm = (struct IrqCheckView *) HW_DTCM;
    if ((irqFlags & dtcm->mCheckFlags) != 0) {
        return;
    }
    pendingFlags = &dtcm->mCheckFlags;
    do {
        OS_SleepThread(&OSi_IrqThreadQueue);
    } while ((irqFlags & *pendingFlags) == 0);
}
