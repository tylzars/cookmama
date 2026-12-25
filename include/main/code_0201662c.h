#pragma once

#include "types.h"

struct WirelessWork;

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
