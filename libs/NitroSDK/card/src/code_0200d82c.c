#include "code_0200d82c.h"
#include "code_02004850.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02007f70.h"
#include "code_0200c768.h"
#include "code_0200c800.h"
#include "code_0200ca98.h"
#include "thread_scheduler_2.h"

void CARDi_OnFifoRecv(s32 tag, s32 data, s32 err) {
    if (tag != 0xb) {
        return;
    }
    if (err == 0) {
        return;
    }
    (*(struct Unk0200d9dcZ *) &gAccessState).mUnk_114 = (*(struct Unk0200d9dcZ *) &gAccessState).mUnk_114 & ~0x20;
    OS_WakeupThreadDirect(gAccessState.mCurTh);
}

void CARDi_TaskThread(void) {
    CARDiCommon *v2;
    s32 v1;

    v2 = &gAccessState;
    while (TRUE) {
        v1 = OS_DisableInterrupts();
        while ((v2->mFlag & 8) == 0) {
            v2->mCurTh = &v2->mThread;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(v1);
        v2->mTaskFunc(v2);
    }
}

s32 CARDi_Request(CARDiCommon *common, s32 reqType, s32 retryCount) {
    s32 v1;
    CardCommandArg *v2;
    s32 v3;
    s32 v4;

    v1 = retryCount;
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
            v2 = common->mCmd;
            while (PXI_SendWordByFifo(0xb, (u32) v2, 1) < 0) {
            }
        }
        v3 = OS_DisableInterrupts();
        while ((common->mFlag & 0x20) != 0) {
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(v3);
        DC_InvalidateRange(common->mCmd, 0x60);
        v4 = common->mCmd->mResult;
        if (v4 != 4) {
            break;
        }
        v1--;
    } while (v1 > 0);
    return v4 == 0;
}
