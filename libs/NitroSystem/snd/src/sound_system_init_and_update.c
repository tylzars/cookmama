#include "sound_command_queue.h"
#include "sound_sleep.h"
#include "sound_system_init_and_update.h"
#include "sequence_player_update.h"
#include "sequence_number_and_player_setup.h"
#include "sound_capture_effect.h"
#include "sound_archive_stream_player.h"
#include "power_management_commands.h"
#include "sound_command_requests.h"
#include "sound_lock_init_and_command_channel.h"

s8 sCurDriverInfo;
u32 sNnsSndInitialized;
u32 sDriverInfoFirstFlag;
PMSleepCallbackInfo sPostSleepCallback;
PMSleepCallbackInfo sPreSleepCallback;

// Sets up the sound driver, the sleep callbacks and the resource, capture and player state once.
void NNS_SndInit(void) {
    if (sNnsSndInitialized != 0) {
        return;
    }
    sNnsSndInitialized = TRUE;
    SND_Init();
    sPreSleepCallback.mCallback = BeginSleep;
    sPreSleepCallback.mArg = NULL;
    sPostSleepCallback.mCallback = EndSleep;
    sPostSleepCallback.mArg = NULL;
    PM_PrependPreSleepCallback(&sPreSleepCallback);
    PM_AppendPostSleepCallback(&sPostSleepCallback);
    NNSi_SndInitResourceMgr();
    InitCaptureState();
    NNSi_SndPlayerInit();
    sCurDriverInfo = -1;
    sDriverInfoFirstFlag = TRUE;
}

// Handles the driver replies, then runs the player and capture updates and sends the queued commands.
void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
