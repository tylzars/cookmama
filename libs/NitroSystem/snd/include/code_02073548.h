#pragma once

#include "types.h"
#include "code_020730bc.h"

NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq);
void NNSi_SndPlayerPause(struct NNSSndSeqPlayer *a0, s32 a1);
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
