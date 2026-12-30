#include "sound_sleep.h"
#include "types.h"
#include "sound_capture_effect.h"

BOOL SND_FlushCommand(u32 flags);
s32 SND_GetCurrentCommandTag(void);
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_WaitForCommandProc(u32 tag);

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
void EndSleep(void) {
    NNSi_SndCaptureEndSleep();
}
