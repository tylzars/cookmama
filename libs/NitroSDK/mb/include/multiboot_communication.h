#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"
#include "code_0200e04c.h"

#define MULTIBOOT_PARENT_SEND_DATA_SIZE 0x100
#define MULTIBOOT_MAX_CHILDREN 0xf
#define MULTIBOOT_BEACON_PERIOD_BASE 0xc8
#define MULTIBOOT_SCAN_DEFAULT_MAX_CHANNEL_TIME 0xc8
#define MULTIBOOT_BEACON_GAME_INFO_LENGTH 0x10

// One scan result of the multiboot parent list; mMessage holds the received message.
typedef struct ScanEntry {
    /* 000 */ u8 mUnk_000[0xc0];
    /* 0c0 */ WirelessMessage mMessage;
    /* 178 */ u8 mUnk_178[8];
} ScanEntry;

typedef struct MBiParam {
    /* 000 */ u8 mUnk_000[8];
    /* 008 */ u32 mGgid;
    /* 00c */ u16 mTgid;
    /* 00e */ u16 mEntryFlag;
    /* 010 */ u16 mMaxChildren;
    /* 012 */ u16 mMultiBootFlag;
    /* 014 */ u16 mKsFlag;
    /* 016 */ u16 mCsFlag;
    /* 018 */ u16 mBeaconPeriod;
    /* 01a */ u8 mUnk_01a[0x32 - 0x1a];
    /* 032 */ u16 mChannel;
    /* 034 */ u16 mParentMaxSize;
    /* 036 */ u16 mChildMaxSize;
    /* 038 */ u8 mReserved[8];
    /* 040 */ u8 mSendBuffer[0x400];
    /* 440 */ u8 mScanBuffer[0xc0];
    /* 500 */ u16 mSendDataSize;
    /* 502 */ u16 mReceiveDataSize;
    /* 504 */ void *mReceiveBuffer;
    /* 508 */ WirelessMessageCallback mCommandCallback;
    /* 50c */ u8 mDataQueued;
    /* 50d */ u8 mMbIsStarted;
    /* 50e */ u8 mReserved0[0x518 - 0x50e];
    /* 518 */ u16 mSendBufferSize;
    /* 51a */ u16 mReceiveBufferSize;
    /* 51c */ void (*mCallback)(s32, WirelessMessage *);
    /* 520 */ WMBssDesc *mPInfo;
    /* 524 */ u16 mMode;
    /* 526 */ u16 mResetting;
    /* 528 */ u16 mMPStarted;
    /* 52a */ u16 mConnectedAids;
    /* 52c */ u16 mContSend;
    /* 52e */ u8 mReserved1[2];
    /* 530 */ u16 mUname[4];
    /* 538 */ u16 mGname[16];
    /* 558 */ u8 mUnk_558[0x5e0 - 0x558];
    /* 5e0 */ u16 mScanEntryCount;
    /* 5e2 */ u16 mMyAid;
    /* 5e4 */ u32 mRepeatScan;
    /* 5e8 */ u32 mScanChannelFlag;
    /* 5ec */ u32 mLastScanEntry;
    /* 5f0 */ u8 mReserved8[0x10];
    /* 600 */ ScanEntry mScanEntries[16];
} MBiParam;

// Event codes sent to MBi_CommParentCallback through mCallback; the callback ignores every other code it is given.
enum {
    MULTIBOOT_PARENT_EVENT_CHILD_CONNECTED = 0,
    MULTIBOOT_PARENT_EVENT_CHILD_DISCONNECTED = 1,
    MULTIBOOT_PARENT_EVENT_MP_DATA_RECEIVED = 3,
    MULTIBOOT_PARENT_EVENT_ENDED = 0x11,
    MULTIBOOT_PARENT_EVENT_PARENT_STARTED = 0x15,
    MULTIBOOT_PARENT_EVENT_MP_SEND_READY = 0x19,
    MULTIBOOT_PARENT_EVENT_BEACON_INDICATION = 0x1c,
    MULTIBOOT_PARENT_EVENT_CALL_ERROR = 0xff,
    MULTIBOOT_PARENT_EVENT_REQUEST_FAILED = 0x100,
};

void MBi_CheckWmErrcode(u16 command, s32 resultCode);
u32 MBi_IsStarted(void);
