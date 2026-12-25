#include "code_020012c0.h"
#include "code_0200140c.h"

s32 func_020013f8(void) {
    return disableBankForX_((u16 *) data_020c2b4a);
}

s32 func_020013e4(void) {
    return disableBankForX_((u16 *) data_020c2b4c);
}

s32 func_020013c0(void) {
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x40000000;
    return disableBankForX_((u16 *) data_020c2b56);
}

s32 func_0200139c(void) {
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & -0x80000001;
    return disableBankForX_((u16 *) data_020c2b58);
}

s32 func_02001388(void) {
    return disableBankForX_((u16 *) data_020c2b50);
}

s32 func_02001374(void) {
    return disableBankForX_((u16 *) data_020c2b52);
}

s32 func_02001360(void) {
    return disableBankForX_((u16 *) data_020c2b54);
}

s32 func_0200134c(void) {
    return disableBankForX_((u16 *) data_020c2b4e);
}

s32 func_02001338(void) {
    return disableBankForX_((u16 *) (&gVramBankMasks));
}

s32 func_02001324(void) {
    return disableBankForX_((u16 *) data_020c2b5a);
}

s32 func_02001310(void) {
    return disableBankForX_((u16 *) data_020c2b5c);
}

s32 func_020012e8(void) {
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x40000000;
    return disableBankForX_((u16 *) data_020c2b5e);
}

s32 func_020012c0(void) {
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & -0x80000001;
    return disableBankForX_((u16 *) data_020c2b60);
}
