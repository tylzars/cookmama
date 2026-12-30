#pragma once

#include "types.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "sound_system_init_and_update.h"
#include "sound_archive_player_setup_and_start.h"

struct StreamThread;

// A thread of the stream player: the mutex locked while a player is stopped and the thread's load commands.
struct StreamThread {
    /* 000 */ u8 pad_00[0x4c8];
    /* 4c8 */ OSMutex mMutex;
    /* 4e0 */ NNSFndList mCommandList;
};

extern struct StreamThread *sPrepareThread;
extern struct StreamThread sStrmThread;
extern NNSSndStrmPlayer sStrmPlayer[4];
extern const s16 gVolumeDecibelTable[];

void FreeChannel(NNSSndStrmPlayer *player);
void ReleaseStreamPlayer(NNSSndStrmPlayer *player);
void ForceStopStream(NNSSndStrmPlayer *player);
void FreePlayer(NNSSndStrmPlayer *player);
void NNSi_SndArcStrmMain(void);
void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);
