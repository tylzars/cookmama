#include "sound_player_channel_and_data_commands.h"

void PushCommand_impl(u32 id, u32 firstArg, u32 secondArg, u32 thirdArg, u32 fourthArg);
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size);
u32 SNDi_IncAlarmId(u32 alarmNo);

void SND_PauseSeq(u32 playerNo, u32 pause) {
    PushCommand_impl(4, playerNo, pause, 0, 0);
}

// Sets the tempo ratio of the player (a 2-byte value at offset 0x1a of its record).
void SND_SetPlayerTempoRatio(int playerNo, int ratio) {
    SNDi_SetPlayerParam(playerNo, 0x1a, ratio, 2);
}

// Sets the volume of the player (a 2-byte value at offset 6 of its record).
void SND_SetPlayerVolume(int playerNo, int volume) {
    SNDi_SetPlayerParam(playerNo, 6, volume, 2);
}

// Sets the channel priority of the player (a 1-byte value at offset 4 of its record).
void SND_SetPlayerChannelPriority(int playerNo, int prio) {
    SNDi_SetPlayerParam(playerNo, 4, prio, 1);
}

// Sets which channels the tracks in trackBitMask may use.
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask) {
    PushCommand_impl(9, playerNo, trackBitMask, chBitMask, 0);
}

// Starts the channels, captures and alarms in the three bit masks together.
void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags) {
    PushCommand_impl(0xc, chBitMask, capBitMask, alarmBitMask, flags);
}

// Counts up the id of each alarm in alarmBitMask, then stops the channels, captures and alarms in the three bit masks.
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags) {
    int alarmNo;
    u32 mask;

    mask = alarmBitMask;
    for (alarmNo = 0; alarmNo < 8 && mask != 0; alarmNo++, mask >>= 1) {
        if (mask & 1) {
            SNDi_IncAlarmId(alarmNo);
        }
    }
    PushCommand_impl(0xd, chBitMask, capBitMask, alarmBitMask, flags);
}

// Unlocks the channels in chBitMask.
void SND_UnlockChannel(u32 chBitMask, u32 flags) {
    PushCommand_impl(0x1b, chBitMask, flags, 0, 0);
}

// Sets the volume and data shift of the channels in chBitMask.
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift) {
    PushCommand_impl(0x14, chBitMask, volume, shift, 0);
}

// Tells the sound processor that the sequence data from start to end is gone.
void SND_InvalidateSeqData(const void *start, const void *end) {
    PushCommand_impl(0x1e, (u32) start, (u32) end, 0, 0);
}

// Tells the sound processor that the bank data from start to end is gone.
void SND_InvalidateBankData(const void *start, const void *end) {
    PushCommand_impl(0x1f, (u32) start, (u32) end, 0, 0);
}

// Tells the sound processor that the wave data from start to end is gone.
void SND_InvalidateWaveData(const void *start, const void *end) {
    PushCommand_impl(0x20, (u32) start, (u32) end, 0, 0);
}
