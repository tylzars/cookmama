#include "code_02002b08.h"
#include "code_020010ac.h"
#include "code_020015b0.h"
#include "dma_and_halfword_copy_and_fill.h"

s32 data_020c2b7c;

void GXS_EndLoadOBJExtPltt(void) {
    s32 v1;

    v1 = GXi_DmaId;
    if (v1 != -1) {
        MI_WaitDma(v1);
    }
    GX_SetBankForSubOBJExtPltt(data_020c2b7c);
    data_020c2b7c = 0;
}
