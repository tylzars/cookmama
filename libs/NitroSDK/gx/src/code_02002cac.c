#include "code_02002cac.h"
#include "code_020010ac.h"
#include "code_020014f0.h"
#include "code_020015b0.h"
#include "code_02002bc8.h"
#include "code_020066a0.h"
#include "dma_and_halfword_copy_and_fill.h"

// non-matching: regs: 5 words differ (first +0x24)
void func_02002d28(void *a0, s32 a1, s32 a2) {
    s32 v1;
    void *v2;

    v1 = GXi_DmaId;
    v2 = (void *) (gObjExtPaletteLoadBase + a1);
    if (v1 != -1) {
        MI_DmaCopy32Async(v1, a0, v2, a2, 0, 0);
        return;
    }
    MIi_CpuCopy32(a0, v2, a2);
}

void func_02002cd0(void) {
    s32 v1;

    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_WaitDma(v1);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void func_02002cac(void) {
    data_020c2b64 = func_02001518();
}
