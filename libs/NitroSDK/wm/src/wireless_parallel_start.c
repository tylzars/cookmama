#include "wireless_parallel_start.h"
#include "wireless_parallel_start_with_defaults.h"
#include "wireless_parallel_start_request.h"
#include "frame_heap_alloc_and_archive_files.h"

s32 WM_StartMPEx(WirelessMessageCallback callback, void *recvBuf, s32 recvBufSize, void *sendBuf, u16 sendBufSize,
                 u16 mpFreq, u16 defaultRetryCount, s32 minPollBmpMode, s32 singlePacketMode, s32 fixFreqMode,
                 s32 ignoreFatalError) {
    MpParameterBlock parameterBlock;
    MIi_CpuClear32(0, &parameterBlock, 28);
    parameterBlock.mFlags = MP_PARAM_SET_FREQUENCIES | MP_PARAM_SET_OPTIONS;
    parameterBlock.mMpFreq = mpFreq;
    parameterBlock.mDefaultRetryCount = defaultRetryCount;
    parameterBlock.mMinPollBmpMode = minPollBmpMode;
    parameterBlock.mMpFreqSecond = mpFreq;
    parameterBlock.mSinglePacketMode = singlePacketMode;
    parameterBlock.mIgnoreFatalError = ignoreFatalError;
    if (fixFreqMode != 0) {
        parameterBlock.mFlags |= MP_PARAM_SET_FIXED_FREQUENCY;
        parameterBlock.mFixedFreq = mpFreq;
    }
    return StartMpFromParameterBlock(callback, recvBuf, recvBufSize, sendBuf, (u32) sendBufSize, &parameterBlock);
}
