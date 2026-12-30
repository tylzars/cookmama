#include "sequence_stop_command.h"
#include "sound_command_requests.h"
#include "types.h"

// Stops the sequence on the player.
void SND_StopSeq(int playerNo) {
    PushCommand_impl(1, playerNo, 0, 0, 0);
}
