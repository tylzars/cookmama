#include "vram_load_2d_graphics.h"
#include "display_init_mode_and_brightness.h"
#include "vram_bank_assignment_reset.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "dma_wait_stop_checks_and_wram_bank.h"

s32 sSubOBJExtPltt;
s32 sSubBGExtPltt;
u32 gObjExtPaletteLoadBase;

void GX_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (HW_BG_PLTT + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (HW_BG_PLTT + offset), size);
    }
}

void GXS_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (HW_DB_BG_PLTT + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (HW_DB_BG_PLTT + offset), size);
    }
}

void GX_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (HW_OBJ_PLTT + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (HW_OBJ_PLTT + offset), size);
    }
}

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (HW_DB_OBJ_PLTT + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (HW_DB_OBJ_PLTT + offset), size);
    }
}

void GX_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (HW_OAM + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (HW_OAM + offset), size);
    }
}

void GXS_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (HW_DB_OAM + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (HW_DB_OAM + offset), size);
    }
}

void GX_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { OBJ_VRAM_BASE_NONE } base = HW_OBJ_VRAM;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}

void GXS_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { SUB_OBJ_BASE_ADDRESS_TYPE } base = HW_DB_OBJ_VRAM;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}

void GX_BeginLoadBGExtPltt(void) {
    s32 bankMask = GX_ResetBankForBGExtPltt();

    sBGExtPltt = bankMask;
    switch (bankMask) {
        case VRAM_BANK_BIT_NONE:
            break;
        case VRAM_BANK_BIT_E:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_E;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
        case VRAM_BANK_BIT_G:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_G;
            gBgExtPaletteLoadBaseOffset = 0x4000;
            break;
        case VRAM_BANK_BIT_F:
        case VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_F;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    u32 dest = gBgExtPaletteLoadBase + offset - gBgExtPaletteLoadBaseOffset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, NULL, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}

void GX_EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForBGExtPltt(sBGExtPltt);
    sBGExtPltt = 0;
    gBgExtPaletteLoadBase = 0;
    gBgExtPaletteLoadBaseOffset = 0;
}

void GX_BeginLoadOBJExtPltt(void) {
    s32 bankMask = GX_ResetBankForOBJExtPltt();

    sOBJExtPltt = bankMask;
    if (bankMask == 0) {
        return;
    }
    switch (bankMask) {
        case VRAM_BANK_BIT_F:
            gObjExtPaletteLoadBase = HW_LCDC_VRAM_F;
            break;
        case VRAM_BANK_BIT_G:
            gObjExtPaletteLoadBase = HW_LCDC_VRAM_G;
            break;
    }
}

u32 sOBJExtPltt;
u32 gBgExtPaletteLoadBaseOffset;

void GX_LoadOBJExtPltt(void *src, s32 offset, s32 size) {
    s32 dmaId;
    void *dest;

    dest = (void *) (gObjExtPaletteLoadBase + offset);
    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_DmaCopy32Async(dmaId, src, dest, size, NULL, 0);
        return;
    }
    MIi_CpuCopy32(src, dest, size);
}

void GX_EndLoadOBJExtPltt(void) {
    s32 dmaId;

    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_WaitDma(dmaId);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void GXS_BeginLoadBGExtPltt(void) {
    sSubBGExtPltt = GX_ResetBankForSubBGExtPltt();
}

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + HW_LCDC_VRAM_H), size, NULL, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + HW_LCDC_VRAM_H), size);
    }
}

u32 gBgExtPaletteLoadBase;

void GXS_EndLoadBGExtPltt(void) {
    s32 dmaId;

    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_WaitDma(dmaId);
    }
    GX_SetBankForSubBGExtPltt(sSubBGExtPltt);
    sSubBGExtPltt = 0;
}

void GXS_BeginLoadOBJExtPltt(void) {
    sSubOBJExtPltt = GX_ResetBankForSubOBJExtPltt();
}

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + HW_LCDC_VRAM_I), size, NULL, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + HW_LCDC_VRAM_I), size);
    }
}

u32 sBGExtPltt;

void GXS_EndLoadOBJExtPltt(void) {
    s32 dmaId;

    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_WaitDma(dmaId);
    }
    GX_SetBankForSubOBJExtPltt(sSubOBJExtPltt);
    sSubOBJExtPltt = 0;
}
