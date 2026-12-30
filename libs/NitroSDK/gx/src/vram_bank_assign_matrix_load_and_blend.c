#include "vram_bank_disable.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "vram_bank_state_init.h"
#include "geometry_fifo_block_send.h"

// Sends the load 4x3 matrix command and the 12 words of mtx to the geometry FIFO.
void G3_LoadMtx43(const void *mtx) {
    reg_G3X_GXFIFO = 0x17;
    GX_SendFifo48B(mtx, &reg_G3X_GXFIFO);
}

// Writes the alpha blend control word: the first and second planes, then the two blend coefficients.
void G2x_SetBlendAlpha_(vu16 *reg, u32 plane1, int plane2, u32 ev1, int ev2) {
    *(vu32 *) reg = (plane1 | 0x40 | (plane2 << 8)) | ((ev1 | (ev2 << 8)) << 16);
}

void GX_VRAMCNT_SetLCDC_(u32 lcdc) {
    if (lcdc & VRAM_BANK_BIT_A) {
        reg_GX_VRAMCNT_A = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_B) {
        reg_GX_VRAMCNT_B = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_C) {
        reg_GX_VRAMCNT_C = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_D) {
        reg_GX_VRAMCNT_D = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_E) {
        reg_GX_VRAMCNT_E = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_F) {
        reg_GX_VRAMCNT_F = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_G) {
        reg_GX_VRAMCNT_G = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_H) {
        reg_GX_VRAMCNT_H = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_I) {
        reg_GX_VRAMCNT_I = 0x80;
    }
}

void GX_SetBankForBG(s32 bg) {
    u16 prevBg = gVramBankMasks.mBg;
    u16 prevLcdc = gVramBankMasks.mLcdc;

    gVramBankMasks.mLcdc = ~bg & (prevLcdc | prevBg);
    gVramBankMasks.mBg = bg;
    switch (bg) {
        case VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x81;
            break;
        case VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x89;
        case VRAM_BANK_BIT_C:
            reg_GX_VRAMCNT_C = 0x81;
            break;
        case VRAM_BANK_BIT_B | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x91;
        case VRAM_BANK_BIT_B | VRAM_BANK_BIT_C:
            reg_GX_VRAMCNT_C = 0x89;
        case VRAM_BANK_BIT_B:
            reg_GX_VRAMCNT_B = 0x81;
            break;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x99;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_C:
            reg_GX_VRAMCNT_C = 0x91;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B:
            reg_GX_VRAMCNT_B = 0x89;
        case VRAM_BANK_BIT_A:
            reg_GX_VRAMCNT_A = 0x81;
            break;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_A = 0x81;
            reg_GX_VRAMCNT_B = 0x89;
            reg_GX_VRAMCNT_D = 0x91;
            break;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x91;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_C:
            reg_GX_VRAMCNT_A = 0x81;
            reg_GX_VRAMCNT_C = 0x89;
            break;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_A = 0x81;
            reg_GX_VRAMCNT_D = 0x89;
            break;
        case VRAM_BANK_BIT_B | VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_B = 0x81;
            reg_GX_VRAMCNT_D = 0x89;
            break;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x99;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x91;
        case VRAM_BANK_BIT_E:
            reg_GX_VRAMCNT_E = 0x81;
            break;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x91;
            reg_GX_VRAMCNT_E = 0x81;
            break;
        case VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x89;
        case VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x81;
            break;
        case VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x81;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForOBJ(s32 obj) {
    gVramBankMasks.mLcdc = ~obj & (gVramBankMasks.mLcdc | gVramBankMasks.mObj);
    gVramBankMasks.mObj = obj;
    switch (obj) {
        case VRAM_BANK_BIT_NONE:
            break;
        case VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x82;
            break;
        case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B:
            reg_GX_VRAMCNT_B = 0x8a;
        case VRAM_BANK_BIT_A:
            reg_GX_VRAMCNT_A = 0x82;
            break;
        case VRAM_BANK_BIT_B:
            reg_GX_VRAMCNT_B = 0x82;
            break;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x9a;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x92;
        case VRAM_BANK_BIT_E:
            reg_GX_VRAMCNT_E = 0x82;
            break;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x92;
            reg_GX_VRAMCNT_E = 0x82;
            break;
        case VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x8a;
        case VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x82;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForBGExtPltt(s32 bgExtPltt) {
    gVramBankMasks.mLcdc = ~bgExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mBgExtPltt);
    gVramBankMasks.mBgExtPltt = bgExtPltt;
    switch (bgExtPltt) {
        case VRAM_BANK_BIT_NONE:
            reg_GX_DISPCNT &= ~0x40000000;
            break;
        case VRAM_BANK_BIT_E:
            reg_GX_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_E = 0x84;
            break;
        case VRAM_BANK_BIT_G:
            reg_GX_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_G = 0x8c;
            break;
        case VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x8c;
        case VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x84;
            reg_GX_DISPCNT |= 0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForOBJExtPltt(s32 objExtPltt) {
    gVramBankMasks.mLcdc = ~objExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mObjExtPltt);
    gVramBankMasks.mObjExtPltt = objExtPltt;
    switch (objExtPltt) {
        case VRAM_BANK_BIT_F:
            reg_GX_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_F = 0x85;
            break;
        case VRAM_BANK_BIT_G:
            reg_GX_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_G = 0x85;
            break;
        case VRAM_BANK_BIT_NONE:
            reg_GX_DISPCNT &= ~0x80000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForTex(s32 tex) {
    gVramBankMasks.mLcdc = ~tex & (gVramBankMasks.mLcdc | gVramBankMasks.mTex);
    gVramBankMasks.mTex = tex;
    if (tex == 0) {
        reg_G3X_DISP3DCNT &= 0xcffe;
    } else {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 1;
        switch (tex) {
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_C:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_C = 0x8b;
                break;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_D = 0x8b;
                break;
            case VRAM_BANK_BIT_B | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_B = 0x83;
                reg_GX_VRAMCNT_D = 0x8b;
                break;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_B = 0x8b;
                reg_GX_VRAMCNT_D = 0x93;
                break;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_C = 0x8b;
                reg_GX_VRAMCNT_D = 0x93;
                break;
            case VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_D = 0x83;
                break;
            case VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_D = 0x8b;
            case VRAM_BANK_BIT_C:
                reg_GX_VRAMCNT_C = 0x83;
                break;
            case VRAM_BANK_BIT_B | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_D = 0x93;
            case VRAM_BANK_BIT_B | VRAM_BANK_BIT_C:
                reg_GX_VRAMCNT_C = 0x8b;
            case VRAM_BANK_BIT_B:
                reg_GX_VRAMCNT_B = 0x83;
                break;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_C | VRAM_BANK_BIT_D:
                reg_GX_VRAMCNT_D = 0x9b;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B | VRAM_BANK_BIT_C:
                reg_GX_VRAMCNT_C = 0x93;
            case VRAM_BANK_BIT_A | VRAM_BANK_BIT_B:
                reg_GX_VRAMCNT_B = 0x8b;
            case VRAM_BANK_BIT_A:
                reg_GX_VRAMCNT_A = 0x83;
                break;
        }
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForTexPltt(s32 texPltt) {
    gVramBankMasks.mLcdc = ~texPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mTexPltt);
    gVramBankMasks.mTexPltt = texPltt;
    switch (texPltt) {
        case VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x83;
            break;
        case VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x8b;
        case VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x83;
            break;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F | VRAM_BANK_BIT_G:
            reg_GX_VRAMCNT_G = 0x9b;
        case VRAM_BANK_BIT_E | VRAM_BANK_BIT_F:
            reg_GX_VRAMCNT_F = 0x93;
        case VRAM_BANK_BIT_E:
            reg_GX_VRAMCNT_E = 0x83;
            break;
        case VRAM_BANK_BIT_NONE:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForLCDC(u32 lcdc) {
    gVramBankMasks.mLcdc |= lcdc;
    GX_VRAMCNT_SetLCDC_(lcdc);
}

void GX_SetBankForSubBG(s32 subBg) {
    gVramBankMasks.mLcdc = ~subBg & (gVramBankMasks.mLcdc | gVramBankMasks.mSubBg);
    gVramBankMasks.mSubBg = subBg;
    switch (subBg) {
        case VRAM_BANK_BIT_NONE:
            break;
        case VRAM_BANK_BIT_C:
            reg_GX_VRAMCNT_C = 0x84;
            break;
        case VRAM_BANK_BIT_H | VRAM_BANK_BIT_I:
            reg_GX_VRAMCNT_I = 0x81;
        case VRAM_BANK_BIT_H:
            reg_GX_VRAMCNT_H = 0x81;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForSubOBJ(s32 subObj) {
    gVramBankMasks.mLcdc = ~subObj & (gVramBankMasks.mLcdc | gVramBankMasks.mSubObj);
    gVramBankMasks.mSubObj = subObj;
    switch (subObj) {
        case VRAM_BANK_BIT_NONE:
            break;
        case VRAM_BANK_BIT_I:
            reg_GX_VRAMCNT_I = 0x82;
            break;
        case VRAM_BANK_BIT_D:
            reg_GX_VRAMCNT_D = 0x84;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt) {
    gVramBankMasks.mLcdc = ~subBgExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mSubBgExtPltt);
    gVramBankMasks.mSubBgExtPltt = subBgExtPltt;
    switch (subBgExtPltt) {
        case VRAM_BANK_BIT_H:
            reg_GXS_DB_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_H = 0x82;
            break;
        case VRAM_BANK_BIT_NONE:
            reg_GXS_DB_DISPCNT &= ~0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForSubOBJExtPltt(u32 subObjExtPltt) {
    gVramBankMasks.mLcdc = (gVramBankMasks.mLcdc | gVramBankMasks.mSubObjExtPltt) & ~subObjExtPltt;
    gVramBankMasks.mSubObjExtPltt = subObjExtPltt;
    if (subObjExtPltt != 0) {
        if (subObjExtPltt == VRAM_BANK_BIT_I) {
            reg_GXS_DB_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_I = 0x83;
        }
    } else {
        reg_GXS_DB_DISPCNT &= ~0x80000000;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

u32 resetBankForX_(u16 *group) {
    u16 banks;

    banks = *group;
    *group = 0;
    gVramBankMasks.mLcdc |= banks;
    GX_VRAMCNT_SetLCDC_(banks);
    return banks;
}
