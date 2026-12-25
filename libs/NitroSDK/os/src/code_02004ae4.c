#include "code_02004ae4.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void OSi_RescheduleThread(void);

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 enabled = OS_DisableInterrupts();

    thread->mState = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}
