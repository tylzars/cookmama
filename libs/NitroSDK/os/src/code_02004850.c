#include "code_02004850.h"
#include "code_02003834.h"
#include "code_0200386c.h"
#include "console_type_detection.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "types.h"
#include "code_0200563c.h"
#include "code_02006440.h"

OSThread **data_020c2c0c;
OSThreadInfo OSi_ThreadInfo;
OSThread OSi_IdleThread;
u32 OSi_ThreadIdCount;
OSThread data_020c2ce4;
u32 data_020c2da4[0x32];
s32 data_020c2c10;
u8 *OSi_StackForDestructor;
u32 OSi_RescheduleCount;
s32 (*data_020c2c08)();

// Adds 1 to the thread id counter and returns the new value.
u32 OSi_GetUnusedThreadId(void) {
    OSi_ThreadIdCount = OSi_ThreadIdCount + 1;
    return OSi_ThreadIdCount;
}

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;

    for (v1 = queue->mHead; v1 && v1->mPriority <= thread->mPriority; v1 = v1->mLinkNext) {
        if (v1 == thread) {
            return;
        }
    }
    if (!v1) {
        v2 = queue->mTail;
        if (!v2) {
            queue->mHead = thread;
        } else {
            v2->mLinkNext = thread;
        }
        thread->mLinkPrev = v2;
        thread->mLinkNext = 0;
        queue->mTail = thread;
        return;
    }
    v3 = v1->mLinkPrev;
    if (!v3) {
        queue->mHead = thread;
    } else {
        v3->mLinkNext = thread;
    }
    thread->mLinkPrev = v3;
    thread->mLinkNext = v1;
    v1->mLinkPrev = thread;
}

OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue) {
    OSThread *v1;
    OSThread *v2;

    v1 = queue->mHead;
    if (v1) {
        v2 = v1->mLinkNext;
        queue->mHead = v2;
        if (v2) {
            v2->mLinkPrev = 0;
        } else {
            queue->mTail = 0;
            v1->mQueue = 0;
        }
    }
    return v1;
}

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;
    OSThread *v4;

    v1 = queue->mHead;
    v2 = v1;
    while (v2) {
        v3 = v2->mLinkNext;
        if (v2 == thread) {
            v4 = v2->mLinkPrev;
            if (v1 == v2) {
                queue->mHead = v3;
            } else {
                v4->mLinkNext = v3;
            }
            if (queue->mTail == v2) {
                queue->mTail = v4;
            } else {
                v3->mLinkPrev = v4;
            }
            break;
        }
        v2 = v3;
    }
    return v2;
}

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue) {
    OSMutex *v1;
    OSMutex *v2;

    v1 = queue->mHead;
    if (v1) {
        v2 = v1->mNext;
        queue->mHead = v2;
        if (v2) {
            v2->mPrev = 0;
        } else {
            queue->mTail = 0;
        }
    }
    return v1;
}

void OSi_InsertThreadToList(OSThread *thread) {
    OSThread *b;
    OSThread *c = 0;
    OSThread *d = OSi_ThreadInfo.mUnk_08;
    OSThread *e;
    b = d;
    while (b != 0 && b->mPriority < thread->mPriority) {
        e = b->mNext;
        c = b;
        b = e;
    }

    if (c == 0) {
        thread->mNext = d;
        OSi_ThreadInfo.mUnk_08 = thread;
    } else {
        thread->mNext = c->mNext;
        c->mNext = thread;
    }
}

void OSi_RemoveThreadFromList(OSThread *thread) {
    OSThread *b = 0;
    OSThread *c = OSi_ThreadInfo.mUnk_08;

    while (c != 0 && c != thread) {
        b = c;
        c = c->mNext;
    }
    if (b == 0) {
        OSi_ThreadInfo.mUnk_08 = thread->mNext;
    } else {
        b->mNext = thread->mNext;
    }
}

void OS_InitThread(void) {
    u8 *v1;

    if (data_020c2c10 != 0) {
        return;
    }
    data_020c2c10 = 1;
    data_020c2c0c = &OSi_ThreadInfo.mUnk_04;
    data_020c2ce4.mPriority = 0x10;
    data_020c2ce4.mId = 0;
    data_020c2ce4.mState = 1;
    data_020c2ce4.mNext = 0;
    data_020c2ce4.mProfiler = 0;
    OSi_ThreadInfo.mUnk_08 = &data_020c2ce4;
    OSi_ThreadInfo.mUnk_04 = &data_020c2ce4;
    if ((s32) SDK_SYS_STACKSIZE <= 0) {
        v1 = (u8 *) 0x27e0060 - (s32) SDK_SYS_STACKSIZE;
    } else {
        v1 = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE - (s32) SDK_SYS_STACKSIZE;
    }
    data_020c2ce4.mStackBottom = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE;
    data_020c2ce4.mStackTop = v1;
    data_020c2ce4.mStackWarningOffset = 0;
    *(u32 *) (data_020c2ce4.mStackBottom - 4) = 0xfddb597d;
    *(u32 *) data_020c2ce4.mStackTop = 0x7bf9dd5b;
    data_020c2ce4.mExitQueue.mTail = 0;
    data_020c2ce4.mExitQueue.mHead = 0;
    OSi_ThreadInfo.mUnk_00 = 0;
    OSi_ThreadInfo.mUnk_02 = 0;
    SYSTEM_WORK_PTR->mUnk_3a0 = (struct ThreadSystem *) &OSi_ThreadInfo;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(&OSi_IdleThread, OSi_IdleThreadProc, 0, data_020c2da4 + 0x32, 0xc8, 0x1f);
    OSi_IdleThread.mPriority = 0x20;
    OSi_IdleThread.mState = 1;
}

void OS_CreateThread(OSThread *thread, void (*func)(), void *arg, void *stack, u32 stackSize, u32 prio) {
    s32 v1;
    s32 v2;
    u8 *v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_GetUnusedThreadId();
    thread->mPriority = prio;
    thread->mId = v2;
    thread->mState = 0;
    thread->mProfiler = 0;
    OSi_InsertThreadToList(thread);
    thread->mStackBottom = stack;
    v3 = (u8 *) stack - stackSize;
    thread->mStackTop = v3;
    thread->mStackWarningOffset = 0;
    *(u32 *) (thread->mStackBottom - 4) = 0xfddb597d;
    *(u32 *) thread->mStackTop = 0x7bf9dd5b;
    thread->mExitQueue.mTail = 0;
    thread->mExitQueue.mHead = thread->mExitQueue.mTail;
    ThreadInitContext(thread, func, (u8 *) stack - 4);
    thread->mR0 = (u32) arg;
    thread->mLr = OS_ExitThread;
    MIi_CpuClear32(0, v3 + 4, stackSize - 8);
    thread->mMutex = 0;
    thread->mMutexQueue.mHead = 0;
    thread->mMutexQueue.mTail = 0;
    OS_SetThreadDestructor(thread, 0);
    thread->mQueue = 0;
    thread->mLinkNext = 0;
    thread->mLinkPrev = thread->mLinkNext;
    MIi_CpuClear32(0, thread->mSpecific, sizeof(thread->mSpecific));
    thread->mAlarmForSleep = 0;
    OS_RestoreInterrupts(v1);
}

void OS_ExitThread(void) {
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(OSi_ThreadInfo.mUnk_04, 0);
}

void OSi_ExitThread_ArgSpecified(OSThread *thread, u32 arg) {
    if (OSi_StackForDestructor != 0) {
        ThreadInitContext(thread, OSi_ExitThread, OSi_StackForDestructor);
        thread->mR0 = arg;
        thread->mCpsr |= 0x80;
        thread->mState = 1;
        OS_LoadContext((u8 *) thread);
    } else {
        OSi_ExitThread(arg);
    }
}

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

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 enabled = OS_DisableInterrupts();

    thread->mState = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

OSThread *OS_SelectThread(void) {
    OSThread *a;

    a = OSi_ThreadInfo.mUnk_08;
    while (a != 0 && a->mState != 1) {
        a = a->mNext;
    }
    return a;
}

void OSi_RescheduleThread(void) {
    OSThreadInfo *v1;
    OSThread *v2;
    OSThread *v3;
    s32 (*v4)();
    void (*v5)();

    v1 = &OSi_ThreadInfo;
    if (OSi_RescheduleCount) {
        return;
    }
    if (v1->mUnk_02 != 0 || OS_GetProcMode() == 0x12) {
        v1->mUnk_00 = 1;
        return;
    }
    v2 = *data_020c2c0c;
    v3 = OS_SelectThread();
    if (v2 == v3) {
        return;
    }
    if (!v3) {
        return;
    }
    if (v2->mState != 2 && OS_SaveContext(v2)) {
        return;
    }
    v4 = data_020c2c08;
    if (v4 != 0) {
        v4(v2, v3);
    }
    v5 = v1->mUnk_0c;
    if (v5 != 0) {
        v5(v2, v3);
    }
    OSi_ThreadInfo.mUnk_04 = v3;
    OS_LoadContext((u8 *) v3);
}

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

u32 OS_GetThreadPriority(OSThread *thread) {
    return thread->mPriority;
}

void *OS_SetSwitchThreadCallback(void *callback) {
    u32 b = OS_DisableInterrupts();
    void *c = OSi_ThreadInfo.mUnk_0c;

    OSi_ThreadInfo.mUnk_0c = (void (*)(OSThread *, OSThread *)) callback;
    OS_RestoreInterrupts(b);
    return c;
}

void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    while (TRUE) {
        OS_Halt();
    }
}

u32 OS_DisableScheduler(void) {
    u32 a;
    u32 b;
    u32 c = OS_DisableInterrupts();

    a = OSi_RescheduleCount;
    if (a < 0xffffffff) {
        b = a;
        OSi_RescheduleCount = a + 1;
    }
    OS_RestoreInterrupts(c);
    return b;
}

u32 OS_EnableScheduler(void) {
    u32 a;
    u32 b;
    u32 c = OS_DisableInterrupts();

    b = 0;
    a = OSi_RescheduleCount;
    if (a != 0) {
        b = a;
        OSi_RescheduleCount = a - 1;
    }
    OS_RestoreInterrupts(c);
    return b;
}

void OS_SetThreadDestructor(OSThread *thread, void (*dtor)(void *)) {
    thread->mDestructor = dtor;
}
