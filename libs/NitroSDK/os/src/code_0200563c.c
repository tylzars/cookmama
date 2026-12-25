#include "code_0200563c.h"
#include "code_02004850.h"
#include "code_020049cc.h"
#include "code_02004b18.h"
#include "code_02005040.h"
#include "thread_scheduler_2.h"

void func_020057c8(OSMutex *a0) {
    a0->mQueue.mTail = 0;
    a0->mQueue.mHead = a0->mQueue.mTail;
    a0->mHolder = 0;
    a0->mLockCount = 0;
}

void func_0200573c(OSMutex *a0) {
    s32 v1;
    OSThread *v2;
    OSThread *v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    while (TRUE) {
        v3 = a0->mHolder;
        if (!v3) {
            a0->mHolder = v2;
            a0->mLockCount = a0->mLockCount + 1;
            func_02005660(v2, a0);
            break;
        }
        if (v3 == v2) {
            a0->mLockCount = a0->mLockCount + 1;
            break;
        }
        v2->mMutex = a0;
        OS_SleepThread(&a0->mQueue);
        v2->mMutex = 0;
    }
    OS_RestoreInterrupts(v1);
}

void func_020056cc(OSMutex *a0) {
    s32 v1;
    OSThread *v2;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    if (a0->mHolder == v2 && (a0->mLockCount = a0->mLockCount - 1) == 0) {
        func_0200563c(v2, a0);
        a0->mHolder = 0;
        OS_WakeupThread(&a0->mQueue);
    }
    OS_RestoreInterrupts(v1);
}

void func_02005684(OSThread *a0) {
    OSMutexQueue *v1;
    OSMutex *v2;

    if (!a0->mMutexQueue.mHead) {
        return;
    }
    v1 = &a0->mMutexQueue;
    do {
        v2 = func_02005040(v1);
        v2->mLockCount = 0;
        v2->mHolder = 0;
        OS_WakeupThread(&v2->mQueue);
    } while (a0->mMutexQueue.mHead);
}

void func_02005660(OSThread *a0, OSMutex *a1) {
    OSMutex *v1;

    v1 = a0->mMutexQueue.mTail;
    if (!v1) {
        a0->mMutexQueue.mHead = a1;
    } else {
        v1->mNext = a1;
    }
    a1->mPrev = v1;
    a1->mNext = 0;
    a0->mMutexQueue.mTail = a1;
}

void func_0200563c(OSThread *a0, OSMutex *a1) {
    OSMutex *v1;
    OSMutex *v2;

    v1 = a1->mNext;
    v2 = a1->mPrev;
    if (!v1) {
        a0->mMutexQueue.mTail = v2;
    } else {
        v1->mPrev = v2;
    }
    if (!v2) {
        a0->mMutexQueue.mHead = v1;
    } else {
        v2->mNext = v1;
    }
}
