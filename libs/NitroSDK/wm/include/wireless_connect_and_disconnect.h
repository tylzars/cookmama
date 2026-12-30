#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

struct StartConnectExTail;
struct StartConnectExHead;

struct StartConnectExTail {
    /* 00 */ u8 mSsid[0x18];
    /* 18 */ s32 mPowerSave;
    /* 1c */ u8 pad_1c[0x2];
    /* 1e */ u16 mAuthMode;
    /* 20 */ s32 pad_20[1];
};

struct StartConnectExHead {
    /* 0 */ u16 mApiid;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 *mPInfo;
};

s32 WM_Disconnect(WirelessMessageCallback callback, u32 aid);
s32 WM_StartConnectEx(WirelessMessageCallback callback, u16 *pInfo, void *ssid, s32 powerSave, u16 authMode);
