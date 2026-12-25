#include "code_0200e868.h"
#include "code_0200ca98.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"
#include "code_0200e794.h"
#include "code_020100d4.h"

s32 WM_GetMPReceiveBufferSize(void) {
    struct Unk0200e16c *v1;
    struct Unk0200f330 *v2;
    struct Unk0200f330 *v3;
    s32 v4;
    struct Unk0200f330 *v5;
    s32 v6;

    v1 = ((void *) WMi_GetSystemWork());
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&v1->mStatusArea->mMpFlag, 4);
    v2 = v1->mStatusArea;
    if (v2->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&v2->mOwnMemberIndex, 2);
    v3 = v1->mStatusArea;
    if (v3->mOwnMemberIndex == 0) {
        v4 = 1;
    } else {
        v4 = 0;
    }
    DC_InvalidateRange(&v3->mMpRecvBufSize, 2);
    v5 = v1->mStatusArea;
    v6 = v5->mMpRecvBufSize;
    if (v4 != 1) {
        return ((v6 + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&v5->mMaxEntry, 2);
    return ((v6 + 0xc) * v1->mStatusArea->mMaxEntry + 0x29 & ~0x1f) << 1;
}

WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *a0, u32 a1) {
    struct Unk0200e16c *v1;
    s32 v2;
    struct Unk0200e868B *b0[16];
    struct Unk0200e868 *va0;
    va0 = (struct Unk0200e868 *) a0;

    v1 = ((void *) WMi_GetSystemWork());
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    if (a1 < 1 || a1 > 0xf) {
        return 0;
    }
    DC_InvalidateRange(&v1->mStatusArea->mConnectedChildren, 2);
    if ((v1->mStatusArea->mConnectedChildren & (1 << a1)) == 0) {
        return 0;
    }
    if (va0->mUnk_04 == 0) {
        return 0;
    }
    b0[0] = &va0->mUnk_0a;
    v2 = 0;
    do {
        if (a1 == b0[v2]->mUnk_04) {
            return (WMMpRecvData *) b0[v2];
        }
        v2++;
        b0[v2] = (struct Unk0200e868B *) ((u32) b0[v2 - 1] + va0->mUnk_06);
    } while (v2 < a0->mCount);
    return 0;
}
