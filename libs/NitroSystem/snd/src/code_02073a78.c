#include "code_02073a78.h"

// Detaches handle from its sequence player.
void NNS_SndHandleReleaseSeq(NNSSndSeqPlayer **handle) {
    NNSSndSeqPlayer *seq = *handle;

    if (seq != NULL) {
        seq->mHandle = NULL;
        *handle = NULL;
    }
}
