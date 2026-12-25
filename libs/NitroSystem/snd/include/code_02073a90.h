#pragma once

#include "types.h"

struct NNSSndSeqPlayer;

void NNS_SndHandleInit(struct NNSSndSeqPlayer **handle);
void NNS_SndPlayerPause(struct NNSSndSeqPlayer **a0, s32 a1);
