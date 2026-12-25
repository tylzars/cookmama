#include "code_020097ac.h"
#include "code_02008ea4.h"
#include "code_02009990.h"

s32 func_02009818(void *a0, void *a1, s32 a2) {
    return func_02009aa8(a0, a1, a2, 0);
}

// non-matching: regs: 10 words differ (first +0x20)
s32 func_020097ac(struct Unk020098f8 *a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;

    switch (a2) {
        case 0:
            v1 = a1 + a0->mUnk_24;
            break;
        case 1:
            v1 = a1 + a0->mUnk_2c;
            break;
        case 2:
            v1 = a1 + a0->mUnk_28;
            break;
        default:
            return 0;
    }
    v2 = a0->mUnk_24;
    if (v1 < v2) {
        v1 = v2;
    }
    v3 = a0->mUnk_28;
    if (v1 > v3) {
        v1 = v3;
    }
    a0->mUnk_2c = v1;
    return 1;
}
