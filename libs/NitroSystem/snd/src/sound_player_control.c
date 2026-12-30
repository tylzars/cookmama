#include "sound_player_control.h"
#include "sound_system_init_and_update.h"

extern NNSSndPlayer sPlayer[32];

u16 NNS_SndPlayerCountPlayingSeqByPlayerNo(s32 playerNo) {
    return sPlayer[playerNo].mPlayerList.mCount;
}
