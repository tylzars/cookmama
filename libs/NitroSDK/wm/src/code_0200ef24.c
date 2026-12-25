#include "code_0200ef24.h"
#include "code_0200ef34.h"

s32 WM_StartParent(WirelessMessageCallback callback) {
    return WMi_StartParentEx(callback, 1);
}
