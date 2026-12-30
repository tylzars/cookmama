#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"
#include "sound_archive_item_loading.h"
#include "sound_archive_player_setup_and_start.h"

// Pointer to the T that starts offset bytes after base.
#define PTR_AT(T, base, offset) ((T *) ((offset) + (u8 *) (base)))

NNSSndSeqArcSeqInfo *NNSi_SndSeqArcGetSeqInfo(NNSSndSeqArc *archive, s32 entry);
u32 NNSi_SndFaderIsFinished(NNSSndFader *fade);
void NNSi_SndFaderUpdate(NNSSndFader *fade);
