#include "display_init_mode_and_brightness.h"
#include "frame_heap_head_and_tail_alloc.h"
#include "geometry_table_registers_clear.h"
#include "halfword_copy_clear_and_dma_transfers.h"

void G3X_InitTable(void) {
    s32 i;
    u16 shininess;
    if (GXi_DmaId != -1) {
        MI_DmaFill32Async(GXi_DmaId, (void *) 0x04000330, 0, 16, 0, 0);
        MI_DmaFill32(GXi_DmaId, (void *) 0x04000360, 0, 96);
    } else {
        MIi_CpuClear32(0, (void *) 0x04000330, 16);
        MIi_CpuClear32(0, (void *) 0x04000360, 96);
    }
    i = 0;
    i = (s16) i;
    shininess = i;
    i = shininess;
    if (i < 32) {
        do {
            reg_G3_SHININESS = shininess;
            i = i + 1;
        } while (i < 32);
    }
}
