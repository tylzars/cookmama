#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"

NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq);
void NNSi_SndPlayerPause(struct NNSSndSeqPlayer *seq, s32 pauseFlag);
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
