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
struct Unk02114fa4 data_02114fa4[4];

void NNSi_SndArcStrmMain(void) {
    s32 v1;
    s32 v2;
    u32 v3;
    struct Unk02114fa4 *v4 = data_02114fa4;

    for (v1 = 0; v1 < 4; v1++, v4++) {
        if (v4->mUnk_110 << 0x1f >> 0x1f == 0) {
            continue;
        }
        if (v4->mUnk_114 == 0) {
            ForceStopStream(v4);
            continue;
        }
        if (v4->mUnk_110 << 0x1d >> 0x1f != 0 && v4->mUnk_118 != 0) {
            NNS_SndStrmStart((NNSSndStrm *) v4);
            v4->mUnk_110 = v4->mUnk_110 | 2;
            v4->mUnk_110 = v4->mUnk_110 & ~4;
        }
        if (v4->mUnk_110 << 0x1e >> 0x1f == 0) {
            continue;
        }
        NNSi_SndFaderUpdate((NNSSndFader *) (&v4->mUnk_e8));
        v2 = gVolumeDecibelTable[v4->mUnk_154];
        v3 = gVolumeDecibelTable[NNSi_SndFaderGet((NNSSndFader *) (&v4->mUnk_e8)) >> 8];
        v2 = v3 + v2;
        if (v2 != v4->mUnk_158) {
            NNS_SndStrmSetVolume((NNSSndStrm *) v4, v2);
            v4->mUnk_158 = v2;
        }
        if (v4->mUnk_110 << 0x1c >> 0x1f != 0 && NNSi_SndFaderIsFinished((NNSSndFader *) (&v4->mUnk_e8)) != 0) {
            ForceStopStream(v4);
        }
    }
}

void FreePlayer(struct Unk02114fa4 *player) {
    s32 *v1;

    v1 = player->mUnk_14c;
    if (v1) {
        *v1 = 0;
        player->mUnk_14c = 0;
    }
    player->mUnk_110 = player->mUnk_110 & ~1;
    player->mUnk_110 = player->mUnk_110 & ~4;
    player->mUnk_110 = player->mUnk_110 & ~2;
}

void ForceStopStream(struct Unk02114fa4 *player) {
    struct Unk02114aa8 *v1;
    struct Unk02114aa8 *v2;

    OS_LockMutex(&data_02114f80);
    v1 = data_02114aa8;
    if (v1 != 0) {
        OS_LockMutex(&v1->mUnk_4c8);
    }
    if (player->mUnk_110 << 0x1e >> 0x1f != 0) {
        NNS_SndStrmStop((NNSSndStrm *) player);
    }
    if (player->mUnk_110 << 0x1f >> 0x1f != 0) {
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

void ReleaseStreamPlayer(struct Unk02114fa4 *player) {
    struct Unk02114aa8 *v1;

    if (player->mUnk_110 << 0x1f >> 0x1f == 0) {
        return;
    }
    FreeChannel(player);
    player->mUnk_164(player);
    RemoveCommandByPlayer((NNSFndList *) data_02114f98, (NNSSndStrmPlayer *) player);
    v1 = data_02114aa8;
    if (v1 != 0) {
        RemoveCommandByPlayer(&v1->mUnk_4e0, (NNSSndStrmPlayer *) player);
    }
    FreePlayer(player);
}

void FreeChannel(struct Unk02114fa4 *player) {
    s32 v1;

    v1 = player->mUnk_120;
    if (v1 == 0) {
        return;
    }
    player->mUnk_120 = v1 - 1;
    if (player->mUnk_120 != 0) {
        return;
    }
    NNS_SndStrmFreeChannel((NNSSndStrm *) player);
}
