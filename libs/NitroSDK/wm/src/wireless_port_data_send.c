#include "wireless_port_data_send.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_link_level.h"

s32 WM_SetMPDataToPortEx(void (*callback)(void *), void *arg, void *sendData, s32 sendDataSize, u16 destBitmap,
                         u16 port, u16 prio) {
    s32 limit;
    s32 result;
    s32 headerSize;
    s32 checkResult;
    s32 children;
    s32 parent;
    WMStatus *status;

    children = 1;
    status = WMi_GetSystemWork()->mStatusArea;
    checkResult = WMi_CheckStateEx(2, 9, 0xa);
    if (checkResult != 0) {
        return checkResult;
    }
    DC_InvalidateRange(&status->mMpMaxSendSize, 2);
    limit = status->mMpMaxSendSize;
    DC_InvalidateRange(&status->mOwnMemberIndex, 2);
    parent = status->mOwnMemberIndex == 0;
    if (parent == 1) {
        DC_InvalidateRange(&status->mConnectedChildren, 2);
        children = status->mConnectedChildren;
        DC_InvalidateRange(&status->mMpReadyBitmap, 2);
    }
    if (sendData == NULL) {
        return 6;
    }
    if (children == 0) {
        return 7;
    }
    DC_InvalidateRange(&status->mMpSendBuf, 2);
    if (sendData == status->mMpSendBuf) {
        return 6;
    }
    headerSize = parent != 0 ? 4 : 2;
    if (sendDataSize + headerSize > limit) {
        return 6;
    }
    if (sendDataSize == 0) {
        return 6;
    }
    DC_StoreRange(sendData, sendDataSize);
    result =
        WMi_SendCommand(0xf, 7, (s32) sendData, sendDataSize, destBitmap, port, prio, ((s32) callback), ((s32) arg));
    if (result == 0) {
        result = 2;
    }
    return result;
}
