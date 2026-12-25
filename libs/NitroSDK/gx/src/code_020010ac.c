#include "code_020010ac.h"
#include "code_02001230.h"
#include "code_02006440.h"
#include "code_020066a0.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "registers.h"

u32 GXi_DmaId = 3;
u16 gVramLockId;

s32 GX_Init(void) {
    s32 newLockId;
    s32 dmaId;

    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    reg_GX_POWCNT = (reg_GX_POWCNT & 0xfffffdf1) | 0x20e;
    reg_GX_POWCNT = reg_GX_POWCNT | 1;
    GX_InitGXState();
    while (gVramLockId == 0) {
        newLockId = OS_GetLockID();
        if (newLockId == -3) {
            OS_Terminate();
        }
        gVramLockId = newLockId;
    }
    reg_GX_DISPSTAT = 0;
    reg_GX_DISPCNT = 0;
    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_DmaFill32(dmaId, (void *) 0x4000008, 0, 0x60);
        reg_GX_MASTER_BRIGHT = 0;
        MI_DmaFill32(GXi_DmaId, (void *) 0x4001000, 0, 0x70);
    } else {
        MIi_CpuClear32(0, (void *) 0x4000008, 0x60);
        reg_GX_MASTER_BRIGHT = 0;
        MIi_CpuClear32(0, (void *) 0x4001000, 0x70);
    }
    reg_G2_BG2PA = 0x100;
    reg_G2_BG2PD = 0x100;
    reg_G2_BG3PA = 0x100;
    reg_G2_BG3PD = 0x100;
    reg_G2S_DB_BG2PA = 0x100;
    reg_G2S_DB_BG2PD = 0x100;
    reg_G2S_DB_BG3PA = 0x100;
    reg_G2S_DB_BG3PD = 0x100;
    return 0x4001036;
}
