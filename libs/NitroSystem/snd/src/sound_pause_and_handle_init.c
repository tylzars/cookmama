#include "sound_pause_and_handle_init.h"
#include "sound_system_init_and_update.h"
#include "sequence_player_stop_pause_and_heap.h"

void NNS_SndPlayerPause(struct NNSSndSeqPlayer **handle, s32 pauseFlag) {
    NNSi_SndPlayerPause(*handle, pauseFlag);
}

void NNS_SndHandleInit(struct NNSSndSeqPlayer **handle) {
    *handle = NULL;
}
