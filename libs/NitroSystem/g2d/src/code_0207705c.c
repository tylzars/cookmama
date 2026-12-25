#include "code_0207705c.h"

void func_0207705c(Unk0207705c *a0) {
    u16 v1;

    a0->mUnk_04 = (void **) ((u8 *) a0->mUnk_04 + (u32) a0);
    for (v1 = 0; v1 < a0->mUnk_00; v1++) {
        a0->mUnk_04[v1] = (u8 *) a0 + (u32) a0->mUnk_04[v1];
    }
}
