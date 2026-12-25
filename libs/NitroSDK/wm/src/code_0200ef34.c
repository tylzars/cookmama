#include "code_0200ef34.h"
#include "code_0200e16c.h"
#include "code_0200e320.h"
#include "wireless_init_and_command_send.h"

s32 WMi_StartParentEx(WirelessMessageCallback a, u32 b) {
    WMArm9Buf *w;
    s32 r;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    w = WMi_GetSystemWork();
    w->mUnk_150 = 0;
    w->mUnk_14c = 0;
    WMi_SetCallbackTable(8, a);
    r = WMi_SendCommand(8, 1, b);
    if (r == 0) {
        r = 2;
    }
    return r;
}
