#include "sequence_number_and_player_setup.h"
#include "sound_player_sequence_count.h"
#include "sound_system_init_and_update.h"

u16 NNS_SndPlayerCountPlayingSeqByPlayerNo(s32 playerNo) {
    return sPlayer[playerNo].mPlayerList.mCount;
}
