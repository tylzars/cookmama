#include "vram_load_3d_graphics.h"
#include "display_init_mode_and_brightness.h"
#include "vram_bank_assignment_reset.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "vram_load_2d_graphics.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "dma_wait_stop_checks_and_wram_bank.h"

const u16 gTexturePaletteBaseTable[8] = {0, 0x6880, 0x6890, 0x6880, 0x6894, 0, 0x6890, 0x6880};
const TextureBlockRow gTextureBlockTable[16] = {
    {0, 0, 0},      {0x6800, 0, 0},         {0x6820, 0, 0},         {0x6800, 0, 0},
    {0x6840, 0, 0}, {0x6800, 0x6840, 0x20}, {0x6820, 0, 0},         {0x6800, 0, 0},
    {0x6860, 0, 0}, {0x6800, 0x6860, 0x20}, {0x6820, 0x6860, 0x20}, {0x6800, 0x6860, 0x40},
    {0x6840, 0, 0}, {0x6800, 0x6840, 0x20}, {0x6820, 0, 0},         {0x6800, 0, 0}};
u32 sTexPltt;
u32 gTexturePaletteLoadBankMask;
u32 sTexLCDCBlk2;
u32 sTexLCDCBlk1;

void GX_BeginLoadTex(void) {
    s32 mask = GX_ResetBankForTex();

    gTextureLoadBankMask = mask;
    sTexLCDCBlk1 = gTextureBlockTable[mask].mFirstBase << 12;
    sTex = gTextureBlockTable[mask].mSecondBase << 12;
    sTexLCDCBlk2 = gTextureBlockTable[mask].mFirstSize << 12;
}

void GX_LoadTex(const void *src, u32 offset, u32 size) {
    u32 firstSize;
    u32 dest;
    u8 *secondBlock = (u8 *) sTex;

    if (secondBlock == NULL) {
        dest = sTexLCDCBlk1 + offset;
    } else {
        firstSize = sTexLCDCBlk2;
        if (offset + size < firstSize) {
            dest = sTexLCDCBlk1 + offset;
        } else if (offset >= firstSize) {
            dest = (u32) secondBlock + offset - firstSize;
        } else {
            u32 headSize = firstSize - offset;

            dest = sTexLCDCBlk1 + offset;
            if (GXi_DmaId != -1 && headSize > 0x30) {
                MI_DmaCopy32(GXi_DmaId, src, (void *) dest, headSize);
            } else {
                MIi_CpuCopy32(src, (void *) dest, headSize);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, src + headSize, secondBlock, size - headSize, NULL, 0);
            } else {
                MIi_CpuCopy32(src + headSize, secondBlock, size - headSize);
            }
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, NULL, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}

void GX_EndLoadTex(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTex(gTextureLoadBankMask);
    sTexLCDCBlk2 = 0;
    sTex = 0;
    sTexLCDCBlk1 = 0;
    gTextureLoadBankMask = 0;
}

void GX_BeginLoadTexPltt(void) {
    s32 mask = GX_ResetBankForTexPltt();

    gTexturePaletteLoadBankMask = mask;
    sTexPltt = gTexturePaletteBaseTable[mask >> 4] << 12;
}

u32 gTextureLoadBankMask;
u32 sTex;

void GX_LoadTexPltt(void *src, s32 offset, s32 size) {
    s32 dmaId;
    void *dest;

    dest = (void *) (sTexPltt + offset);
    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_DmaCopy32Async(dmaId, src, dest, size, NULL, 0);
        return;
    }
    MIi_CpuCopy32(src, dest, size);
}

void GX_EndLoadTexPltt(void) {
    s32 dmaId;

    dmaId = GXi_DmaId;
    if (dmaId != -1) {
        MI_WaitDma(dmaId);
    }
    GX_SetBankForTexPltt(gTexturePaletteLoadBankMask);
    gTexturePaletteLoadBankMask = 0;
    sTexPltt = 0;
}
