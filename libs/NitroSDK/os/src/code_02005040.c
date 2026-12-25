#include "code_02005040.h"
#include "code_02004850.h"

struct Unk020050c4 *func_020050c4(struct Unk020054b8 *a0) {
    struct Unk020050c4 *v1;
    struct Unk020050c4 *v2;

    v1 = a0->mUnk_00;
    if (v1) {
        v2 = v1->mUnk_80;
        a0->mUnk_00 = v2;
        if (v2) {
            v2->mUnk_7c = 0;
        } else {
            a0->mUnk_04 = 0;
            v1->mUnk_78 = 0;
        }
    }
    return v1;
}

// non-matching: size: 24 bytes larger (0x6c vs 0x54); 8 words differ (first +0x24)
struct Unk0200563c *func_02005070(struct Unk02005070 *a0, struct Unk0200563c *a1) {
    struct Unk0200563c *v1;
    struct Unk0200563c *v2;
    struct Unk0200563c *v3;
    struct Unk0200563c *v4;

    v1 = a0->mUnk_00;
    v2 = v1;
    if (v1) {
        do {
            v3 = v2->mUnk_80;
            if (v2 == a1) {
                v4 = v2->mUnk_7c;
                if (v1 == v2) {
                    a0->mUnk_00 = v3;
                    if (a0->mUnk_04 == v2) {
                        a0->mUnk_04 = v4;
                        break;
                    }
                    v3->mUnk_7c = v4;
                    break;
                }
                v4->mUnk_80 = v3;
                if (a0->mUnk_04 == v2) {
                    a0->mUnk_04 = v4;
                    break;
                }
                v3->mUnk_7c = v4;
                break;
            }
            v2 = v3;
        } while (v3);
    }
    return v2;
}

struct Unk020054b8 *func_02005040(struct Unk02005040 *a0) {
    struct Unk020054b8 *v1;
    struct Unk020054b8 *v2;

    v1 = a0->mUnk_00;
    if (v1) {
        v2 = v1->mUnk_10;
        a0->mUnk_00 = v2;
        if (v2) {
            v2->mUnk_14 = 0;
        } else {
            a0->mUnk_04 = 0;
        }
    }
    return v1;
}
