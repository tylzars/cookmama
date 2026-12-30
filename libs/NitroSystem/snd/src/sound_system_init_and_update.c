#include "sound_system_init_and_update.h"
#include "power_management_commands.h"
#include "sound_command_requests.h"

s8 sCurDriverInfo;
u32 sNnsSndInitialized;
u32 sDriverInfoFirstFlag;
PMSleepCallbackInfo sPostSleepCallback;
PMSleepCallbackInfo sPreSleepCallback;

void EndSleep(void);
void InitCaptureState(void);
void SND_Init(void);
void NNSi_SndPlayerInit(void);
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info);
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info);
void BeginSleep(void *arg);
const SNDCommand *SND_RecvCommandReply(u32 flags);
BOOL SND_FlushCommand(u32 flags);
void NNSi_SndPlayerMain(void);
void NNSi_SndCaptureMain(void);
void NNSi_SndArcStrmMain(void);

// Sets up the sound driver, the sleep callbacks and the resource, capture and player state once.
void NNS_SndInit(void) {
    if (sNnsSndInitialized != 0) {
        return;
    }
    sNnsSndInitialized = TRUE;
    SND_Init();
    sPreSleepCallback.mCallback = BeginSleep;
    sPreSleepCallback.mArg = NULL;
    sPostSleepCallback.mCallback = (PMSleepCallback) EndSleep;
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
