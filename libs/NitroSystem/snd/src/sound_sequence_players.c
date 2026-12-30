#include "sound_sequence_players.h"
#include "sound_fader_init_and_set.h"
#include "sequence_number_and_player_setup.h"

// Resets the state of seq for a new sequence and starts its fader at full volume.
void InitPlayer(NNSSndSeqPlayer *seq) {
    seq->mPauseFlag = 0;
    seq->mStartFlag = 0;
    seq->mPrepareFlag = 0;
    seq->mSeqType = SOUND_SEQ_TYPE_NONE;
    seq->mVolume = 0;
    seq->mInitVolume = SOUND_PLAYER_VOLUME_MAX;
    seq->mExtVolume = SOUND_PLAYER_VOLUME_MAX;
    NNSi_SndFaderInit(&seq->mFader);
    NNSi_SndFaderSet(&seq->mFader, 0x7f00, 1);
}
