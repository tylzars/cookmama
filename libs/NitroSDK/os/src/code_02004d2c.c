#include "code_02004d2c.h"
#include "code_02003834.h"
#include "code_0200386c.h"
#include "code_02004850.h"
#include "code_020048c8.h"
#include "code_020048dc.h"
#include "code_020049cc.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d00.h"
#include "code_02004f90.h"
#include "console_type_detection.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "thread_scheduler_4.h"

OSThreadInfo OSi_ThreadInfo;
OSThread OSi_IdleThread;

s32 data_020c2c10;
OSThread data_020c2ce4;
u32 data_020c2da4[0x32];

void func_02004e34(void) {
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
    func_02004d2c(&OSi_IdleThread, func_020048c8, 0, data_020c2da4 + 0x32, 0xc8, 0x1f);
    OSi_IdleThread.mPriority = 0x20;
    OSi_IdleThread.mState = 1;
}

void func_02004d2c(OSThread *a0, void (*a1)(), void *a2, void *a3, u32 a4, u32 a5) {
    s32 v1;
    s32 v2;
    u8 *v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_GetUnusedThreadId();
    a0->mPriority = a5;
    a0->mId = v2;
    a0->mState = 0;
    a0->mProfiler = 0;
    OSi_InsertThreadToList(a0);
    a0->mStackBottom = a3;
    v3 = (u8 *) a3 - a4;
    a0->mStackTop = v3;
    a0->mStackWarningOffset = 0;
    *(u32 *) (a0->mStackBottom - 4) = 0xfddb597d;
    *(u32 *) a0->mStackTop = 0x7bf9dd5b;
    a0->mExitQueue.mTail = 0;
    a0->mExitQueue.mHead = a0->mExitQueue.mTail;
    ThreadInitContext(a0, a1, (u8 *) a3 - 4);
    a0->mR0 = (u32) a2;
    a0->mLr = OS_ExitThread;
    func_020069d8(0, v3 + 4, a4 - 8);
    a0->mMutex = 0;
    a0->mMutexQueue.mHead = 0;
    a0->mMutexQueue.mTail = 0;
    func_02004850(a0, 0);
    a0->mQueue = 0;
    a0->mLinkNext = 0;
    a0->mLinkPrev = a0->mLinkNext;
    func_020069d8(0, a0->mSpecific, sizeof(a0->mSpecific));
    a0->mAlarmForSleep = 0;
    OS_RestoreInterrupts(v1);
}
