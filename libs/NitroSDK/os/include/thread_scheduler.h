#pragma once

#include "types.h"

// OSThread.mPriority of the first thread and of the idle thread.
enum {
    THREAD_PRIORITY_LAUNCHER = 0x10,
    THREAD_PRIORITY_IDLE = 0x20,
};

// OSThread.mState of a thread that has ended.
#define THREAD_STATE_FINISHED 2

// Words at the two ends of a thread stack, and the bit of OSThread.mCpsr that turns interrupts off.
#define STACK_CHECK_BOTTOM 0xfddb597d
#define STACK_CHECK_TOP 0x7bf9dd5b
#define THREAD_CPSR_IRQ_DISABLE 0x80

u32 OS_EnableScheduler(void);
u32 OS_DisableScheduler(void);

s32 OS_EnableInterrupts(void);
void OS_Halt(void);

void OSi_IdleThreadProc(void);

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

void OS_SetThreadDestructor(OSThread *thread, void (*dtor)(void *));

typedef struct OSThreadInfo {
    /* 00 */ u16 mIsNeedRescheduling;
    /* 02 */ u16 mIrqDepth;
    /* 04 */ OSThread *mCurrent;
    /* 08 */ OSThread *mList;
    /* 0c */ void (*mSwitchCallback)(OSThread *, OSThread *);
} OSThreadInfo;

void *OS_SetSwitchThreadCallback(void *callback);

BOOL OS_SetThreadPriority(OSThread *thread, u32 prio);

s32 OS_GetProcMode(void);
OSThread *OS_SaveContext(OSThread *thread);
extern u32 OSi_RescheduleCount;
extern OSThreadInfo OSi_ThreadInfo;
extern s32 (*OSi_SystemCallbackInSwitchThread)();
extern OSThread **OSi_CurrentThreadPtr;
void OS_LoadContext(u8 *);

void OSi_RescheduleThread(void);

OSThread *OS_SelectThread(void);

void OS_WakeupThreadDirect(OSThread *thread);

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32);

void OS_WakeupThread(OSThreadQueue *queue);
void OS_SleepThread(OSThreadQueue *queue);
void OSi_ExitThread_Destroy(void);
void OSi_ExitThread(u32 arg);

void OSi_ExitThread_ArgSpecified(OSThread *thread, u32 arg);

void OS_ExitThread(void);

extern char SDK_IRQ_STACKSIZE[];
extern char SDK_SYS_STACKSIZE[];
extern OSThread OSi_IdleThread;
extern s32 OSi_IsThreadInitialized;
extern OSThread OSi_LauncherThread;
void ThreadInitContext(OSThread *, void (*)(u32), u8 *);

void OS_CreateThread(OSThread *thread, void (*func)(), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_InitThread(void);

void OSi_RemoveThreadFromList(OSThread *thread);
void OSi_InsertThreadToList(OSThread *thread);

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread);

u32 OSi_GetUnusedThreadId(void);
