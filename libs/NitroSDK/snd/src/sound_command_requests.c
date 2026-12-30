#include "sound_command_requests.h"

void SND_PushCommand(SNDCommand *command);
SNDCommand *SND_AllocCommand(u32 flags);

// Sets the output of the left and right mixer and of channels 1 and 3.
void SND_SetOutputSelector(int left, int right, int channel1, int channel3) {
    PushCommand_impl(0x19, left, right, channel1, channel3);
}

// Sets a size-byte value at offset of the player record.
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size) {
    PushCommand_impl(6, playerNo, offset, data, size);
}

// Takes a command record, fills in the id and four arguments and queues it.
void PushCommand_impl(u32 id, u32 firstArg, u32 secondArg, u32 thirdArg, u32 fourthArg) {
    SNDCommand *command;

    command = SND_AllocCommand(1);
    if (command == NULL) {
        return;
    }
    command->mId = id;
    command->mArg[0] = firstArg;
    command->mArg[1] = secondArg;
    command->mArg[2] = thirdArg;
    command->mArg[3] = fourthArg;
    SND_PushCommand(command);
}
