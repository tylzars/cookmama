#include "wireless_beacon_wep_settings.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_scan_end.h"

s32 WMi_SendCommand(u32 id, u16 paramNum, ...);
u8 tmpUserGameInfoBuf[128] __attribute__((aligned(32)));
void DC_StoreRange(const void *startAddr, u32 nBytes);
WMArm9Buf *WMi_GetSystemWork(void);
s32 WMi_SendCommandDirect(void *data, u32 length);

s32 WM_SetGameInfo(void (*callback)(void *), void *userGameInfo, u32 userGameInfoSize, u32 ggid, u16 tgid, u8 attr) {
    s32 result;

    result = WMi_CheckStateEx(2, 7, 9);
    if (result != 0) {
        return result;
    }
    if (userGameInfo == NULL) {
        return 6;
    }
    if (userGameInfoSize > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(userGameInfo, tmpUserGameInfoBuf, userGameInfoSize);
    DC_StoreRange(tmpUserGameInfoBuf, userGameInfoSize);
    WMi_SetCallbackTable(24, (WirelessMessageCallback) callback);
    result = WMi_SendCommand(24, 5, tmpUserGameInfoBuf, userGameInfoSize, ggid, tgid, attr);
    if (result == 0) {
        result = 2;
    }
    return result;
}

int WM_SetBeaconIndication(WirelessMessageCallback callback, u16 flag) {
    int result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    if (flag != 0 && flag != 1) {
        return 6;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_WATCH_BEACONS, (WirelessMessageCallback) ((void (*)(void *))callback));
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_WATCH_BEACONS, 1, flag);
    if (result == 0) {
        result = 2;
    }
    return result;
}

// Sets the connection life times (command 29). Needs state 2 or later.
int WM_SetLifeTime(WirelessMessageCallback callback, u32 tableNumber, u32 camLifeTime, u32 frameLifeTime,
                   u16 mpLifeTime) {
    int result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_SET_TIMEOUT, (WirelessMessageCallback) ((void (*)(void *))callback));
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_SET_TIMEOUT, 4, tableNumber, camLifeTime, frameLifeTime, mpLifeTime);
    if (result == 0) {
        result = 2;
    }
    return result;
}

s32 WM_MeasureChannel(void (*callback)(void *), s32 ccaMode, s32 edThreshold, s32 channel, u16 measureTime) {
    MeasureChannelRequest request;
    s32 result;

    WMi_GetSystemWork();
    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(30, (WirelessMessageCallback) callback);
    request.mApiid = 30;
    request.mCcaMode = ccaMode;
    request.mEdThreshold = edThreshold;
    request.mChannel = channel;
    request.mMeasureTime = measureTime;
    result = WMi_SendCommandDirect(&request, 10);
    if (result == 0) {
        result = 2;
    }
    return result;
}
