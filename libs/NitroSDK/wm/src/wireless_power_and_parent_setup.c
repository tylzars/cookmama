#include "wireless_power_and_parent_setup.h"
#include "wireless_scan_end.h"

WMArm9Buf *WMi_GetSystemWork(void);
void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback);
s32 WMi_SendCommand(u32 id, u16 paramNum, ...);
s32 WMi_CheckStateEx(s32 paramNum, ...);
s32 WM_Init(void *wmSysBuf, u16 dmaNo);
s32 WMi_CheckIdle(void);
void DC_StoreRange(const void *startAddr, u32 nBytes);

// Enables the wireless hardware (command 3). Needs state 0.
s32 WM_Enable(WirelessMessageCallback callback) {
    WMArm9Buf *work;
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_DISABLED);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_ACTIVATE, callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_ACTIVATE, 3, work->mWM7, work->mStatusArea, work->mMessageArea);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Disables the wireless hardware (command 4). Needs state 1.
s32 WM_Disable(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_ENABLED);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_DEACTIVATE, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_DEACTIVATE, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 WM_PowerOn(WirelessMessageCallback callback) {
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_ENABLED);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RADIO_ON, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_RADIO_ON, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 WM_PowerOff(WirelessMessageCallback callback) {
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RADIO_OFF, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_RADIO_OFF, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Sets up the system buffer with WM_Init, then starts the wireless hardware (command 0).
s32 WM_Initialize(void *wmSysBuf, WirelessMessageCallback callback, u16 dmaNo) {
    WMArm9Buf *work;
    s32 result;

    result = WM_Init(wmSysBuf, dmaNo);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_POWER_UP_STACK, callback);
    work = WMi_GetSystemWork();
    result =
        WMi_SendCommand(WIRELESS_REQUEST_ID_POWER_UP_STACK, 3, work->mWM7, work->mStatusArea, work->mMessageArea);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Resets the wireless state back to idle (command 1). Needs state 2 or later.
s32 WM_Reset(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RESTART, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_RESTART, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Shuts the wireless hardware down (command 2). Needs state 2.
s32 WM_End(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_CLOSE_STACK, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_CLOSE_STACK, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Sets the parent parameters (command 7). Needs state 2; game info and beacon data sizes are limited to 0x200 bytes.
s32 WM_SetParentParameter(WirelessMessageCallback callback, ParentParameter *pparaBuf) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);
    if (result != 0) {
        return result;
    }
    if (pparaBuf == NULL) {
        return 6;
    }
    if (pparaBuf->mUserGameInfoLength != 0) {
        if (pparaBuf->mUserGameInfo == NULL) {
            return 6;
        }
    }
    if (pparaBuf->mParentMaxSize + (pparaBuf->mKsFlag != 0 ? 0x2a : 0) > 0x200 ||
        pparaBuf->mChildMaxSize + (pparaBuf->mKsFlag != 0 ? 6 : 0) > 0x200) {
        return 6;
    }
    WmCheckParentParameter(pparaBuf);
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_CONFIGURE_HOST, callback);
    DC_StoreRange(pparaBuf, 0x40);
    if (pparaBuf->mUserGameInfoLength != 0) {
        DC_StoreRange(pparaBuf->mUserGameInfo, pparaBuf->mUserGameInfoLength);
    }
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_CONFIGURE_HOST, 1, pparaBuf);
    if (result == 0) {
        return 2;
    }
    return result;
}

u32 WmCheckParentParameter(const ParentParameter *param) {
    if (param->mUserGameInfoLength > GAME_INFO_LENGTH_LIMIT) {
        return FALSE;
    }
    if (param->mBeaconPeriod < BEACON_PERIOD_MIN || param->mBeaconPeriod > BEACON_PERIOD_MAX) {
        return FALSE;
    }
    if (param->mChannel < 1 || param->mChannel > CHANNEL_NUMBER_LIMIT) {
        return FALSE;
    }
    return TRUE;
}
