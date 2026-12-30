#pragma once

#include "sound_command_queue.h"
#include "types.h"

u32 SNDi_GetFinishedCommandTag(void);
u32 SND_GetPlayerStatus(void);

extern SNDSharedWork *SNDi_SharedWork;
