#include "code_0200563c.h"
#include "code_02004850.h"
#include "code_020049cc.h"
#include "code_02004b18.h"
#include "code_02005040.h"
#include "thread_scheduler_2.h"

void OS_InitMutex(OSMutex *mutex) {
    mutex->mQueue.mTail = 0;
    mutex->mQueue.mHead = mutex->mQueue.mTail;
    mutex->mHolder = 0;
    mutex->mLockCount = 0;
}

void OS_LockMutex(OSMutex *mutex) {
    s32 v1;
    OSThread *v2;
    OSThread *v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    while (TRUE) {
        v3 = mutex->mHolder;
        if (!v3) {
            mutex->mHolder = v2;
            mutex->mLockCount = mutex->mLockCount + 1;
            OSi_EnqueueTail(v2, mutex);
            break;
        }
        if (v3 == v2) {
            mutex->mLockCount = mutex->mLockCount + 1;
            break;
        }
        v2->mMutex = mutex;
        OS_SleepThread(&mutex->mQueue);
        v2->mMutex = 0;
    }
    OS_RestoreInterrupts(v1);
}

void OS_UnlockMutex(OSMutex *mutex) {
    s32 v1;
    OSThread *v2;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    if (mutex->mHolder == v2 && (mutex->mLockCount = mutex->mLockCount - 1) == 0) {
        OSi_DequeueItem(v2, mutex);
        mutex->mHolder = 0;
        OS_WakeupThread(&mutex->mQueue);
    }
    OS_RestoreInterrupts(v1);
}

void OSi_UnlockAllMutex(OSThread *thread) {
    OSMutexQueue *v1;
    OSMutex *v2;

    if (!thread->mMutexQueue.mHead) {
        return;
    }
    v1 = &thread->mMutexQueue;
    do {
        v2 = OSi_RemoveMutexLinkFromQueue(v1);
        v2->mLockCount = 0;
        v2->mHolder = 0;
        OS_WakeupThread(&v2->mQueue);
    } while (thread->mMutexQueue.mHead);
}

void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex) {
    OSMutex *v1;

    v1 = thread->mMutexQueue.mTail;
    if (!v1) {
        thread->mMutexQueue.mHead = mutex;
    } else {
        v1->mNext = mutex;
    }
    mutex->mPrev = v1;
    mutex->mNext = 0;
    thread->mMutexQueue.mTail = mutex;
}

void OSi_DequeueItem(OSThread *thread, OSMutex *mutex) {
    OSMutex *v1;
    OSMutex *v2;

    v1 = mutex->mNext;
    v2 = mutex->mPrev;
    if (!v1) {
        thread->mMutexQueue.mTail = v2;
    } else {
        v1->mPrev = v2;
    }
    if (!v2) {
        thread->mMutexQueue.mHead = v1;
    } else {
        v2->mNext = v1;
    }
}
