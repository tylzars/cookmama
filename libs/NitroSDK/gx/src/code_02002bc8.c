#include "code_02002bc8.h"
#include "code_020010ac.h"
#include "code_020014f0.h"
#include "code_020015b0.h"
#include "code_02002b08.h"
#include "dma_and_halfword_copy_and_fill.h"

s32 data_020c2b64;

void GXS_EndLoadBGExtPltt(void) {
    s32 v1;

    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_WaitDma(v1);
    }
    GX_SetBankForSubBGExtPltt(data_020c2b64);
    data_020c2b64 = 0;
}

void GXS_BeginLoadOBJExtPltt(void) {
    data_020c2b7c = GX_ResetBankForSubOBJExtPltt();
}
