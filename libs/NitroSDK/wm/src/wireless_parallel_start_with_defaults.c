#include "wireless_parallel_start_with_defaults.h"
#include "wireless_parallel_start_request.h"
#include "frame_heap_alloc_and_archive_files.h"

s32 StartMpWithDefaultOptions(WirelessMessageCallback messageHandler, void *recvBuf, u16 recvBufSize, void *sendBuf,
                              u16 sendBufSize, u16 mpFreq) {
    MpParameterBlock parameterBlock;

    MIi_CpuClear32(0, &parameterBlock, 28);
    parameterBlock.mFlags = MP_PARAM_SET_FREQUENCIES;
    parameterBlock.mMpFreq = mpFreq;
    parameterBlock.mMpFreqSecond = mpFreq;
    return StartMpFromParameterBlock(messageHandler, recvBuf, recvBufSize, sendBuf, sendBufSize, &parameterBlock);
}
