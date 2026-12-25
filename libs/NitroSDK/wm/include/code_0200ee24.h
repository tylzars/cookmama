#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef struct ScanParam {
    /* 00 */ u8 *mScanBuf;
    /* 04 */ u16 mChannel;
    /* 06 */ u16 mMaxChannelTime;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mReserved[18];
} ScanParam;

typedef struct Unk0200ee24 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a[6];
} Unk0200ee24;

s32 WM_StartScan(WirelessMessageCallback a, ScanParam *b);
