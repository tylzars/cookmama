#include "code_020014f0.h"
#include "code_020012c0.h"
#include "code_020015b0.h"
#include "registers.h"

u32 func_0200158c(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x40000000;
    return resetBankForX_(&data_020c2b56);
}

u32 func_02001568(void) {
    reg_GX_DISPCNT = reg_GX_DISPCNT & -0x80000001;
    return resetBankForX_(&data_020c2b58);
}

u32 func_02001554(void) {
    return resetBankForX_(&data_020c2b50);
}

u32 func_02001540(void) {
    return resetBankForX_(&data_020c2b52);
}

s32 func_02001518(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0x40000000;
    return resetBankForX_(&data_020c2b5e);
}

s32 func_020014f0(void) {
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & -0x80000001;
    return resetBankForX_(&data_020c2b60);
}
