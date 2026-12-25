#include "code_0200d82c.h"
#include "code_02004850.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02007f70.h"
#include "code_0200c768.h"
#include "code_0200c800.h"
#include "code_0200ca98.h"
#include "thread_scheduler_2.h"

void func_0200d9dc(s32 a0, s32 a1, s32 a2) {
    if (a0 != 0xb) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    (*(struct Unk0200d9dcZ *) &gAccessState).mUnk_114 = (*(struct Unk0200d9dcZ *) &gAccessState).mUnk_114 & ~0x20;
    OS_WakeupThreadDirect(gAccessState.mCurTh);
}

// non-matching: size: 4 bytes larger (0x60 vs 0x5c); 5 words differ (first +0x8)
void func_0200d980(void) {
    s32 v1;

    while (TRUE) {
        v1 = OS_DisableInterrupts();
        while ((gAccessState.mFlag & 8) == 0) {
            gAccessState.mCurTh = &gAccessState.mThread;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(v1);
        gAccessState.mTaskFunc(&gAccessState);
    }
}

s32 func_0200d82c(CARDiCommon *a0, s32 a1, s32 a2) {
    s32 v1;
    CardCommandArg *v2;
    s32 v3;
    s32 v4;

    v1 = a2;
    if ((a0->mFlag & 2) == 0) {
        a0->mFlag = a0->mFlag | 2;
        while (PXI_IsCallbackReady(0xb, 1) == 0) {
            OS_SpinWait(0x64);
        }
        func_0200d82c(a0, 0, 1);
    }
    DC_FlushRange(a0->mCmd, 0x60);
    DC_WaitWriteBufferEmpty();
    do {
        a0->mCommand = a1;
        a0->mFlag = a0->mFlag | 0x20;
        while (PXI_SendWordByFifo(0xb, a1, 1) < 0) {
        }
        if (a1 == 0) {
            v2 = a0->mCmd;
            while (PXI_SendWordByFifo(0xb, (u32) v2, 1) < 0) {
            }
        }
        v3 = OS_DisableInterrupts();
        while ((a0->mFlag & 0x20) != 0) {
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(v3);
        DC_InvalidateRange(a0->mCmd, 0x60);
        v4 = a0->mCmd->mResult;
        if (v4 != 4) {
            break;
        }
        v1--;
    } while (v1 > 0);
    return v4 == 0;
}
