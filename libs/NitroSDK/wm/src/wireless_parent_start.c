#include "wireless_parent_start.h"
#include "wireless_parent_start_with_options.h"

s32 WM_StartParent(WirelessMessageCallback callback) {
    return WMi_StartParentEx(callback, 1);
}
