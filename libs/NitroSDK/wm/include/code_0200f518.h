#pragma once

#include "types.h"
#include "code_0200e04c.h"

s32 WM_StartMPEx(WirelessMessageCallback callback, void *recvBuf, s32 recvBufSize, u32 sendBuf, u16 sendBufSize,
                 u16 mpFreq, u16 defaultRetryCount, s32 minPollBmpMode, s32 singlePacketMode, s32 fixFreqMode,
                 s32 ignoreFatalError);
