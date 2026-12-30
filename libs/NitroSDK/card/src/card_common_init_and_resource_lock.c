#include "card_common_init_and_resource_lock.h"
#include "thread_scheduler.h"
#include "reset_owner_info_and_mac_address.h"
#include "terminate_by_endless_halt.h"
#include "arm_fifo_messaging.h"
#include "file_path_and_open_close_commands.h"
#include "card_enable_and_async_wait.h"
#include "card_request_and_task_thread.h"
#include "console_type_detection.h"

CARDiCommon gAccessState __attribute__((aligned(32)));

u8 gRequestBlock[96] __attribute__((aligned(32)));

void CARDi_SetTask(void (*task)()) {
    CARDiCommon *const common = &gAccessState;

    OS_SetThreadPriority(&common->mThread, common->mPriority);
    common->mCurTh = &common->mThread;
    common->mTaskFunc = task;
    common->mFlag |= ACCESS_FLAG_TASK_PENDING;
    OS_WakeupThreadDirect(&common->mThread);
}

void CARDi_LockResource(u32 owner, u32 target) {
    CARDiCommon *const common = &gAccessState;
    u32 savedInterrupts = OS_DisableInterrupts();

    if (common->mLockOwner == owner) {
        if (common->mLockTarget != target) {
            OS_Terminate();
        }
    } else {
        while (common->mLockOwner != -3) {
            OS_SleepThread(&common->mLockQueue);
        }
        common->mLockOwner = owner;
        common->mLockTarget = target;
    }
    common->mLockRef++;
    common->mCmd->mResult = ACCESS_RESULT_OK;
    OS_RestoreInterrupts(savedInterrupts);
}

void CARDi_UnlockResource(u32 owner, u32 target) {
    CARDiCommon *common = &gAccessState;
    u32 savedInterrupts = OS_DisableInterrupts();

    if (common->mLockOwner != owner || common->mLockRef == 0) {
        OS_Terminate();
    } else {
        if (common->mLockTarget != target) {
            OS_Terminate();
        }
        common->mLockRef--;
        if (common->mLockRef == 0) {
            common->mLockOwner = -3;
            common->mLockTarget = 0;
            OS_WakeupThread(&common->mLockQueue);
        }
    }
    common->mCmd->mResult = ACCESS_RESULT_OK;
    OS_RestoreInterrupts(savedInterrupts);
}

void CARDi_InitCommon(void) {
    CARDiCommon *common;
    void *commandArg;
    s32 bootType;

    common = &gAccessState;
    commandArg = gRequestBlock;
    common->mLockOwner = -3;
    common->mLockRef = 0;
    common->mLockTarget = 0;
    common->mCmd = (CardCommandArg *) commandArg;
    MIi_CpuClearFast(0, commandArg, 0x60);
    DC_FlushRange(gRequestBlock, 0x60);
    if (*(vu16 *) 0x27ffc40 != 2) {
        MI_CpuCopy8((void *) 0x27ffe00, (void *) 0x27ffa80, sizeof(CARDRomHeader));
    }
    common->mLockQueue.mTail = NULL;
    common->mLockQueue.mHead = common->mLockQueue.mTail;
    common->mBusyQ.mTail = NULL;
    common->mBusyQ.mHead = common->mBusyQ.mTail;
    common->mPriority = ACCESS_TASK_THREAD_PRIORITY;
    OS_CreateThread(&common->mThread, CARDi_TaskThread, NULL, &gRomBaseOffset, 0x400, common->mPriority);
    OS_WakeupThreadDirect(&common->mThread);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    bootType = *(vu16 *) 0x27ffc40;
    if (bootType == 2) {
        return;
    }
    CARD_Enable(TRUE);
}

s32 CARD_IsEnabled(void) {
    return CARDi_EnableFlag;
}
