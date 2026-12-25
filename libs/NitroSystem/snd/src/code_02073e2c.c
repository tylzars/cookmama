#include "code_02073e2c.h"
#include "code_02006db8.h"
#include "code_020730bc.h"
#include "code_02075e58.h"
#include "main/code_0202ec14.h"
#include "sound_fader.h"

void func_0207400c(void) {
    struct Unk02114a14 *v1;
    struct Unk02075e58 *v2;
    s32 v3;
    s32 v4;

    v1 = &sCapParam;
    if (v1->mUnk_00 == 0) {
        return;
    }
    if (v1->mUnk_04 != 0) {
        return;
    }
    v2 = &v1->mUnk_3c;
    NNSi_SndFaderUpdate((NNSSndFader *) v2);
    if (v1->mUnk_4c != 0 && (v3 = NNSi_SndFaderIsFinished((NNSSndFader *) v2)) != 0) {
        func_02073f10(v3);
        return;
    }
    v4 = NNSi_SndFaderGet((NNSSndFader *) v2) >> 8;
    if (v4 == v1->mUnk_50) {
        return;
    }
    SND_SetChannelVolume(v1->mUnk_24, v4, 0);
    v1->mUnk_50 = v4;
}
