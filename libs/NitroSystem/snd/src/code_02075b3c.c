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
struct Unk02114f80 data_02114f80;
u8 data_02114f98[12];
struct Unk02114fa4 data_02114fa4[4];

void func_02075cd0(void) {
    s32 v1;
    s32 v2;
    u32 v3;
    struct Unk02114fa4 *v4 = data_02114fa4;

    for (v1 = 0; v1 < 4; v1++, v4++) {
        if (v4->mUnk_110 << 0x1f >> 0x1f == 0) {
            continue;
        }
        if (v4->mUnk_114 == 0) {
            func_02075bf0(v4);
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
            func_02075bf0(v4);
        }
    }
}

void func_02075c94(struct Unk02114fa4 *a0) {
    s32 *v1;

    v1 = a0->mUnk_14c;
    if (v1) {
        *v1 = 0;
        a0->mUnk_14c = 0;
    }
    a0->mUnk_110 = a0->mUnk_110 & ~1;
    a0->mUnk_110 = a0->mUnk_110 & ~4;
    a0->mUnk_110 = a0->mUnk_110 & ~2;
}

void func_02075bf0(struct Unk02114fa4 *a0) {
    struct Unk02114aa8 *v1;
    struct Unk02114aa8 *v2;

    func_0200573c((struct Unk020054b8 *) (&data_02114f80));
    v1 = data_02114aa8;
    if (v1 != 0) {
        func_0200573c((struct Unk020054b8 *) (&v1->mUnk_4c8));
    }
    if (a0->mUnk_110 << 0x1e >> 0x1f != 0) {
        NNS_SndStrmStop((NNSSndStrm *) a0);
    }
    if (a0->mUnk_110 << 0x1f >> 0x1f != 0) {
        a0->mUnk_16c(a0);
    }
    func_02075b84(a0);
    func_020056cc((struct Unk020054b8 *) (&data_02114f80));
    v2 = data_02114aa8;
    if (v2 == 0) {
        return;
    }
    func_020056cc((struct Unk020054b8 *) (&v2->mUnk_4c8));
}

void func_02075b84(struct Unk02114fa4 *a0) {
    struct Unk02114aa8 *v1;

    if (a0->mUnk_110 << 0x1f >> 0x1f == 0) {
        return;
    }
    func_02075b3c(a0);
    a0->mUnk_164(a0);
    RemoveCommandByPlayer((NNSFndList *) data_02114f98, (NNSSndStrmPlayer *) a0);
    v1 = data_02114aa8;
    if (v1 != 0) {
        RemoveCommandByPlayer(&v1->mUnk_4e0, (NNSSndStrmPlayer *) a0);
    }
    func_02075c94(a0);
}

void func_02075b3c(struct Unk02114fa4 *a0) {
    s32 v1;

    v1 = a0->mUnk_120;
    if (v1 == 0) {
        return;
    }
    a0->mUnk_120 = v1 - 1;
    if (a0->mUnk_120 != 0) {
        return;
    }
    NNS_SndStrmFreeChannel((NNSSndStrm *) a0);
}
