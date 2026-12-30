#include "wireless_parallel_start_request.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_parallel_receive_data.h"
#include "wireless_link_control.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void MIi_CpuClear32(u32 data, void *destp, u32 size);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

s32 StartMpFromParameterBlock(WirelessMessageCallback callback, void *recvBuf, s32 recvBufSize, u32 sendBuf,
                              u16 sendBufSize, MpParameterBlock *parameterBlock) {
    WMArm9Buf *work;
    WMStatus *status;
    MpStartRequest request;
    s32 result;

    work = WMi_GetSystemWork();
    status = work->mStatusArea;
    result = WMi_CheckStateEx(2, 7, 8);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->mOwnMemberIndex, 2);
    DC_InvalidateRange(&status->mPwrMgtMode, 2);
    if (status->mOwnMemberIndex != 0) {
        if (status->mPwrMgtMode != 1) {
            return 3;
        }
    }
    DC_InvalidateRange(&status->mMpFlag, 4);
    if (status->mMpFlag == 1) {
        return 3;
    }
    if ((recvBufSize & 0x3f) != 0) {
        return 6;
    }
    if ((sendBufSize & 0x1f) != 0) {
        return 6;
    }
    DC_InvalidateRange(&status->mSkipSizeCheck, 2);
    if (status->mSkipSizeCheck == 0) {
        if (recvBufSize < WM_GetMPReceiveBufferSize()) {
            return 6;
        }
        if (sendBufSize < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }
    WMi_SetCallbackTable(14, callback);
    MIi_CpuClear32(0, &request, 0x30);
    request.mRequestId = 14;
    request.mRecvBuf = recvBuf;
    request.mRecvBufHalfSize = (u32) recvBufSize >> 1;
    request.mSendBuf = sendBuf;
    request.mSendBufSize = sendBufSize;
    MIi_CpuCopy32(parameterBlock, &request.mParameterBlock, 28);
    result = WMi_SendCommandDirect(&request, 0x30);
    if (result == 0) {
        result = 2;
    }
    return result;
}
