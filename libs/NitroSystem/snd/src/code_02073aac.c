#include "code_02073aac.h"
#include "code_02073548.h"

extern NNSSndSeqPlayer sSeqPlayer[16];

// Stops every sequence player that is in use.
void NNS_SndPlayerStopSeqAll(u32 fadeSteps) {
    s32 playerNo;
    NNSSndSeqPlayer *seq;

    for (playerNo = 0, seq = sSeqPlayer; playerNo < 16; playerNo++) {
        if (seq->mStatus != SEQ_PLAYER_FREE) {
            NNSi_SndPlayerStopSeq(seq, fadeSteps);
        }
        seq++;
    }
}
