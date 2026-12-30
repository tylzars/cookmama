#include "thread_mutex.h"
#include "thread_scheduler.h"

void OS_InitMutex(OSMutex *mutex) {
    mutex->mQueue.mTail = NULL;
    mutex->mQueue.mHead = mutex->mQueue.mTail;
    mutex->mHolder = NULL;
    mutex->mLockCount = 0;
}

void OS_LockMutex(OSMutex *mutex) {
    s32 enabled;
    OSThread *current;
    OSThread *holder;

    enabled = OS_DisableInterrupts();
    current = OSi_ThreadInfo.mCurrent;
    while (TRUE) {
        holder = mutex->mHolder;
        if (!holder) {
            mutex->mHolder = current;
            mutex->mLockCount = mutex->mLockCount + 1;
            OSi_EnqueueTail(current, mutex);
            break;
        }
        if (holder == current) {
            mutex->mLockCount = mutex->mLockCount + 1;
            break;
        }
        current->mMutex = mutex;
        OS_SleepThread(&mutex->mQueue);
        current->mMutex = NULL;
    }
    OS_RestoreInterrupts(enabled);
}

void OS_UnlockMutex(OSMutex *mutex) {
    s32 enabled;
    OSThread *current;

    enabled = OS_DisableInterrupts();
    current = OSi_ThreadInfo.mCurrent;
    if (mutex->mHolder == current && (mutex->mLockCount = mutex->mLockCount - 1) == 0) {
        OSi_DequeueItem(current, mutex);
        mutex->mHolder = NULL;
        OS_WakeupThread(&mutex->mQueue);
    }
    OS_RestoreInterrupts(enabled);
}

void OSi_UnlockAllMutex(OSThread *thread) {
    OSMutexQueue *mutexQueue;
    OSMutex *heldMutex;

    if (!thread->mMutexQueue.mHead) {
        return;
    }
    mutexQueue = &thread->mMutexQueue;
    do {
        heldMutex = OSi_RemoveMutexLinkFromQueue(mutexQueue);
        heldMutex->mLockCount = 0;
        heldMutex->mHolder = NULL;
        OS_WakeupThread(&heldMutex->mQueue);
    } while (thread->mMutexQueue.mHead);
}

void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex) {
    OSMutex *tail;

    tail = thread->mMutexQueue.mTail;
    if (!tail) {
        thread->mMutexQueue.mHead = mutex;
    } else {
        tail->mNext = mutex;
    }
    mutex->mPrev = tail;
    mutex->mNext = NULL;
    thread->mMutexQueue.mTail = mutex;
}

void OSi_DequeueItem(OSThread *thread, OSMutex *mutex) {
    OSMutex *next;
    OSMutex *prev;

    next = mutex->mNext;
    prev = mutex->mPrev;
    if (!next) {
        thread->mMutexQueue.mTail = prev;
    } else {
        next->mPrev = prev;
    }
    if (!prev) {
        thread->mMutexQueue.mHead = next;
    } else {
        prev->mNext = next;
    }
}
