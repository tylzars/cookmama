#include "code_0200f5bc.h"
#include "code_0200e16c.h"
#include "code_0200e320.h"
#include "code_0200e868.h"
#include "wireless_init_and_command_send.h"
#include "wireless_link_control.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void func_020069d8(u32 data, void *destp, u32 size);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

s32 StartMpFromParameterBlock(WirelessMessageCallback a0, void *a1, s32 a2, u32 a3, u16 a4, Unk0200f518 *a5) {
    WMArm9Buf *w;
    WMStatus *s;
    Unk0200f5bc c;
    s32 r;

    w = WMi_GetSystemWork();
    s = w->mStatusArea;
    r = WMi_CheckStateEx(2, 7, 8);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&s->mOwnMemberIndex, 2);
    DC_InvalidateRange(&s->mUnk_c6, 2);
    if (s->mOwnMemberIndex != 0) {
        if (s->mUnk_c6 != 1) {
            return 3;
        }
    }
    DC_InvalidateRange(&s->mMpFlag, 4);
    if (s->mMpFlag == 1) {
        return 3;
    }
    if ((a2 & 0x3f) != 0) {
        return 6;
    }
    if ((a4 & 0x1f) != 0) {
        return 6;
    }
    DC_InvalidateRange(&s->mUnk_9c, 2);
    if (s->mUnk_9c == 0) {
        if (a2 < WM_GetMPReceiveBufferSize()) {
            return 6;
        }
        if (a4 < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }
    WMi_SetCallbackTable(14, a0);
    func_020069d8(0, &c, 0x30);
    c.mUnk_00 = 14;
    c.mUnk_04 = a1;
    c.mUnk_08 = (u32) a2 >> 1;
    c.mUnk_0c = a3;
    c.mUnk_10 = a4;
    MIi_CpuCopy32(a5, &c.mUnk_14, 28);
    r = WMi_SendCommandDirect(&c, 0x30);
    if (r == 0) {
        r = 2;
    }
    return r;
}
