#include "code_020097ac.h"
#include "code_02008ea4.h"
#include "code_02009990.h"

s32 func_02009818(void *a0, void *a1, s32 a2) {
    return func_02009aa8(a0, a1, a2, 0);
}

s32 func_020097ac(FSFile *a0, s32 a1, s32 a2) {
    switch (a2) {
        case 0:
            a1 += a0->mProp.p.mUnk_04;
            break;
        case 1:
            a1 += a0->mPosition;
            break;
        case 2:
            a1 += a0->mProp.p.mUnk_08;
            break;
        default:
            return 0;
    }
    if (a1 < a0->mProp.p.mUnk_04) {
        a1 = a0->mProp.p.mUnk_04;
    }
    if (a1 > a0->mProp.p.mUnk_08) {
        a1 = a0->mProp.p.mUnk_08;
    }
    a0->mPosition = a1;
    return 1;
}
