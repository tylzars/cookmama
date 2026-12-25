#include "code_02004918.h"

u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
void OSi_InsertThreadToList(OSThread *thread);
void OSi_RescheduleThread(void);
extern OSThreadInfo OSi_ThreadInfo;
extern OSThread OSi_IdleThread;

s32 OS_SetThreadPriority(OSThread *thread, u32 prio) {
    OSThread *c = OSi_ThreadInfo.mUnk_08;
    OSThread *d = 0;
    u32 e = OS_DisableInterrupts();

    while (c != 0 && c != thread) {
        d = c;
        c = c->mNext;
    }
    if (c == 0 || c == &OSi_IdleThread) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    if (c->mPriority != prio) {
        if (d == 0) {
            OSi_ThreadInfo.mUnk_08 = thread->mNext;
        } else {
            d->mNext = thread->mNext;
        }
        thread->mPriority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(e);
    return 1;
}
