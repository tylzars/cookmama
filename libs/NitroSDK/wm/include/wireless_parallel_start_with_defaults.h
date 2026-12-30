#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

// Bits of MpParameterBlock.mFlags: which of its members are filled in.
#define MP_PARAM_SET_FREQUENCIES 0x3
#define MP_PARAM_SET_FIXED_FREQUENCY 0x4
#define MP_PARAM_SET_OPTIONS 0x1e00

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
