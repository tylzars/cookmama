#pragma once

#include "types.h"
#include "thread_scheduler.h"

typedef struct WorkerTask {
    /* 00 */ struct WorkerTask *mNext;
    /* 04 */ u32 mInUse : 1;
    /* 04 */ u32 mPriority : 31;
    /* 08 */ void (*mRun)();
    /* 0c */ void (*mDone)();
    /* 10 */ u8 mUnk_10[0x10];
} WorkerTask;

typedef struct WorkerQueue {
    /* 00 */ OSThread mThread;
    /* c0 */ WorkerTask *volatile mFirstTask;
    /* c4 */ WorkerTask mStopTask;
    /* e4 */ u8 mStack[4];
} WorkerQueue;

u32 MBi_IsTaskBusy(WorkerTask *task);
void MBi_InitTaskInfo(void *taskInfo);
s32 MBi_IsTaskAvailable(void);
