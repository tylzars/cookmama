#include "wireless_parent_start_with_options.h"
#include "wireless_library_init_and_messaging.h"

s32 WMi_StartParentEx(WirelessMessageCallback callback, u32 powerSave) {
    WMArm9Buf *work;
    s32 result;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    work = WMi_GetSystemWork();
    work->mOwnAid = 0;
    work->mConnectedAidBitmap = 0;
    WMi_SetCallbackTable(8, callback);
    result = WMi_SendCommand(8, 1, powerSave);
    if (result == 0) {
        result = 2;
    }
    return result;
}
