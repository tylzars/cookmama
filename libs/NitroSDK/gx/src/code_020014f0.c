#include "code_020014f0.h"
#include "code_020012c0.h"
#include "code_020015b0.h"

u32 func_0200158c(void) {
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x40000000;
    return resetBankForX_((u16 *) data_020c2b56);
}

u32 func_02001568(void) {
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & -0x80000001;
    return resetBankForX_((u16 *) data_020c2b58);
}

u32 func_02001554(void) {
    return resetBankForX_((u16 *) data_020c2b50);
}

u32 func_02001540(void) {
    return resetBankForX_((u16 *) data_020c2b52);
}

s32 func_02001518(void) {
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x40000000;
    return resetBankForX_((u16 *) data_020c2b5e);
}

s32 func_020014f0(void) {
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & -0x80000001;
    return resetBankForX_((u16 *) data_020c2b60);
}
