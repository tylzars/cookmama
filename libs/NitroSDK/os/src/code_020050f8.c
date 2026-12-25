#include "code_020050f8.h"
#include "code_02004850.h"
#include "code_02004b18.h"

void func_020050f8(struct Unk020050f8 *a0, struct Unk0200563c *a1) {
    struct Unk0200563c *v1;
    struct Unk0200563c *v2;
    struct Unk0200563c *v3;

    for (v1 = a0->mUnk_00; v1 && v1->mUnk_70 <= a1->mUnk_70; v1 = v1->mUnk_80) {
        if (v1 == a1) {
            return;
        }
    }
    if (!v1) {
        v2 = a0->mUnk_04;
        if (!v2) {
            a0->mUnk_00 = a1;
        } else {
            v2->mUnk_80 = a1;
        }
        a1->mUnk_7c = v2;
        a1->mUnk_80 = 0;
        a0->mUnk_04 = a1;
        return;
    }
    v3 = v1->mUnk_7c;
    if (!v3) {
        a0->mUnk_00 = a1;
    } else {
        v3->mUnk_80 = a1;
    }
    a1->mUnk_7c = v3;
    a1->mUnk_80 = v1;
    v1->mUnk_7c = a1;
}
