#include "microphone_init_and_sampling.h"
#include "archive_lookup_by_name.h"
#include "reset_owner_info_and_mac_address.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"
#include "microphone_pxi_sampling_commands.h"

void MicCommonCallback(u32 tag, u32 data, u32 err);
void PXI_Init(void);
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
BOOL PXI_IsCallbackReady(s32 fifotag, s32 proc);
u16 micInitialized;
MICWork micWork;
BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags);
u32 OS_RestoreInterrupts(u32 enabled);
u32 OS_DisableInterrupts(void);
void MicWaitBusy(void);
void MicGetResultCallback(u32 result, u32 arg);
BOOL MicStopAutoSampling(void);

void MIC_Init(void) {
    if (micInitialized != 0) {
        return;
    }
    micInitialized = 1;
    micWork.mLock = 0;
    micWork.mCallback = NULL;
    PXI_Init();
    while (PXI_IsCallbackReady(9, 1) == 0) {
    }
    SYSTEM_WORK_PTR->mMicLastAddress = NULL;
    PXI_SetFifoRecvCallback(9, MicCommonCallback);
}

u32 MIC_StartAutoSamplingAsync(MICAutoParam *param, void (*callback)(u32, u32), u32 arg) {
    OSIntrMode enabled;
    u32 typeFlags;
    u8 flags;
    u32 loopFlags;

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
            typeFlags = 0;
            break;
        case 1:
            typeFlags = 1;
            break;
        case 2:
            typeFlags = 2;
            break;
        case 3:
            typeFlags = 3;
            break;
        case 4:
            typeFlags = 5;
            break;
        case 5:
            typeFlags = 7;
            break;
        default:
            return 2;
    }
    loopFlags = (param->mLoopEnable != 0) ? (u8) (typeFlags | 0x10) : (u8) typeFlags;
    flags = loopFlags;
    enabled = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    micWork.mCallback = callback;
    micWork.mCallbackArg = arg;
    micWork.mFull = param->mFullCallback;
    micWork.mFullArg = param->mFullArg;
    if (MicStartAutoSampling(param->mBuffer, param->mSize, param->mRate, flags) != 0) {
        return 0;
    }
    return 3;
}

u32 MIC_StartAutoSampling(MICAutoParam *param) {
    u32 result;

    result = MIC_StartAutoSamplingAsync(param, MicGetResultCallback, 0);
    micWork.mCommonResult = result;
    if (result == 0) {
        MicWaitBusy();
    }
    return micWork.mCommonResult;
}

u32 MIC_StopAutoSamplingAsync(void (*callback)(u32, u32), u32 arg) {
    OSIntrMode enabled;

    enabled = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    micWork.mCallback = callback;
    micWork.mCallbackArg = arg;
    if (MicStopAutoSampling() != 0) {
        return 0;
    }
    return 3;
}

u32 MIC_StopAutoSampling(void) {
    u32 result;

    result = MIC_StopAutoSamplingAsync(MicGetResultCallback, 0);
    micWork.mCommonResult = result;
    if (result == 0) {
        MicWaitBusy();
    }
    return micWork.mCommonResult;
}
