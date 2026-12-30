#pragma once

#include "registers.h"

#define G3X_MTXMODE_PROJECTION 0
#define G3X_MTXMODE_POSITION_VECTOR 2
#define G3_CMD_LOAD_MTX44 0x16
#define G3_CMD_LOAD_MTX43 0x17
#define G3_CMD_MULT_MTX33 0x1a
#define GX_DISPSTAT_VBLANK_IRQ 0x0008
#define GX_DISPCNT_MODE_MASK 0x30000
#define GX_DISPCNT_MODE_SHIFT 16
#define GX_DISPCNT_MODE_OFF 0
#define GX_DISPCNT_MODE_GRAPHICS 1
#define INT_TO_Q12(x) ((x) << 12)

enum {
    VRAM_BANK_BIT_NONE = 0,
    VRAM_BANK_BIT_A = 0x1,
    VRAM_BANK_BIT_B = 0x2,
    VRAM_BANK_BIT_C = 0x4,
    VRAM_BANK_BIT_D = 0x8,
    VRAM_BANK_BIT_E = 0x10,
    VRAM_BANK_BIT_F = 0x20,
    VRAM_BANK_BIT_G = 0x40,
    VRAM_BANK_BIT_H = 0x80,
    VRAM_BANK_BIT_I = 0x100
};

u32 resetBankForX_(u16 *group);
void GX_SetBankForSubOBJExtPltt(u32 subObjExtPltt);
void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt);
void GX_SetBankForSubOBJ(s32 subObj);
void GX_SetBankForSubBG(s32 subBg);
void GX_SetBankForLCDC(u32 lcdc);
void GX_SetBankForTexPltt(s32 texPltt);
void GX_SetBankForTex(s32 tex);
void GX_SetBankForOBJExtPltt(s32 objExtPltt);
void GX_SetBankForBGExtPltt(s32 bgExtPltt);
void GX_SetBankForOBJ(s32 obj);
void GX_SetBankForBG(s32 bg);
void GX_VRAMCNT_SetLCDC_(u32 lcdc);
void G2x_SetBlendAlpha_(vu16 *reg, u32 plane1, int plane2, u32 ev1, int ev2);
void G3_LoadMtx43(const void *mtx);
