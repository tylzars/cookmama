#pragma once

#include "types.h"

struct NNSSndSeqPlayer;

void NNS_SndHandleInit(struct NNSSndSeqPlayer **handle);
void NNS_SndPlayerPause(struct NNSSndSeqPlayer **handle, s32 pauseFlag);
