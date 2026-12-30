#include "sound_master_volume_command.h"
#include "sound_command_requests.h"

// Sets the master volume.
void SND_SetMasterVolume(int volume) {
    PushCommand_impl(0x17, volume, 0, 0, 0);
}
