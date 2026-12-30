#include "card_request_and_task_thread.h"
#include "thread_scheduler.h"
#include "arm_fifo_messaging.h"
#include "card_enable_and_async_wait.h"
#include "card_common_init_and_resource_lock.h"
#include "card_init_rom_read_and_backup_commands.h"

void CARDi_OnFifoRecv(s32 tag, s32 data, s32 err) {
    if (tag != 0xb) {
        return;
    }
    if (err == 0) {
        return;
    }
    (*(struct Unk0200d9dcZ *) &gAccessState).mFlag = (*(struct Unk0200d9dcZ *) &gAccessState).mFlag & ~0x20;
    OS_WakeupThreadDirect(gAccessState.mCurTh);
}

void CARDi_TaskThread(void) {
    CARDiCommon *common;
    s32 enabled;

    common = &gAccessState;
    while (TRUE) {
        enabled = OS_DisableInterrupts();
        while ((common->mFlag & 8) == 0) {
            common->mCurTh = &common->mThread;
            OS_SleepThread(NULL);
        }
        OS_RestoreInterrupts(enabled);
        common->mTaskFunc(common);
    }
}

s32 CARDi_Request(CARDiCommon *common, s32 reqType, s32 retryCount) {
    s32 triesLeft;
    CardCommandArg *cmd;
    s32 enabled;
    s32 result;

    triesLeft = retryCount;
    if ((common->mFlag & 2) == 0) {
        common->mFlag = common->mFlag | 2;
        while (PXI_IsCallbackReady(0xb, 1) == 0) {
            OS_SpinWait(0x64);
        }
        CARDi_Request(common, 0, 1);
    }
    DC_FlushRange(common->mCmd, 0x60);
    DC_WaitWriteBufferEmpty();
    do {
        common->mCommand = reqType;
        common->mFlag = common->mFlag | 0x20;
        while (PXI_SendWordByFifo(0xb, reqType, 1) < 0) {
        }
        if (reqType == 0) {
            cmd = common->mCmd;
            while (PXI_SendWordByFifo(0xb, (u32) cmd, 1) < 0) {
            }
        }
        enabled = OS_DisableInterrupts();
        while ((common->mFlag & 0x20) != 0) {
            OS_SleepThread(NULL);
        }
        OS_RestoreInterrupts(enabled);
        DC_InvalidateRange(common->mCmd, 0x60);
        result = common->mCmd->mResult;
        if (result != 4) {
            break;
        }
        triesLeft--;
    } while (triesLeft > 0);
    return result == 0;
}
