#include "code_02002d9c.h"

void MIi_CpuCopy16(const void *srcp, void *destp, s32 size);
void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size);
extern u32 GXi_DmaId;
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
extern u32 gBgExtPaletteLoadBaseOffset;
extern u32 sBGExtPltt;
extern u32 gBgExtPaletteLoadBase;
u32 GX_ResetBankForBGExtPltt(void);
void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
void MI_WaitDma(u32 dmaNo);
void GX_SetBankForBGExtPltt(s32 bgExtPltt);
u32 GX_ResetBankForOBJExtPltt(void);
extern u32 sOBJExtPltt;
extern u32 gObjExtPaletteLoadBase;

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
        case 0:
            break;
        case 16:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_E;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
        case 64:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_G;
            gBgExtPaletteLoadBaseOffset = 0x4000;
            break;
        case 32:
        case 96:
            gBgExtPaletteLoadBase = HW_LCDC_VRAM_F;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    u32 dest = gBgExtPaletteLoadBase + offset - gBgExtPaletteLoadBaseOffset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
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
        case 32:
            gObjExtPaletteLoadBase = HW_LCDC_VRAM_F;
            break;
        case 64:
            gObjExtPaletteLoadBase = HW_LCDC_VRAM_G;
            break;
    }
}
