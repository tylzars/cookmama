#include "code_0200ebf8.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200d360.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"
#include "code_0200e320.h"
#include "wireless_init_and_command_send.h"

s32 func_0200ed00(void (*a0)(), u16 *a1, void *a2, s32 a3, u16 a4) {
    s32 v1;
    struct Unk0200ed00Z *v2;
    s32 v3;
    struct Unk0200ed00Y b0;
    struct Unk0200ed00X b8;

    v1 = WMi_CheckStateEx(1, 2);
    if (v1 != 0) {
        return v1;
    }
    if (!a1) {
        return 6;
    }
    DC_StoreRange(a1, *a1 << 1);
    v2 = ((void *) func_0200e16c());
    v2->mUnk_150 = 0;
    v2->mUnk_14c = 0;
    WMi_SetCallbackTable(0xc, (WirelessMessageCallback) a0);
    b0.mUnk_00 = 0xc;
    b0.mUnk_04 = a1;
    if (a2 != 0) {
        MI_CpuCopy8(a2, &b8, 0x18);
    } else {
        MI_CpuFill8(&b8, 0, 0x18);
    }
    b8.mUnk_18 = a3;
    b8.mUnk_1e = a4;
    v3 = WMi_SendCommandDirect(&b0, 0x28);
    if (v3 == 0) {
        v3 = 2;
    }
    return v3;
}
