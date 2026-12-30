#pragma once

#include "types.h"

// SNDCommand.mId of the command that hands over the shared work.
#define SOUND_COMMAND_ID_PASS_WORK_POINTER 0x1d

// A sound command: mNext, its id mId and four arguments mArg; the free list, the list waiting to be sent and the sent
// lists are chained through mNext.
typedef struct SNDCommand {
    /* 00 */ struct SNDCommand *mNext;
    /* 04 */ u32 mId;
    /* 08 */ u32 mArg[4];
} SNDCommand;

void PushCommand_impl(u32 id, u32 firstArg, u32 secondArg, u32 thirdArg, u32 fourthArg);
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size);
void SND_SetOutputSelector(int left, int right, int channel1, int channel3);
