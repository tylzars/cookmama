#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef struct ScanParam {
    /* 00 */ u8 *mScanBuf;
    /* 04 */ u16 mChannel;
    /* 06 */ u16 mMaxChannelTime;
    /* 08 */ u8 mBssid0;
    /* 09 */ u8 mBssid1;
    /* 0a */ u8 mBssid2;
    /* 0b */ u8 mBssid3;
    /* 0c */ u8 mBssid4;
    /* 0d */ u8 mBssid5;
    /* 0e */ u8 mReserved[18];
} ScanParam;

typedef struct StartScanRequest {
    /* 00 */ u16 mApiid;
    /* 02 */ u16 mChannel;
    /* 04 */ u8 *mScanBuf;
    /* 08 */ u16 mMaxChannelTime;
    /* 0a */ u8 mBssid[6];
} StartScanRequest;

s32 WM_StartScan(WirelessMessageCallback callback, ScanParam *param);
