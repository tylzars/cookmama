#include "code_02073e2c.h"
#include "code_02005850.h"
#include "code_02006db8.h"
#include "code_020070e8.h"
#include "code_020730bc.h"
#include "code_02075e58.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "sound_command_requests.h"
#include "sound_fader.h"
#include "thread_sync_and_console_info_6.h"

s32 sCaptureClearedWord;

void InitCaptureState(void) {
    sCaptureClearedWord = 0;
    sCapParam.mActiveFlag = 0;
}

OSMessageQueue data_021149f4;
CaptureParam sCapParam;

void NNSi_SndCaptureMain(void) {
    CaptureParam *v1;
    NNSSndFader *v3;
    s32 v2;

    v1 = &sCapParam;
    if (v1->mActiveFlag == 0) {
        return;
    }
    if (v1->mType != 0) {
        return;
    }
    v3 = &v1->mFader;
    NNSi_SndFaderUpdate(v3);
    if (v1->mFadeOutFlag != 0 && NNSi_SndFaderIsFinished(v3) != 0) {
        NNSi_SndCaptureStop();
        return;
    }
    v2 = NNSi_SndFaderGet(v3) >> 8;
    if (v2 == v1->mVolume) {
        return;
    }
    SND_SetChannelVolume(v1->mPlayChBitMask, v2, 0);
    v1->mVolume = v2;
}

void NNSi_SndCaptureStop(void) {
    CaptureParam *v1;
    s32 v2;
    u32 v3;

    v1 = &sCapParam;
    if (v1->mActiveFlag == 0) {
        return;
    }
    v2 = v1->mAlarmNo >= 0;
    SND_StopTimer(v1->mPlayChBitMask, v1->mCapBitMask, v2 != 0 ? 1 << v1->mAlarmNo : 0, 0);
    if (v2 != 0) {
        v3 = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(v3);
        while (OS_ReceiveMessage(&data_021149f4, 0, 0) != 0) {
        }
    }
    if (v1->mCapBitMask != 0) {
        NNS_SndUnlockCapture(v1->mCapBitMask);
    }
    if (v1->mChBitMask != 0) {
        NNS_SndUnlockChannel(v1->mChBitMask);
    }
    if (v2 != 0) {
        NNS_SndFreeAlarm(v1->mAlarmNo);
    }
    if (v1->mType == 1) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    v1->mActiveFlag = 0;
}

void NNSi_SndCaptureBeginSleep(void) {
    CaptureParam *v1;
    u32 v2;

    v1 = &sCapParam;
    if (v1->mActiveFlag == 0) {
        return;
    }
    SND_StopTimer(v1->mPlayChBitMask, v1->mCapBitMask, v1->mAlarmNo >= 0 ? 1 << v1->mAlarmNo : 0, 0);
    v2 = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(v2);
}

void NNSi_SndCaptureEndSleep(void) {
    CaptureParam *v1;

    v1 = &sCapParam;
    if (v1->mActiveFlag == 0) {
        return;
    }
    v1->mCurBuffer = 0;
    MIi_CpuClear32(0, v1->mBufferL, v1->mBufLen);
    MIi_CpuClear32(0, v1->mBufferR, v1->mBufLen);
    DC_FlushRange(v1->mBufferL, v1->mBufLen);
    DC_FlushRange(v1->mBufferR, v1->mBufLen);
    SND_StartTimer(v1->mPlayChBitMask, v1->mCapBitMask, v1->mAlarmNo >= 0 ? 1 << v1->mAlarmNo : 0, 0);
}
