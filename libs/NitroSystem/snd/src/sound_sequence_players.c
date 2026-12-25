#include "sound_sequence_players.h"
#include "code_02075e94.h"
#include "code_020738e4.h"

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
