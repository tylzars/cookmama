#include "display_init_mode_and_brightness.h"
#include "vram_bank_state_init.h"
#include "terminate_by_endless_halt.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "frame_heap_alloc_and_archive_files.h"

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

u16 gDispOn = 1;
u16 gSavedDispMode;

u32 GX_VBlankIntr(BOOL enable) {
    u32 previous;

    previous = reg_GX_DISPSTAT & 0x8;
    if (enable != 0) {
        reg_GX_DISPSTAT |= 0x8;
    } else {
        reg_GX_DISPSTAT &= ~0x8;
    }
    return previous;
}

void GX_DispOff(void) {
    u32 cnt = reg_GX_DISPCNT;

    gDispOn = 0;
    gSavedDispMode = (cnt & 0x30000) >> 16;
    reg_GX_DISPCNT = cnt & ~0x30000;
}

void GX_DispOn(void) {
    u16 dispMode;
    gDispOn = 1;
    dispMode = gSavedDispMode;
    switch (dispMode) {
        default:
            reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x30000 | dispMode << 16;
            break;

        case 0:
            reg_GX_DISPCNT |= 0x10000;
            break;
    }
}

void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As) {
    u16 dispOn;
    u32 dispCnt;

    dispOn = gDispOn;
    dispCnt = reg_GX_DISPCNT;
    gSavedDispMode = dispMode;
    if (dispOn == 0) {
        dispMode = 0;
    }
    reg_GX_DISPCNT = (dispCnt & 0xfff0fff0) | (dispMode << 16) | bgMode | (bg0As << 3);
    if (gSavedDispMode == 0) {
        gDispOn = 0;
    }
}

// Sets the background mode of the sub screen (DISPCNT bits 0-2).
void GXS_SetGraphicsMode(u32 bgMode) {
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x7) | bgMode;
}

// Writes the master brightness register: 0 for no change, 0x4000 | brightness to brighten, 0x8000 | -brightness to
// darken.
void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness) {
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = brightness | 0x4000;
    } else {
        *reg = -brightness | 0x8000;
    }
}
