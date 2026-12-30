#pragma once

#include "sound_system_init_and_update.h"

// Maximum volume of a player or sequence.
#define SOUND_PLAYER_VOLUME_MAX 0x7f

#define SOUND_SEQ_TYPE_ARCHIVE 2

void NNSi_SndPlayerInit(void);
void NNS_SndPlayerSetSeqArcNo(NNSSndSeqPlayer **handle, int archive, int index);
void NNS_SndPlayerSetSeqNo(NNSSndSeqPlayer **handle, int number);
