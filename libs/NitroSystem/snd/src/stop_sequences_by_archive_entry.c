#include "sequence_player_stop_pause_and_heap.h"
#include "sequence_number_and_player_setup.h"
#include "stop_sequences_by_archive_entry.h"
#include "sound_system_init_and_update.h"

void StopSeqPlayersBySeqNoAndArc(s32 seqArcNo, s32 index, s32 fadeSteps) {
    s32 i;
    struct NNSSndSeqPlayer *seq;

    seq = sSeqPlayer;
    for (i = 0; i < 0x10; i++) {
        if (seq->mStatus != 0 && seq->mSeqType == SOUND_SEQ_TYPE_ARCHIVE && seq->mSeqNo == seqArcNo &&
            seq->mSeqArcIndex == index) {
            NNSi_SndPlayerStopSeq(seq, fadeSteps);
        }
        seq++;
    }
}
