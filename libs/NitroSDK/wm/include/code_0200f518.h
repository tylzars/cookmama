#pragma once

#include "types.h"

s32 WM_StartMPEx(void (*callback)(void *), void *recvBuf, s32 recvBufSize, u32 sendBuf, u16 sendBufSize, u16 mpFreq,
                 u16 defaultRetryCount, s32 minPollBmpMode, s32 singlePacketMode, s32 fixFreqMode,
                 s32 ignoreFatalError);
