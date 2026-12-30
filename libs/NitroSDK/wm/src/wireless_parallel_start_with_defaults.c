#include "wireless_parallel_start_with_defaults.h"
#include "wireless_parallel_start_request.h"

void MIi_CpuClear32(u32 data, void *destp, u32 size);

s32 StartMpWithDefaultOptions(WirelessMessageCallback messageHandler, void *recvBuf, u16 recvBufSize, u32 sendBuf,
                              u16 sendBufSize, u16 mpFreq) {
    MpParameterBlock parameterBlock;

    MIi_CpuClear32(0, &parameterBlock, 28);
    parameterBlock.mFlags = 3;
    parameterBlock.mMpFreq = mpFreq;
    parameterBlock.mMpFreqSecond = mpFreq;
    return StartMpFromParameterBlock(messageHandler, recvBuf, recvBufSize, sendBuf, sendBufSize, &parameterBlock);
}
