#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef struct Unk0200f740 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a[2];
} Unk0200f740;

s32 WM_MeasureChannel(void (*a)(void *), s32 b, s32 c, s32 d, u16 e);
int WM_SetLifeTime(WirelessMessageCallback callback, u32 tableNumber, u32 camLifeTime, u32 frameLifeTime,
                   u16 mpLifeTime);
int WM_SetBeaconIndication(WirelessMessageCallback callback, u16 flag);
s32 WM_SetGameInfo(void (*callback)(void *), void *userGameInfo, u32 userGameInfoSize, u32 ggid, u16 tgid, u8 attr);
