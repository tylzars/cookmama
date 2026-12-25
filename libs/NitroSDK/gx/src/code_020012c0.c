#include "code_020012c0.h"
#include "code_0200140c.h"
#include "registers.h"

u16 data_020c2b50;
u16 data_020c2b52;
u16 data_020c2b56;
u16 data_020c2b58;
u16 data_020c2b5e;
u16 data_020c2b60;

u16 data_020c2b4a;
u16 data_020c2b4c;
u16 data_020c2b4e;
u16 data_020c2b54;
u16 data_020c2b5a;
u16 data_020c2b5c;

s32 GX_DisableBankForBG(void) {
    return disableBankForX_(&data_020c2b4a);
}

s32 GX_DisableBankForOBJ(void) {
    return disableBankForX_(&data_020c2b4c);
}

s32 GX_DisableBankForBGExtPltt(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x40000000;
    return disableBankForX_(&data_020c2b56);
}

s32 GX_DisableBankForOBJExtPltt(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & -0x80000001;
    return disableBankForX_(&data_020c2b58);
}

s32 GX_DisableBankForTex(void) {
    return disableBankForX_(&data_020c2b50);
}

s32 GX_DisableBankForTexPltt(void) {
    return disableBankForX_(&data_020c2b52);
}

s32 GX_DisableBankForClearImage(void) {
    return disableBankForX_(&data_020c2b54);
}

s32 GX_DisableBankForARM7(void) {
    return disableBankForX_(&data_020c2b4e);
}

s32 GX_DisableBankForLCDC(void) {
    return disableBankForX_(&gVramBankMasks.mLcdc);
}

s32 GX_DisableBankForSubBG(void) {
    return disableBankForX_(&data_020c2b5a);
}

s32 GX_DisableBankForSubOBJ(void) {
    return disableBankForX_(&data_020c2b5c);
}

s32 GX_DisableBankForSubBGExtPltt(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0x40000000;
    return disableBankForX_(&data_020c2b5e);
}

s32 GX_DisableBankForSubOBJExtPltt(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & -0x80000001;
    return disableBankForX_(&data_020c2b60);
}
