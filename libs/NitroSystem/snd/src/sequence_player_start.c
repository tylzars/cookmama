#include "sequence_prepare_and_start_commands.h"
#include "sequence_player_start.h"
#include "sound_player_channel_and_data_commands.h"
#include "sound_command_queue.h"
#include "sound_sequence_players.h"

// Prepares the sequence at offset of data on the sequence player, restricts its tracks to the channels
// of the player when it has any, and marks it as playing.
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, const void *data, u32 offset, SNDBankData *bank) {
    NNSSndPlayer *playerSlot = seq->mPlayer;

    SND_PrepareSeq(seq->mPlayerNo, data, offset, bank);
    if (playerSlot->mAllocChBitFlag != 0) {
        SND_SetTrackAllocatableChannel(seq->mPlayerNo, 0xffff, playerSlot->mAllocChBitFlag);
    }
    InitPlayer(seq);
    seq->mCommandTag = SND_GetCurrentCommandTag();
    seq->mPrepareFlag = 1;
    seq->mStatus = SEQ_PLAYER_ACTIVE;
}
