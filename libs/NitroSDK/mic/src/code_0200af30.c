#include "code_0200af30.h"
#include "code_020091a8.h"
#include "code_0200622c.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"
#include "code_0200ac70.h"

void MicCommonCallback(u32 tag, u32 data, u32 err);
void func_02007f64(void);
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
BOOL PXI_IsCallbackReady(s32 fifotag, s32 proc);
extern u16 micInitialized;
extern MICWork micWork;
BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
void func_0200ac58(void);
void MicGetResultCallback(u32 result, u32 arg);
BOOL MicStopAutoSampling(void);

void MIC_Init(void) {
    if (micInitialized != 0) {
        return;
    }
    micInitialized = 1;
    micWork.mLock = 0;
    micWork.mCallback = 0;
    func_02007f64();
    while (PXI_IsCallbackReady(9, 1) == 0) {
    }
    SYSTEM_WORK_PTR->mMicLastAddress = 0;
    PXI_SetFifoRecvCallback(9, MicCommonCallback);
}

u32 MIC_StartAutoSamplingAsync(MICAutoParam *param, void (*callback)(u32, u32), u32 arg) {
    OSIntrMode d;
    u32 e;
    u8 f;
    u32 g;

    if ((u32) param->mBuffer & 0x1f) {
        return 2;
    }
    if (param->mSize & 0x1f) {
        return 2;
    }
    if (param->mSize == 0) {
        return 2;
    }
    if (param->mRate < 0x400) {
        return 2;
    }
    switch (param->mType) {
        case 0:
            e = 0;
            break;
        case 1:
            e = 1;
            break;
        case 2:
            e = 2;
            break;
        case 3:
            e = 3;
            break;
        case 4:
            e = 5;
            break;
        case 5:
            e = 7;
            break;
        default:
            return 2;
    }
    g = (param->mLoopEnable != 0) ? (u8) (e | 0x10) : (u8) e;
    f = g;
    d = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(d);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(d);
    micWork.mCallback = callback;
    micWork.mCallbackArg = arg;
    micWork.mFull = param->mFullCallback;
    micWork.mFullArg = param->mFullArg;
    if (MicStartAutoSampling(param->mBuffer, param->mSize, param->mRate, f) != 0) {
        return 0;
    }
    return 3;
}

u32 MIC_StartAutoSampling(MICAutoParam *param) {
    u32 b;

    b = MIC_StartAutoSamplingAsync(param, MicGetResultCallback, 0);
    micWork.mCommonResult = b;
    if (b == 0) {
        func_0200ac58();
    }
    return micWork.mCommonResult;
}

u32 MIC_StopAutoSamplingAsync(void (*callback)(u32, u32), u32 arg) {
    OSIntrMode c;

    c = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(c);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(c);
    micWork.mCallback = callback;
    micWork.mCallbackArg = arg;
    if (MicStopAutoSampling() != 0) {
        return 0;
    }
    return 3;
}

u32 MIC_StopAutoSampling(void) {
    u32 a;

    a = MIC_StopAutoSamplingAsync(MicGetResultCallback, 0);
    micWork.mCommonResult = a;
    if (a == 0) {
        func_0200ac58();
    }
    return micWork.mCommonResult;
}
