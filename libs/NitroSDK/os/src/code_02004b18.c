#include "code_02004b18.h"
#include "code_02004850.h"
#include "code_02004858.h"
#include "code_020049cc.h"
#include "code_02004f90.h"
#include "code_02005040.h"
#include "code_020050f8.h"
#include "code_0200563c.h"
#include "code_02006440.h"
#include "thread_scheduler_2.h"

void OSi_ExitThread(u32 a0) {
    OSThread *v1;
    void (*v2)();

    v1 = *data_020c2c0c;
    v2 = v1->mDestructor;
    if (v2 != 0) {
        v1->mDestructor = 0;
        v2(a0, 0);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

void OSi_ExitThread_Destroy(void) {
    OSThread *v1;
    OSThreadQueue *v2;

    v1 = *data_020c2c0c;
    OS_DisableScheduler();
    OSi_UnlockAllMutex(v1);
    v2 = v1->mQueue;
    if (v2 != 0) {
        OSi_RemoveSpecifiedLinkFromQueue(v2, v1);
    }
    OSi_RemoveThreadFromList(v1);
    v1->mState = 2;
    OS_WakeupThread(&v1->mExitQueue);
    OS_EnableScheduler();
    OSi_RescheduleThread();
    OS_Terminate();
}

void OS_SleepThread(OSThreadQueue *a0) {
    s32 v1;
    OSThread *v2;

    v1 = OS_DisableInterrupts();
    v2 = *data_020c2c0c;
    if (a0 != 0) {
        v2->mQueue = a0;
        OSi_InsertLinkToQueue(a0, v2);
    }
    v2->mState = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(v1);
}

void OS_WakeupThread(OSThreadQueue *a0) {
    s32 v1;
    OSThread *v2;

    v1 = OS_DisableInterrupts();
    if (a0->mHead != 0) {
        while (a0->mHead != 0) {
            v2 = OSi_RemoveLinkFromQueue(a0);
            v2->mState = 1;
            v2->mQueue = 0;
            v2->mLinkPrev = v2->mLinkNext = 0;
        }
        a0->mTail = 0;
        a0->mHead = a0->mTail;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(v1);
}
