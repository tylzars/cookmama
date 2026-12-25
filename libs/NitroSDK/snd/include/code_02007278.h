#pragma once

#include "types.h"
#include "sound_command_requests.h"

extern SNDCommand *sFreeList;
extern SNDCommand *sReserveList;

s32 SND_CountReservedCommand(void);
s32 SND_CountFreeCommand(void);
