#include "code_02075b3c.h"
#include "code_02004850.h"
#include "code_0200563c.h"
#include "code_020730bc.h"
#include "code_02073b70.h"
#include "code_02075720.h"
#include "code_02075e58.h"
#include "main/code_0202ec14.h"
#include "sound_archive_stream_player.h"
#include "sound_fader.h"

struct Unk02114aa8 *data_02114aa8;
struct OSMutex data_02114f80;
u8 data_02114f98[12];
NNSSndStrmPlayer data_02114fa4[4];

void NNSi_SndArcStrmMain(void) {
    s32 v1;
    s32 v2;
    u32 v3;
    NNSSndStrmPlayer *v4 = data_02114fa4;

    for (v1 = 0; v1 < 4; v1++, v4++) {
        if (v4->mActiveFlag == 0) {
            continue;
        }
        if (v4->mFinishCounter == 0) {
            ForceStopStream(v4);
            continue;
        }
        if (v4->mStartFlag != 0 && v4->mPrepareFlag != 0) {
            NNS_SndStrmStart(&v4->mStream);
            v4->mPlayFlag = 1;
            v4->mStartFlag = 0;
        }
        if (v4->mPlayFlag == 0) {
            continue;
        }
        NNSi_SndFaderUpdate(&v4->mFader);
        v2 = gVolumeDecibelTable[v4->mInitVolume];
        v3 = gVolumeDecibelTable[NNSi_SndFaderGet(&v4->mFader) >> 8];
        v2 = v3 + v2;
        if (v2 != v4->mVolume) {
            NNS_SndStrmSetVolume(&v4->mStream, v2);
            v4->mVolume = v2;
        }
        if (v4->mFadeOutFlag != 0 && NNSi_SndFaderIsFinished(&v4->mFader) != 0) {
            ForceStopStream(v4);
        }
    }
}

void FreePlayer(NNSSndStrmPlayer *player) {
    NNSSndStrmPlayer **v1;

    v1 = player->mHandle;
    if (v1) {
        *v1 = 0;
        player->mHandle = 0;
    }
    player->mActiveFlag = 0;
    player->mStartFlag = 0;
    player->mPlayFlag = 0;
}

void ForceStopStream(NNSSndStrmPlayer *player) {
    struct Unk02114aa8 *v1;
    struct Unk02114aa8 *v2;

    OS_LockMutex(&data_02114f80);
    v1 = data_02114aa8;
    if (v1 != 0) {
        OS_LockMutex(&v1->mUnk_4c8);
    }
    if (player->mPlayFlag != 0) {
        NNS_SndStrmStop(&player->mStream);
    }
    if (player->mActiveFlag != 0) {
        player->mUnk_16c(player);
    }
    ReleaseStreamPlayer(player);
    OS_UnlockMutex(&data_02114f80);
    v2 = data_02114aa8;
    if (v2 == 0) {
        return;
    }
    OS_UnlockMutex(&v2->mUnk_4c8);
}

void ReleaseStreamPlayer(NNSSndStrmPlayer *player) {
    struct Unk02114aa8 *v1;

    if (player->mActiveFlag == 0) {
        return;
    }
    FreeChannel(player);
    player->mUnk_164(player);
    RemoveCommandByPlayer((NNSFndList *) data_02114f98, player);
    v1 = data_02114aa8;
    if (v1 != 0) {
        RemoveCommandByPlayer(&v1->mUnk_4e0, player);
    }
    FreePlayer(player);
}

void FreeChannel(NNSSndStrmPlayer *player) {
    s32 v1;

    v1 = player->mAllocChannelCount;
    if (v1 == 0) {
        return;
    }
    player->mAllocChannelCount = v1 - 1;
    if (player->mAllocChannelCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->mStream);
}
