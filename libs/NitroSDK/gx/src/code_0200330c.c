#include "code_0200330c.h"
#include "code_020010ac.h"
#include "code_020015b0.h"
#include "code_02002cac.h"
#include "code_020066a0.h"
#include "dma_and_halfword_copy_and_fill.h"

// non-matching: regs: 5 words differ (first +0x24)
void func_02003364(void *a0, s32 a1, s32 a2) {
    s32 v1;
    void *v2;

    v1 = GXi_DmaId;
    v2 = (void *) (sTexPltt + a1);
    if (v1 != -1) {
        MI_DmaCopy32Async(v1, a0, v2, a2, 0, 0);
        return;
    }
    MIi_CpuCopy32(a0, v2, a2);
}

void func_0200330c(void) {
    s32 v1;

    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_WaitDma(v1);
    }
    GX_SetBankForTexPltt(gTexturePaletteLoadBankMask);
    gTexturePaletteLoadBankMask = 0;
    sTexPltt = 0;
}
