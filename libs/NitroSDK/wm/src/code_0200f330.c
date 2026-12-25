#include "code_0200f330.h"
#include "code_0200ca98.h"
#include "code_0200d360.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"
#include "code_0200e794.h"
#include "wireless_init_and_command_send.h"

s32 WM_SetMPDataToPortEx(void (*a0)(void *), void *a1, void *a2, s32 a3, u16 a4, u16 a5, u16 a6) {
    s32 v4;
    s32 v7;
    s32 v6;
    s32 v3;
    s32 v1;
    s32 v5;
    struct Unk0200f330 *v2;

    v1 = 1;
    v2 = ((struct Unk0200e16c *) ((void *) WMi_GetSystemWork()))->mStatusArea;
    v3 = WMi_CheckStateEx(2, 9, 0xa);
    if (v3 != 0) {
        return v3;
    }
    DC_InvalidateRange(&v2->mUnk_3c, 2);
    v4 = v2->mUnk_3c;
    DC_InvalidateRange(&v2->mOwnMemberIndex, 2);
    v5 = v2->mOwnMemberIndex == 0;
    if (v5 == 1) {
        DC_InvalidateRange(&v2->mConnectedChildren, 2);
        v1 = v2->mConnectedChildren;
        DC_InvalidateRange(v2->mUnk_86, 2);
    }
    if (a2 == 0) {
        return 6;
    }
    if (v1 == 0) {
        return 7;
    }
    DC_InvalidateRange(&v2->mUnk_7c, 2);
    if (a2 == v2->mUnk_7c) {
        return 6;
    }
    v6 = v5 != 0 ? 4 : 2;
    if (a3 + v6 > v4) {
        return 6;
    }
    if (a3 == 0) {
        return 6;
    }
    DC_StoreRange(a2, a3);
    v7 = WMi_SendCommand(0xf, 7, (s32) a2, a3, a4, a5, a6, ((s32) a0), ((s32) a1));
    if (v7 == 0) {
        v7 = 2;
    }
    return v7;
}
