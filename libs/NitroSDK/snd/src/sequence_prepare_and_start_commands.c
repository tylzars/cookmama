#include "sequence_prepare_and_start_commands.h"
#include "sound_command_requests.h"

// Loads a sequence into the player without starting it.
void SND_PrepareSeq(int playerNo, const void *base, u32 offset, const void *bank) {
    PushCommand_impl(2, playerNo, (u32) base, offset, (u32) bank);
}

// Starts the sequence that SND_PrepareSeq loaded into the player.
void SND_StartPreparedSeq(int playerNo) {
    PushCommand_impl(3, playerNo, 0, 0, 0);
}
