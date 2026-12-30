#pragma once

#include "types.h"

void SND_InvalidateWaveData(const void *start, const void *end);
void SND_InvalidateBankData(const void *start, const void *end);
void SND_InvalidateSeqData(const void *start, const void *end);
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift);
void SND_UnlockChannel(u32 chBitMask, u32 flags);
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask);
void SND_SetPlayerChannelPriority(int playerNo, int prio);
void SND_SetPlayerVolume(int playerNo, int volume);
void SND_SetPlayerTempoRatio(int playerNo, int ratio);
void SND_PauseSeq(u32 playerNo, u32 pause);
