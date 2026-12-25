#pragma once

#include "types.h"
#include "sound_command_requests.h"

BOOL SND_IsFinishedCommandTag(u32 tag);
s32 SND_GetCurrentCommandTag(void);
void SND_WaitForCommandProc(u32 tag);
BOOL SND_FlushCommand(u32 flags);
void SND_PushCommand(SNDCommand *command);
