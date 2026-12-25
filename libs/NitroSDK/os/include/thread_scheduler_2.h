#pragma once

#include "types.h"

typedef struct OSThread OSThread;

typedef struct OSThreadQueue {
    /* 00 */ OSThread *mHead;
    /* 04 */ OSThread *mTail;
} OSThreadQueue;

// A mutex: its thread queue, the holder, the lock count and the links into the mutex queue of the holder thread.
typedef struct OSMutex {
    /* 00 */ OSThreadQueue mQueue;
    /* 08 */ OSThread *mHolder;
    /* 0c */ u32 mLockCount;
    /* 10 */ struct OSMutex *mNext;
    /* 14 */ struct OSMutex *mPrev;
} OSMutex;

// Head and tail of the mutexes a thread holds.
typedef struct OSMutexQueue {
    /* 00 */ OSMutex *mHead;
    /* 04 */ OSMutex *mTail;
} OSMutexQueue;

struct OSThread {
    /* 00 */ u32 mCpsr;
    /* 04 */ u32 mR0;
    /* 08 */ u32 mR1;
    /* 0c */ u32 mR2;
    /* 10 */ u32 mR3;
    /* 14 */ u32 mR4;
    /* 18 */ u32 mR5;
    /* 1c */ u32 mR6;
    /* 20 */ u32 mR7;
    /* 24 */ u32 mR8;
    /* 28 */ u32 mR9;
    /* 2c */ u32 mR10;
    /* 30 */ u32 mR11;
    /* 34 */ u32 mR12;
    /* 38 */ u8 *mSp;
    /* 3c */ void (*mLr)(void);
    /* 40 */ u32 mPcPlus4;
    /* 44 */ u8 *mSpSvc;
    /* 48 */ u8 mCpContext[0x1c];
    /* 64 */ u32 mState;
    /* 68 */ OSThread *mNext;
    /* 6c */ u32 mId;
    /* 70 */ u32 mPriority;
    /* 74 */ u32 mProfiler;
    /* 78 */ OSThreadQueue *mQueue;
    /* 7c */ OSThread *mLinkPrev;
    /* 80 */ OSThread *mLinkNext;
    /* 84 */ OSMutex *mMutex;
    /* 88 */ OSMutexQueue mMutexQueue;
    /* 90 */ u8 *mStackTop;
    /* 94 */ u8 *mStackBottom;
    /* 98 */ u32 mStackWarningOffset;
    /* 9c */ OSThreadQueue mExitQueue;
    /* a4 */ void *mSpecific[3];
    /* b0 */ struct OSAlarm *mAlarmForSleep;
    /* b4 */ void (*mDestructor)(void *);
    /* b8 */ u8 mPad[8];
};

u32 OS_GetThreadPriority(OSThread *thread);
