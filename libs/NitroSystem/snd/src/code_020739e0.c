#include "code_020739e0.h"
#include "code_02006db8.h"
#include "code_020730bc.h"
#include "main/code_0202ec14.h"

void NNS_SndPlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority) {
    NNSSndSeqPlayer *v1;

    v1 = *handle;
    if (!v1) {
        return;
    }
    SND_SetPlayerChannelPriority(v1->mPlayerNo, priority);
}

void NNS_SndPlayerSetTempoRatio(NNSSndSeqPlayer **handle, s32 ratio) {
    NNSSndSeqPlayer *v1;

    v1 = *handle;
    if (!v1) {
        return;
    }
    SND_SetPlayerTempoRatio(v1->mPlayerNo, ratio);
}
