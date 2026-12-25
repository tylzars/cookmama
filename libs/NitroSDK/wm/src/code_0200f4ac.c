#include "code_0200f4ac.h"
#include "code_0200f5bc.h"

void func_020069d8(u32 data, void *destp, u32 size);

s32 StartMpWithDefaultOptions(WirelessMessageCallback messageHandler, void *recvBuf, u16 recvBufSize, u32 sendBuf,
                              u16 sendBufSize, u16 mpFreq) {
    Unk0200f518 parameterBlock;

    func_020069d8(0, &parameterBlock, 28);
    parameterBlock.mUnk_00 = 3;
    parameterBlock.mUnk_04 = mpFreq;
    parameterBlock.mUnk_06 = mpFreq;
    return StartMpFromParameterBlock(messageHandler, recvBuf, recvBufSize, sendBuf, sendBufSize, &parameterBlock);
}
