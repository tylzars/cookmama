#include "code_0207705c.h"

// non-matching: regs, order: 2 words differ (first +0x18)
void func_0207705c(s32 a0) {
    u16 v1;
    s32 v2;

    v1 = 0;
    *(s32 *) ((u8 *) a0 + 4) += a0;
    if ((u32) * (u16 *) ((u8 *) a0) <= 0) {
        return;
    }
    do {
        v2 = *(s32 *) ((u8 *) a0 + 4);
        *(s32 *) ((u8 *) v2 + (v1 << 2)) = a0 + *(s32 *) ((u8 *) v2 + (v1 << 2));
        v1++;
    } while (v1 < (u32) * (u16 *) ((u8 *) a0));
}
