#include "code_02073b60.h"
#include "code_020730bc.h"
#include "code_02073548.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"

void NNS_SndPlayerStopSeq(struct NNSSndSeqPlayer **handle, s32 fadeSteps) {
    NNSi_SndPlayerStopSeq(*handle, fadeSteps);
}
