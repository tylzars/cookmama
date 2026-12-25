#include "code_02073a40.h"

// Sets NNSSndSeqPlayer.mExtVolume.
NNSSndSeqPlayer *NNS_SndPlayerSetVolume(NNSSndSeqPlayer **handle, int volume) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq != NULL) {
        seq->mExtVolume = volume;
    }
    return seq;
}

// Sets NNSSndSeqPlayer.mInitVolume.
void NNS_SndPlayerSetInitialVolume(NNSSndSeqPlayer **handle, int volume) {
    if (*handle != NULL) {
        (*handle)->mInitVolume = volume;
    }
}
