#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_parallel_start_with_defaults.h"

typedef struct MpStartRequest {
    /* 00 */ u16 mRequestId;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ void *mRecvBuf;
    /* 08 */ u32 mRecvBufHalfSize;
    /* 0c */ void *mSendBuf;
    /* 10 */ u32 mSendBufSize;
    /* 14 */ MpParameterBlock mParameterBlock;
} MpStartRequest;

s32 StartMpFromParameterBlock(WirelessMessageCallback callback, void *recvBuf, s32 recvBufSize, void *sendBuf,
                              u16 sendBufSize, MpParameterBlock *parameterBlock);
