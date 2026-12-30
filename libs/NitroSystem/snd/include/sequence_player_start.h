#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"
#include "wave_loading_and_sound_heap_creation.h"

void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seq, const void *data, u32 offset, SNDBankData *bank);
