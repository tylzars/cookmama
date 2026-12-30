#include "sound_system_init_and_update.h"

u32 sChannelLock;
u32 sCaptureLock;
u32 sAlarmLock;

void SND_UnlockChannel(u32 chBitMask, u32 flags);

// Unlocks the channels in channels.
void NNS_SndUnlockChannel(u32 channels) {
    if (channels == 0) {
        return;
    }
    SND_UnlockChannel(channels, 0);
    sChannelLock &= ~channels;
}

void NNS_SndUnlockCapture(u32 captures) {
    sCaptureLock &= ~captures;
}

void NNS_SndFreeAlarm(s32 alarm) {
    sAlarmLock &= ~(1 << alarm);
}

void NNSi_SndInitResourceMgr(void) {
    sChannelLock = 0;
    sCaptureLock = 0;
    sAlarmLock = 0;
}
