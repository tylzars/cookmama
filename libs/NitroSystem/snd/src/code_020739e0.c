#include "code_020739e0.h"
#include "code_02006db8.h"
#include "code_020730bc.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"

void NNS_SndPlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority) {
    NNSSndSeqPlayer *seq;

    seq = *handle;
    if (!seq) {
        return;
    }
    SND_SetPlayerChannelPriority(seq->mPlayerNo, priority);
}

void NNS_SndPlayerSetTempoRatio(NNSSndSeqPlayer **handle, s32 ratio) {
    NNSSndSeqPlayer *seq;

    seq = *handle;
    if (!seq) {
        return;
    }
    SND_SetPlayerTempoRatio(seq->mPlayerNo, ratio);
}
