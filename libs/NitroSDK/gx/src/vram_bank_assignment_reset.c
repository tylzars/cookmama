#include "vram_bank_assignment_reset.h"
#include "vram_bank_disable.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "registers.h"

u32 GX_ResetBankForBGExtPltt(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mBgExtPltt);
}

u32 GX_ResetBankForOBJExtPltt(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & -0x80000001;
    return resetBankForX_(&gVramBankMasks.mObjExtPltt);
}

u32 GX_ResetBankForTex(void) {
    return resetBankForX_(&gVramBankMasks.mTex);
}

u32 GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&gVramBankMasks.mTexPltt);
}

s32 GX_ResetBankForSubBGExtPltt(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mSubBgExtPltt);
}

s32 GX_ResetBankForSubOBJExtPltt(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & -0x80000001;
    return resetBankForX_(&gVramBankMasks.mSubObjExtPltt);
}
