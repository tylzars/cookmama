#include "code_0200c800.h"
#include "code_02004850.h"
#include "code_02004918.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_0200622c.h"
#include "code_02006440.h"
#include "code_02007f70.h"
#include "code_020084c8.h"
#include "code_0200c768.h"
#include "code_0200d82c.h"
#include "thread_scheduler_2.h"

CARDiCommon gAccessState;

u8 data_020c4ca0[96];

void func_0200ca50(void (*a0)()) {
    CARDiCommon *const v1 = &gAccessState;

    OS_SetThreadPriority(&v1->mThread, v1->mPriority);
    v1->mCurTh = &v1->mThread;
    v1->mTaskFunc = a0;
    v1->mFlag |= 8;
    OS_WakeupThreadDirect(&v1->mThread);
}

void func_0200c9b4(u32 a0, u32 a1) {
    CARDiCommon *const p = &gAccessState;
    u32 v1 = OS_DisableInterrupts();

    if (p->mLockOwner == a0) {
        if (p->mLockTarget != a1) {
            func_02006440();
        }
    } else {
        while (p->mLockOwner != -3) {
            OS_SleepThread(&p->mLockQueue);
        }
        p->mLockOwner = a0;
        p->mLockTarget = a1;
    }
    p->mLockRef++;
    p->mCmd->mResult = 0;
    OS_RestoreInterrupts(v1);
}

void func_0200c910(u32 a0, u32 a1) {
    CARDiCommon *p = &gAccessState;
    u32 v1 = OS_DisableInterrupts();

    if (p->mLockOwner != a0 || p->mLockRef == 0) {
        func_02006440();
    } else {
        if (p->mLockTarget != a1) {
            func_02006440();
        }
        p->mLockRef--;
        if (p->mLockRef == 0) {
            p->mLockOwner = -3;
            p->mLockTarget = 0;
            OS_WakeupThread(&p->mLockQueue);
        }
    }
    p->mCmd->mResult = 0;
    OS_RestoreInterrupts(v1);
}

void func_0200c810(void) {
    CARDiCommon *v1;
    void *v2;
    s32 v3;

    v1 = &gAccessState;
    v2 = data_020c4ca0;
    v1->mLockOwner = -3;
    v1->mLockRef = 0;
    v1->mLockTarget = 0;
    v1->mCmd = (CardCommandArg *) v2;
    MIi_CpuClearFast(0, v2, 0x60);
    DC_FlushRange(data_020c4ca0, 0x60);
    if (*(vu16 *) 0x27ffc40 != 2) {
        MI_CpuCopy8((void *) 0x27ffe00, (void *) 0x27ffa80, 0x160);
    }
    v1->mLockQueue.mTail = 0;
    v1->mLockQueue.mHead = v1->mLockQueue.mTail;
    v1->mBusyQ.mTail = 0;
    v1->mBusyQ.mHead = v1->mBusyQ.mTail;
    v1->mPriority = 4;
    func_02004d2c(&v1->mThread, func_0200d980, 0, &data_020c5320, 0x400, v1->mPriority);
    OS_WakeupThreadDirect(&v1->mThread);
    PXI_SetFifoRecvCallback(0xb, (PXIFifoCallback) func_0200d9dc);
    v3 = *(vu16 *) 0x27ffc40;
    if (v3 == 2) {
        return;
    }
    func_0200c7c4(1);
}

s32 func_0200c800(void) {
    return data_020c4c9c;
}
