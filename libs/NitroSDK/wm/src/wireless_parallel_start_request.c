#include "wireless_parallel_start_request.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_parallel_receive_data.h"
#include "wireless_mp_send_buffer_size.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "frame_heap_head_and_tail_alloc.h"
#include "vram_load_2d_graphics.h"
#include "wireless_scan_end.h"

s32 StartMpFromParameterBlock(WirelessMessageCallback callback, void *recvBuf, s32 recvBufSize, void *sendBuf,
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
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_BEGIN_EXCHANGE, callback);
    MIi_CpuClear32(0, &request, 0x30);
    request.mRequestId = WIRELESS_REQUEST_ID_BEGIN_EXCHANGE;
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
