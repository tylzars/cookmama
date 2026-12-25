#include "code_0200f518.h"
#include "code_0200f4ac.h"

void func_020069d8(u32 data, void *destp, u32 size);
s32 StartMpFromParameterBlock(void (*messageHandler)(void *), void *recvBuf, s32 recvBufSize, u32 sendBuf, u16 sendBufSize, Unk0200f518 *parameterBlock);

s32 WM_StartMPEx(void (*callback)(void *), void *recvBuf, s32 recvBufSize, u32 sendBuf, u16 sendBufSize, u16 mpFreq,
                 u16 defaultRetryCount, s32 minPollBmpMode, s32 singlePacketMode, s32 fixFreqMode,
                 s32 ignoreFatalError) {
    Unk0200f518 parameterBlock;
    func_020069d8(0, &parameterBlock, 28);
    parameterBlock.mUnk_00 = 0x1e03;
    parameterBlock.mUnk_04 = mpFreq;
    parameterBlock.mUnk_16 = defaultRetryCount;
    parameterBlock.mUnk_18 = minPollBmpMode;
    parameterBlock.mUnk_06 = mpFreq;
    parameterBlock.mUnk_19 = singlePacketMode;
    parameterBlock.mUnk_1a = ignoreFatalError;
    if (fixFreqMode != 0) {
        parameterBlock.mUnk_00 |= 4;
        parameterBlock.mUnk_08 = mpFreq;
    }
    return StartMpFromParameterBlock(callback, recvBuf, recvBufSize, sendBuf, (u32) sendBufSize, &parameterBlock);
}
