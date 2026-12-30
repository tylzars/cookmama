#include "wireless_connect_and_disconnect.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "wireless_library_init_and_messaging.h"

s32 WM_StartConnectEx(WirelessMessageCallback callback, u16 *pInfo, void *ssid, s32 powerSave, u16 authMode) {
    s32 checkResult;
    WMArm9Buf *work;
    s32 result;
    struct StartConnectExHead request;
    struct StartConnectExTail requestTail;

    checkResult = WMi_CheckStateEx(1, 2);
    if (checkResult != 0) {
        return checkResult;
    }
    if (!pInfo) {
        return 6;
    }
    DC_StoreRange(pInfo, *pInfo << 1);
    work = WMi_GetSystemWork();
    work->mOwnAid = 0;
    work->mConnectedAidBitmap = 0;
    WMi_SetCallbackTable(0xc, callback);
    request.mApiid = 0xc;
    request.mPInfo = pInfo;
    if (ssid != NULL) {
        MI_CpuCopy8(ssid, &requestTail, sizeof(requestTail.mSsid));
    } else {
        MI_CpuFill8(&requestTail, 0, sizeof(requestTail.mSsid));
    }
    requestTail.mPowerSave = powerSave;
    requestTail.mAuthMode = authMode;
    result = WMi_SendCommandDirect(&request, 0x28);
    if (result == 0) {
        result = 2;
    }
    return result;
}

s32 WM_Disconnect(WirelessMessageCallback callback, u32 aid) {
    WMArm9Buf *work;
    WMStatus *status;
    s32 result;

    work = WMi_GetSystemWork();
    result = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);
    if (result != 0) {
        return result;
    }
    status = work->mStatusArea;
    if (status->mState == 7 || status->mState == 9) {
        if (aid < 1 || aid > 15) {
            return 6;
        }
        DC_InvalidateRange(&status->mConnectedChildren, 2);
        if ((work->mStatusArea->mConnectedChildren & (1 << aid)) == 0) {
            return 7;
        }
    } else {
        if (aid != 0) {
            return 6;
        }
    }
    WMi_SetCallbackTable(13, callback);
    result = WMi_SendCommand(13, 1, 1 << aid);
    if (result == 0) {
        result = 2;
    }
    return result;
}
