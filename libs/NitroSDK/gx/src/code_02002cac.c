#include "code_02002cac.h"
#include "code_020010ac.h"
#include "code_020014f0.h"
#include "code_020015b0.h"
#include "code_02002bc8.h"
#include "code_020066a0.h"
#include "dma_and_halfword_copy_and_fill.h"

s32 gObjExtPaletteLoadBase;
s32 sOBJExtPltt;

void GX_LoadOBJExtPltt(void *src, s32 offset, s32 size) {
    s32 v1;
    void *v2;

    v2 = (void *) (gObjExtPaletteLoadBase + offset);
    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_DmaCopy32Async(v1, src, v2, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(src, v2, size);
}

void GX_EndLoadOBJExtPltt(void) {
    s32 v1;

    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_WaitDma(v1);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void GXS_BeginLoadBGExtPltt(void) {
    data_020c2b64 = GX_ResetBankForSubBGExtPltt();
}
