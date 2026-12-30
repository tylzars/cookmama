#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef struct MeasureChannelRequest {
    /* 00 */ u16 mApiid;
    /* 02 */ u16 mCcaMode;
    /* 04 */ u16 mEdThreshold;
    /* 06 */ u16 mChannel;
    /* 08 */ u16 mMeasureTime;
    /* 0a */ u8 mUnk_0a[2];
} MeasureChannelRequest;

s32 WM_MeasureChannel(WirelessMessageCallback callback, s32 ccaMode, s32 edThreshold, s32 channel, u16 measureTime);
int WM_SetLifeTime(WirelessMessageCallback callback, u32 tableNumber, u32 camLifeTime, u32 frameLifeTime,
                   u16 mpLifeTime);
int WM_SetBeaconIndication(WirelessMessageCallback callback, u16 flag);
s32 WM_SetGameInfo(WirelessMessageCallback callback, void *userGameInfo, u32 userGameInfoSize, u32 ggid, u16 tgid,
                   u8 attr);
