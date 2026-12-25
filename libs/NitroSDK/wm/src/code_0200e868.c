#include "code_0200e868.h"
#include "code_0200ca98.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"
#include "code_0200e794.h"
#include "code_020100d4.h"

s32 func_0200e96c(void) {
    struct Unk0200e16c *v1;
    struct Unk0200f330 *v2;
    struct Unk0200f330 *v3;
    s32 v4;
    struct Unk0200f330 *v5;
    s32 v6;

    v1 = ((void *) func_0200e16c());
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&v1->mUnk_04->mUnk_0c, 4);
    v2 = v1->mUnk_04;
    if (v2->mUnk_0c == 1) {
        return 0;
    }
    DC_InvalidateRange(&v2->mUnk_188, 2);
    v3 = v1->mUnk_04;
    if (v3->mUnk_188 == 0) {
        v4 = 1;
    } else {
        v4 = 0;
    }
    DC_InvalidateRange(&v3->mUnk_3e, 2);
    v5 = v1->mUnk_04;
    v6 = v5->mUnk_3e;
    if (v4 != 1) {
        return ((v6 + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&v5->mUnk_f8, 2);
    return ((v6 + 0xc) * v1->mUnk_04->mUnk_f8 + 0x29 & ~0x1f) << 1;
}

// non-matching: regs, sched: 6 words differ (first +0xa8)
WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *a0, u32 a1) {
    struct Unk0200e16c *v1;
    s32 v2;
    struct Unk0200e868B **v3;
    struct Unk0200e868B *v4;
    struct Unk0200e868B *b0[16];
    struct Unk0200e868 *va0;
    va0 = (struct Unk0200e868 *) a0;

    v1 = ((void *) func_0200e16c());
    if (WMi_CheckInitialized() != 0) {
        return (WMMpRecvData *) (0);
    }
    if (a1 < 1 || a1 > 0xf) {
        return (WMMpRecvData *) (0);
    }
    DC_InvalidateRange(&v1->mUnk_04->mUnk_182, 2);
    if ((v1->mUnk_04->mUnk_182 & (1 << a1)) == 0) {
        return (WMMpRecvData *) (0);
    }
    if (va0->mUnk_04 == 0) {
        return (WMMpRecvData *) (0);
    }
    b0[0] = &va0->mUnk_0a;
    v2 = 0;
    v3 = b0;
    do {
        v4 = v3[v2];
        if (a1 == v4->mUnk_04) {
            return (WMMpRecvData *) (v4);
        }
        v2++;
        v3[v2] = (struct Unk0200e868B *) ((u8 *) v3[v2 - 1] + va0->mUnk_06);
    } while (v2 < va0->mUnk_04);
    return (WMMpRecvData *) (0);
}
