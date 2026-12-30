#include "wireless_scan_start.h"
#include "wireless_library_init_and_messaging.h"

s32 WMi_SendCommandDirect(void *data, u32 length);

s32 WM_StartScan(WirelessMessageCallback callback, ScanParam *param) {
    StartScanRequest request;
    s32 result;

    result = WMi_CheckStateEx(3, 2, 3, 5);
    if (result != 0) {
        return result;
    }
    if (param == NULL) {
        return 6;
    }
    if (param->mScanBuf == NULL) {
        return 6;
    }
    if (param->mChannel < 1 || param->mChannel > 14) {
        return 6;
    }
    WMi_SetCallbackTable(10, callback);
    request.mApiid = 10;
    request.mChannel = param->mChannel;
    request.mScanBuf = param->mScanBuf;
    request.mMaxChannelTime = param->mMaxChannelTime;
    request.mBssid[0] = param->mBssid0;
    request.mBssid[1] = param->mBssid1;
    request.mBssid[2] = param->mBssid2;
    request.mBssid[3] = param->mBssid3;
    request.mBssid[4] = param->mBssid4;
    request.mBssid[5] = param->mBssid5;
    result = WMi_SendCommandDirect(&request, 16);
    if (result == 0) {
        result = 2;
    }
    return result;
}
