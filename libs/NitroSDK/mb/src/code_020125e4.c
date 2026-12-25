#include "code_020125e4.h"

extern Unk020125e4B *p_mbi_param;

s32 MBi_GetGgid(void) {
    return p_mbi_param->mParentParameter.mGgid;
}

u16 MBi_GetTgid(void) {
    return p_mbi_param->mParentParameter.mTgid;
}

u8 MBi_GetAttribute(void) {
    Unk020125e4B *a;

    a = p_mbi_param;
    return (a->mParentParameter.mEntryFlag != 0 ? 1 : 0) | (a->mParentParameter.mMultiBootFlag != 0 ? 2 : 0) | (a->mParentParameter.mKsFlag != 0 ? 4 : 0) |
           (a->mParentParameter.mCsFlag != 0 ? 8 : 0);
}
