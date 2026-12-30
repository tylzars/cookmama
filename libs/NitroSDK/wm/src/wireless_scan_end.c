#include "wireless_scan_end.h"

void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback);
s32 WMi_SendCommand(u32 id, u16 paramNum, ...);
s32 WMi_CheckStateEx(s32 paramNum, ...);

s32 WM_EndScan(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_SCANNING);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_STOP_SEARCH, callback);
    result = WMi_SendCommand(WIRELESS_REQUEST_ID_STOP_SEARCH, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
