#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef struct MpParameterBlock {
    /* 00 */ u32 mFlags;
    /* 04 */ u16 mMpFreq;
    /* 06 */ u16 mMpFreqSecond;
    /* 08 */ u16 mFixedFreq;
    /* 0a */ u8 mUnk_0a[0xc];
    /* 16 */ u16 mDefaultRetryCount;
    /* 18 */ u8 mMinPollBmpMode;
    /* 19 */ u8 mSinglePacketMode;
    /* 1a */ u8 mIgnoreFatalError;
    /* 1b */ u8 mUnk_1b;
} MpParameterBlock;

s32 StartMpWithDefaultOptions(WirelessMessageCallback messageHandler, void *recvBuf, u16 recvBufSize, void *sendBuf,
                              u16 sendBufSize, u16 mpFreq);
