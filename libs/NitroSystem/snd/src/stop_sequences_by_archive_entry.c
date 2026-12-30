#include "stop_sequences_by_archive_entry.h"
#include "sound_system_init_and_update.h"

void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
extern NNSSndSeqPlayer sSeqPlayer[16];

void StopSeqPlayersBySeqNoAndArc(s32 seqArcNo, s32 index, s32 fadeSteps) {
    s32 i;
    struct NNSSndSeqPlayer *seq;

    seq = sSeqPlayer;
    for (i = 0; i < 0x10; i++) {
        if (seq->mStatus != 0 && seq->mSeqType == 2 && seq->mSeqNo == seqArcNo && seq->mSeqArcIndex == index) {
            NNSi_SndPlayerStopSeq(seq, fadeSteps);
        }
        seq++;
    }
}
