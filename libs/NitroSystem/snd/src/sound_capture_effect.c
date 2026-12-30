#include "sound_capture_effect.h"
#include "data_cache_flush.h"
#include "sound_player_channel_and_data_commands.h"
#include "sound_command_queue.h"
#include "sound_system_init_and_update.h"
#include "sound_fader_value.h"
#include "frame_heap_head_and_tail_alloc.h"
#include "sound_command_requests.h"
#include "sound_fader_update_and_sequence_info.h"
#include "message_queues.h"

s32 sCaptureClearedWord;

void InitCaptureState(void) {
    sCaptureClearedWord = 0;
    sCapParam.mActiveFlag = 0;
}

OSMessageQueue sMesgQ;
CaptureParam sCapParam;

void NNSi_SndCaptureMain(void) {
    CaptureParam *capture;
    NNSSndFader *levelFader;
    s32 scaledLevel;

    capture = &sCapParam;
    if (capture->mActiveFlag == 0) {
        return;
    }
    if (capture->mType != 0) {
        return;
    }
    levelFader = &capture->mFader;
    NNSi_SndFaderUpdate(levelFader);
    if (capture->mFadeOutFlag != 0 && NNSi_SndFaderIsFinished(levelFader) != 0) {
        NNSi_SndCaptureStop();
        return;
    }
    scaledLevel = NNSi_SndFaderGet(levelFader) >> 8;
    if (scaledLevel == capture->mVolume) {
        return;
    }
    SND_SetChannelVolume(capture->mPlayChBitMask, scaledLevel, 0);
    capture->mVolume = scaledLevel;
}

void NNSi_SndCaptureStop(void) {
    CaptureParam *capture;
    s32 hasAlarm;
    u32 tag;

    capture = &sCapParam;
    if (capture->mActiveFlag == 0) {
        return;
    }
    hasAlarm = capture->mAlarmNo >= 0;
    SND_StopTimer(capture->mPlayChBitMask, capture->mCapBitMask, hasAlarm != 0 ? 1 << capture->mAlarmNo : 0, 0);
    if (hasAlarm != 0) {
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        while (OS_ReceiveMessage(&sMesgQ, NULL, 0) != 0) {
        }
    }
    if (capture->mCapBitMask != 0) {
        NNS_SndUnlockCapture(capture->mCapBitMask);
    }
    if (capture->mChBitMask != 0) {
        NNS_SndUnlockChannel(capture->mChBitMask);
    }
    if (hasAlarm != 0) {
        NNS_SndFreeAlarm(capture->mAlarmNo);
    }
    if (capture->mType == 1) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    capture->mActiveFlag = FALSE;
}

void NNSi_SndCaptureBeginSleep(void) {
    CaptureParam *capture;
    u32 tag;

    capture = &sCapParam;
    if (capture->mActiveFlag == 0) {
        return;
    }
    SND_StopTimer(capture->mPlayChBitMask, capture->mCapBitMask, capture->mAlarmNo >= 0 ? 1 << capture->mAlarmNo : 0,
                  0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

void NNSi_SndCaptureEndSleep(void) {
    CaptureParam *capture;

    capture = &sCapParam;
    if (capture->mActiveFlag == 0) {
        return;
    }
    capture->mCurBuffer = 0;
    MIi_CpuClear32(0, capture->mBufferL, capture->mBufLen);
    MIi_CpuClear32(0, capture->mBufferR, capture->mBufLen);
    DC_FlushRange(capture->mBufferL, capture->mBufLen);
    DC_FlushRange(capture->mBufferR, capture->mBufLen);
    SND_StartTimer(capture->mPlayChBitMask, capture->mCapBitMask, capture->mAlarmNo >= 0 ? 1 << capture->mAlarmNo : 0,
                   0);
}
