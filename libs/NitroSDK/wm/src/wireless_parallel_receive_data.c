#include "wireless_parallel_receive_data.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_link_level.h"
#include "multiboot_parent_events_and_receive.h"

s32 WM_GetMPReceiveBufferSize(void) {
    WMArm9Buf *work;
    WMStatus *status;
    WMStatus *memberStatus;
    s32 isHost;
    WMStatus *sizeStatus;
    s32 maxRecvSize;

    work = WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    status = work->mStatusArea;
    if (status->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&status->mOwnMemberIndex, 2);
    memberStatus = work->mStatusArea;
    if (memberStatus->mOwnMemberIndex == 0) {
        isHost = 1;
    } else {
        isHost = 0;
    }
    DC_InvalidateRange(&memberStatus->mMpMaxRecvSize, 2);
    sizeStatus = work->mStatusArea;
    maxRecvSize = sizeStatus->mMpMaxRecvSize;
    if (isHost != 1) {
        return ((maxRecvSize + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&sizeStatus->mMaxEntry, 2);
    return ((maxRecvSize + 0xc) * work->mStatusArea->mMaxEntry + 0x29 & ~0x1f) << 1;
}

WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid) {
    WMArm9Buf *work;
    s32 recordIndex;
    WMMpRecvData *records[16];
    WMMpRecvHeader *headerView;
    headerView = header;

    work = WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) {
        return NULL;
    }
    if (aid < 1 || aid > 0xf) {
        return NULL;
    }
    DC_InvalidateRange(&work->mStatusArea->mConnectedChildren, 2);
    if ((work->mStatusArea->mConnectedChildren & (1 << aid)) == 0) {
        return NULL;
    }
    if (headerView->mCount == 0) {
        return NULL;
    }
    records[0] = &headerView->mData;
    recordIndex = 0;
    do {
        if (aid == records[recordIndex]->mAid) {
            return records[recordIndex];
        }
        recordIndex++;
        records[recordIndex] = (WMMpRecvData *) ((u32) records[recordIndex - 1] + headerView->mLength);
    } while (recordIndex < headerView->mCount);
    return NULL;
}
