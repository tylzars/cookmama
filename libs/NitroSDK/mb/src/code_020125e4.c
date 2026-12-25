#include "code_020125e4.h"
#include "multiboot_communication.h"

extern MBiParam *p_mbi_param;

s32 MBi_GetGgid(void) {
    return p_mbi_param->mGgid;
}

u16 MBi_GetTgid(void) {
    return p_mbi_param->mTgid;
}

u8 MBi_GetAttribute(void) {
    MBiParam *a;

    a = p_mbi_param;
    return (a->mEntryFlag != 0 ? 1 : 0) | (a->mMultiBootFlag != 0 ? 2 : 0) | (a->mKsFlag != 0 ? 4 : 0) |
           (a->mCsFlag != 0 ? 8 : 0);
}
