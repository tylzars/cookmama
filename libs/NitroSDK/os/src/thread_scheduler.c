#include "thread_scheduler.h"
#include "interrupt_stack_checker_setup.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "console_type_detection.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "types.h"
#include "thread_mutex.h"
#include "terminate_by_endless_halt.h"

OSThread **OSi_CurrentThreadPtr;
OSThreadInfo OSi_ThreadInfo;
OSThread OSi_IdleThread;
u32 OSi_ThreadIdCount;
OSThread OSi_LauncherThread;
u32 OSi_IdleThreadStack[0x32];
s32 OSi_IsThreadInitialized;
u8 *OSi_StackForDestructor;
u32 OSi_RescheduleCount;
s32 (*OSi_SystemCallbackInSwitchThread)();

// Adds 1 to the thread id counter and returns the new value.
u32 OSi_GetUnusedThreadId(void) {
    OSi_ThreadIdCount = OSi_ThreadIdCount + 1;
    return OSi_ThreadIdCount;
}

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *next;
    OSThread *tail;
    OSThread *prev;

    for (next = queue->mHead; next && next->mPriority <= thread->mPriority; next = next->mLinkNext) {
        if (next == thread) {
            return;
        }
    }
    if (!next) {
        tail = queue->mTail;
        if (!tail) {
            queue->mHead = thread;
        } else {
            tail->mLinkNext = thread;
        }
        thread->mLinkPrev = tail;
        thread->mLinkNext = NULL;
        queue->mTail = thread;
        return;
    }
    prev = next->mLinkPrev;
    if (!prev) {
        queue->mHead = thread;
    } else {
        prev->mLinkNext = thread;
    }
    thread->mLinkPrev = prev;
    thread->mLinkNext = next;
    next->mLinkPrev = thread;
}

OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue) {
    OSThread *thread;
    OSThread *next;

    thread = queue->mHead;
    if (thread) {
        next = thread->mLinkNext;
        queue->mHead = next;
        if (next) {
            next->mLinkPrev = NULL;
        } else {
            queue->mTail = NULL;
            thread->mQueue = NULL;
        }
    }
    return thread;
}

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *head;
    OSThread *current;
    OSThread *next;
    OSThread *prev;

    head = queue->mHead;
    current = head;
    while (current) {
        next = current->mLinkNext;
        if (current == thread) {
            prev = current->mLinkPrev;
            if (head == current) {
                queue->mHead = next;
            } else {
                prev->mLinkNext = next;
            }
            if (queue->mTail == current) {
                queue->mTail = prev;
            } else {
                next->mLinkPrev = prev;
            }
            break;
        }
        current = next;
    }
    return current;
}

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue) {
    OSMutex *mutex;
    OSMutex *next;

    mutex = queue->mHead;
    if (mutex) {
        next = mutex->mNext;
        queue->mHead = next;
        if (next) {
            next->mPrev = NULL;
        } else {
            queue->mTail = NULL;
        }
    }
    return mutex;
}

void OSi_InsertThreadToList(OSThread *thread) {
    OSThread *current;
    OSThread *prev = NULL;
    OSThread *head = OSi_ThreadInfo.mList;
    OSThread *nextThread;
    current = head;
    while (current != NULL && current->mPriority < thread->mPriority) {
        nextThread = current->mNext;
        prev = current;
        current = nextThread;
    }

    if (prev == NULL) {
        thread->mNext = head;
        OSi_ThreadInfo.mList = thread;
    } else {
        thread->mNext = prev->mNext;
        prev->mNext = thread;
    }
}

void OSi_RemoveThreadFromList(OSThread *thread) {
    OSThread *prev = NULL;
    OSThread *current = OSi_ThreadInfo.mList;

    while (current != NULL && current != thread) {
        prev = current;
        current = current->mNext;
    }
    if (prev == NULL) {
        OSi_ThreadInfo.mList = thread->mNext;
    } else {
        prev->mNext = thread->mNext;
    }
}

void OS_InitThread(void) {
    u8 *stackTop;

    if (OSi_IsThreadInitialized != 0) {
        return;
    }
    OSi_IsThreadInitialized = 1;
    OSi_CurrentThreadPtr = &OSi_ThreadInfo.mCurrent;
    OSi_LauncherThread.mPriority = THREAD_PRIORITY_LAUNCHER;
    OSi_LauncherThread.mId = 0;
    OSi_LauncherThread.mState = 1;
    OSi_LauncherThread.mNext = NULL;
    OSi_LauncherThread.mProfiler = 0;
    OSi_ThreadInfo.mList = &OSi_LauncherThread;
    OSi_ThreadInfo.mCurrent = &OSi_LauncherThread;
    if ((s32) SDK_SYS_STACKSIZE <= 0) {
        stackTop = (u8 *) 0x27e0060 - (s32) SDK_SYS_STACKSIZE;
    } else {
        stackTop = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE - (s32) SDK_SYS_STACKSIZE;
    }
    OSi_LauncherThread.mStackBottom = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE;
    OSi_LauncherThread.mStackTop = stackTop;
    OSi_LauncherThread.mStackWarningOffset = 0;
    *(u32 *) (OSi_LauncherThread.mStackBottom - 4) = STACK_CHECK_BOTTOM;
    *(u32 *) OSi_LauncherThread.mStackTop = STACK_CHECK_TOP;
    OSi_LauncherThread.mExitQueue.mTail = NULL;
    OSi_LauncherThread.mExitQueue.mHead = NULL;
    OSi_ThreadInfo.mIsNeedRescheduling = 0;
    OSi_ThreadInfo.mIrqDepth = 0;
    SYSTEM_WORK_PTR->mThreadSystem = (struct ThreadSystem *) &OSi_ThreadInfo;
    OS_SetSwitchThreadCallback(NULL);
    OS_CreateThread(&OSi_IdleThread, OSi_IdleThreadProc, NULL, OSi_IdleThreadStack + 0x32, 0xc8, 0x1f);
    OSi_IdleThread.mPriority = THREAD_PRIORITY_IDLE;
    OSi_IdleThread.mState = 1;
}

void OS_CreateThread(OSThread *thread, void (*func)(), void *arg, void *stack, u32 stackSize, u32 prio) {
    s32 enabled;
    s32 threadId;
    u8 *stackTop;

    enabled = OS_DisableInterrupts();
    threadId = OSi_GetUnusedThreadId();
    thread->mPriority = prio;
    thread->mId = threadId;
    thread->mState = 0;
    thread->mProfiler = 0;
    OSi_InsertThreadToList(thread);
    thread->mStackBottom = stack;
    stackTop = (u8 *) stack - stackSize;
    thread->mStackTop = stackTop;
    thread->mStackWarningOffset = 0;
    *(u32 *) (thread->mStackBottom - 4) = STACK_CHECK_BOTTOM;
    *(u32 *) thread->mStackTop = STACK_CHECK_TOP;
    thread->mExitQueue.mTail = NULL;
    thread->mExitQueue.mHead = thread->mExitQueue.mTail;
    ThreadInitContext(thread, func, (u8 *) stack - 4);
    thread->mR0 = (u32) arg;
    thread->mLr = OS_ExitThread;
    MIi_CpuClear32(0, stackTop + 4, stackSize - 8);
    thread->mMutex = NULL;
    thread->mMutexQueue.mHead = NULL;
    thread->mMutexQueue.mTail = NULL;
    OS_SetThreadDestructor(thread, NULL);
    thread->mQueue = NULL;
    thread->mLinkNext = NULL;
    thread->mLinkPrev = thread->mLinkNext;
    MIi_CpuClear32(0, thread->mSpecific, sizeof(thread->mSpecific));
    thread->mAlarmForSleep = NULL;
    OS_RestoreInterrupts(enabled);
}

void OS_ExitThread(void) {
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(OSi_ThreadInfo.mCurrent, 0);
}

void OSi_ExitThread_ArgSpecified(OSThread *thread, u32 arg) {
    if (OSi_StackForDestructor != NULL) {
        ThreadInitContext(thread, OSi_ExitThread, OSi_StackForDestructor);
        thread->mR0 = arg;
        thread->mCpsr |= THREAD_CPSR_IRQ_DISABLE;
        thread->mState = 1;
        OS_LoadContext((u8 *) thread);
    } else {
        OSi_ExitThread(arg);
    }
}

void OSi_ExitThread(u32 arg) {
    OSThread *current;
    void (*destructor)();

    current = *OSi_CurrentThreadPtr;
    destructor = current->mDestructor;
    if (destructor != NULL) {
        current->mDestructor = NULL;
        destructor(arg, 0);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

void OSi_ExitThread_Destroy(void) {
    OSThread *current;
    OSThreadQueue *queue;

    current = *OSi_CurrentThreadPtr;
    OS_DisableScheduler();
    OSi_UnlockAllMutex(current);
    queue = current->mQueue;
    if (queue != NULL) {
        OSi_RemoveSpecifiedLinkFromQueue(queue, current);
    }
    OSi_RemoveThreadFromList(current);
    current->mState = THREAD_STATE_FINISHED;
    OS_WakeupThread(&current->mExitQueue);
    OS_EnableScheduler();
    OSi_RescheduleThread();
    OS_Terminate();
}

void OS_SleepThread(OSThreadQueue *queue) {
    s32 enabled;
    OSThread *current;

    enabled = OS_DisableInterrupts();
    current = *OSi_CurrentThreadPtr;
    if (queue != NULL) {
        current->mQueue = queue;
        OSi_InsertLinkToQueue(queue, current);
    }
    current->mState = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

void OS_WakeupThread(OSThreadQueue *queue) {
    s32 enabled;
    OSThread *wokenThread;

    enabled = OS_DisableInterrupts();
    if (queue->mHead != NULL) {
        while (queue->mHead != NULL) {
            wokenThread = OSi_RemoveLinkFromQueue(queue);
            wokenThread->mState = 1;
            wokenThread->mQueue = NULL;
            wokenThread->mLinkPrev = wokenThread->mLinkNext = NULL;
        }
        queue->mTail = NULL;
        queue->mHead = queue->mTail;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
}

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 enabled = OS_DisableInterrupts();

    thread->mState = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

OSThread *OS_SelectThread(void) {
    OSThread *thread;

    thread = OSi_ThreadInfo.mList;
    while (thread != NULL && thread->mState != 1) {
        thread = thread->mNext;
    }
    return thread;
}

void OSi_RescheduleThread(void) {
    OSThreadInfo *system;
    OSThread *current;
    OSThread *next;
    s32 (*systemCallback)();
    void (*switchCallback)();

    system = &OSi_ThreadInfo;
    if (OSi_RescheduleCount) {
        return;
    }
    if (system->mIrqDepth != 0 || OS_GetProcMode() == 0x12) {
        system->mIsNeedRescheduling = 1;
        return;
    }
    current = *OSi_CurrentThreadPtr;
    next = OS_SelectThread();
    if (current == next) {
        return;
    }
    if (!next) {
        return;
    }
    if (current->mState != THREAD_STATE_FINISHED && OS_SaveContext(current)) {
        return;
    }
    systemCallback = OSi_SystemCallbackInSwitchThread;
    if (systemCallback != NULL) {
        systemCallback(current, next);
    }
    switchCallback = system->mSwitchCallback;
    if (switchCallback != NULL) {
        switchCallback(current, next);
    }
    OSi_ThreadInfo.mCurrent = next;
    OS_LoadContext((u8 *) next);
}

BOOL OS_SetThreadPriority(OSThread *thread, u32 prio) {
    OSThread *current = OSi_ThreadInfo.mList;
    OSThread *prev = NULL;
    u32 enabled = OS_DisableInterrupts();

    while (current != NULL && current != thread) {
        prev = current;
        current = current->mNext;
    }
    if (current == NULL || current == &OSi_IdleThread) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    if (current->mPriority != prio) {
        if (prev == NULL) {
            OSi_ThreadInfo.mList = thread->mNext;
        } else {
            prev->mNext = thread->mNext;
        }
        thread->mPriority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

u32 OS_GetThreadPriority(OSThread *thread) {
    return thread->mPriority;
}

void *OS_SetSwitchThreadCallback(void *callback) {
    u32 enabled = OS_DisableInterrupts();
    void *previous = OSi_ThreadInfo.mSwitchCallback;

    OSi_ThreadInfo.mSwitchCallback = (void (*)(OSThread *, OSThread *)) callback;
    OS_RestoreInterrupts(enabled);
    return previous;
}

void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    while (TRUE) {
        OS_Halt();
    }
}

u32 OS_DisableScheduler(void) {
    u32 current;
    u32 count;
    u32 enabled = OS_DisableInterrupts();

    current = OSi_RescheduleCount;
    if (current < 0xffffffff) {
        count = current;
        OSi_RescheduleCount = current + 1;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}

u32 OS_EnableScheduler(void) {
    u32 current;
    u32 count;
    u32 enabled = OS_DisableInterrupts();

    count = 0;
    current = OSi_RescheduleCount;
    if (current != 0) {
        count = current;
        OSi_RescheduleCount = current - 1;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}

void OS_SetThreadDestructor(OSThread *thread, void (*dtor)(void *)) {
    thread->mDestructor = dtor;
}
