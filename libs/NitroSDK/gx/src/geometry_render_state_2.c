#include "geometry_render_state_2.h"
#include "code_020066a0.h"

extern u32 GXi_DmaId;
void func_020069d8(u32 data, void *destp, u32 size);

void G3X_InitTable(void) {
    s32 i;
    u16 a;
    if (GXi_DmaId != -1) {
        MI_DmaFill32Async(GXi_DmaId, (void *) 0x04000330, 0, 16, 0, 0);
        MI_DmaFill32(GXi_DmaId, (void *) 0x04000360, 0, 96);
    } else {
        func_020069d8(0, (void *) 0x04000330, 16);
        func_020069d8(0, (void *) 0x04000360, 96);
    }
    i = 0;
    i = (s16) i;
    a = i;
    i = a;
    if (i < 32) {
        do {
            reg_G3_SHININESS = a;
            i = i + 1;
        } while (i < 32);
    }
}
