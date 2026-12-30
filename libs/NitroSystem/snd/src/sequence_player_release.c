#include "sequence_player_release.h"
#include "sound_system_init_and_update.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"

void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seq) {
    ShutdownPlayer(seq);
}
