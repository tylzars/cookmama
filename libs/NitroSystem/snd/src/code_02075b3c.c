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

// non-matching: regs: 28 words differ (first +0x8)
void func_02075cd0(void) {
    struct Unk02114fa4 *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = &data_02114fa4;
    v2 = 0;
    do {
        v3 = v1->mUnk_110;
        if (v3 << 0x1f >> 0x1f != 0) {
            if (v1->mUnk_114 == 0) {
                func_02075bf0(v1);
            } else {
                if (v3 << 0x1d >> 0x1f != 0 && v1->mUnk_118 != 0) {
                    NNS_SndStrmStart((NNSSndStrm *) v1);
                    v1->mUnk_110 = v1->mUnk_110 | 2;
                    v1->mUnk_110 = v1->mUnk_110 & ~4;
                }
                if (v1->mUnk_110 << 0x1e >> 0x1f != 0) {
                    NNSi_SndFaderUpdate((NNSSndFader *) (&v1->mUnk_e8));
                    v4 = gVolumeDecibelTable[v1->mUnk_154];
                    v5 = gVolumeDecibelTable[NNSi_SndFaderGet((NNSSndFader *) (&v1->mUnk_e8)) >> 8] + v4;
                    if (v5 != v1->mUnk_158) {
                        NNS_SndStrmSetVolume((NNSSndStrm *) v1, v5);
                        v1->mUnk_158 = v5;
                    }
                    if (v1->mUnk_110 << 0x1c >> 0x1f != 0 &&
                        NNSi_SndFaderIsFinished((NNSSndFader *) (&v1->mUnk_e8)) != 0) {
                        func_02075bf0(v1);
                    }
                }
            }
        }
        v2++;
        v1++;
    } while (v2 < 4);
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
