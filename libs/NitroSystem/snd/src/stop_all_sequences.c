#include "sequence_number_and_player_setup.h"
#include "stop_all_sequences.h"
#include "sequence_player_stop_pause_and_heap.h"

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
