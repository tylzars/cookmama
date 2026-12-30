#include "sound_player_channel_and_data_commands.h"
#include "sound_command_queue.h"
#include "sound_sleep.h"
#include "types.h"
#include "sound_capture_effect.h"

// Sleep callback: stops the capture and the sound timers and waits for the sound commands to finish.
void BeginSleep(void *arg) {
    u32 tag;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

// Sleep callback: starts the capture again.
void EndSleep(void *arg) {
    NNSi_SndCaptureEndSleep();
}
