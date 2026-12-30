#pragma once

#include "types.h"

struct WirelessWork;

// The game's group id on the air.
#define WIRELESS_GGID 0x218
// WirelessWork.mChosenParentIndex when no parent is picked.
#define WIRELESS_NO_PARENT 0xffff

// WirelessWork.mState
#define WIRELESS_SESSION_NONE 0
#define WIRELESS_SESSION_IDLE 1
#define WIRELESS_SESSION_CHANNEL_DECIDED 2
#define WIRELESS_SESSION_MULTIBOOT_INIT 3
#define WIRELESS_SESSION_ERROR 4
#define WIRELESS_SESSION_BUSY 5
#define WIRELESS_SESSION_SCANNING 6
#define WIRELESS_SESSION_STARTING 7
#define WIRELESS_SESSION_MULTIBOOT_ENTRY 9
#define WIRELESS_SESSION_MULTIBOOT_SENDING 0xa
#define WIRELESS_SESSION_MULTIBOOT_BOOTING 0xb
#define WIRELESS_SESSION_MULTIBOOT_BOOTED 0xc

// WirelessWork.mMode; once communication has started the state takes the mode's value.
#define WIRELESS_MODE_STOP 1
#define WIRELESS_MODE_ERROR 4
#define WIRELESS_MODE_MP_PARENT 0xd
#define WIRELESS_MODE_SCAN_CHILD 0xe
#define WIRELESS_MODE_DOWNLOAD_PARENT 0xf
#define WIRELESS_MODE_CONNECT_CHILD 0x10

struct WirelessWork {
    /* 00 */ s32 mState;
    /* 04 */ s32 mMode;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mAidBits;
    /* 0c */ s32 mMpStarted;
    /* 10 */ s32 mSendBufferSize;
    /* 14 */ s32 mReceiveBufferSize;
    /* 18 */ u16 mChosenParentIndex;
};

extern struct WirelessWork *gWireless;
extern u16 gAidDataSizes[];
extern void (*__sinit__[])(void);

void __call_static_initializers(void);
void ClearAidDataSize(s32 aid);
s32 GetWirelessLinkLevel(void);
