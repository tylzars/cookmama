#pragma once

#include "sound_system_init_and_update.h"

// Values of mSeqType: no sequence yet (0), a plain sequence number (1, still written as the literal 1) or one from the
// sequence archive (2).
#define SOUND_SEQ_TYPE_NONE 0

void InitPlayer(NNSSndSeqPlayer *seq);
