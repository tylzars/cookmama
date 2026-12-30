#include "player_channel_priority_and_tempo.h"
#include "sound_player_channel_and_data_commands.h"
#include "sound_system_init_and_update.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"

void NNS_SndPlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority) {
    NNSSndSeqPlayer *seq;

    seq = *handle;
    if (!seq) {
        return;
    }
    SND_SetPlayerChannelPriority(seq->mPlayerNo, priority);
}

void NNS_SndPlayerSetTempoRatio(NNSSndSeqPlayer **handle, s32 ratio) {
    NNSSndSeqPlayer *seq;

    seq = *handle;
    if (!seq) {
        return;
    }
    SND_SetPlayerTempoRatio(seq->mPlayerNo, ratio);
}
