#include "main/code_02027b44.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201e4c8.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_0202750c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: regs: 1 word differs (first +0x48)
s32 func_02027f38(struct Unk0201e4c8 *a0) {
    struct Unk020194f4Y *v1;
    s32 v2;
    s32 v3;

    v1 = func_0201955c(0);
    v2 = 0;
    if (v1->mUnk_00[0].mUnk_00 != -1) {
        v3 = data_020d4f14[a0->mUnk_24 + (data_020d4f08 << 2)];
        do {
            if (v1->mUnk_00[v2].mUnk_04 == v3) {
                return v2;
            }
            v2++;
        } while (v1->mUnk_00[v2].mUnk_00 != -1);
    }
    return 0;
}

s32 func_02027ee8(s32 a0) {
    struct Unk020194f4Y *v1;
    s32 v2;

    v1 = func_0201955c(0);
    v2 = 0;
    if (v1->mUnk_00[0].mUnk_00 != -1) {
        do {
            if (a0 == v1->mUnk_00[v2].mUnk_04) {
                return v2;
            }
            v2++;
        } while (v1->mUnk_00[v2].mUnk_00 != -1);
    }
    return 0;
}

// non-matching: size, frame: 12 bytes larger (0xdc vs 0xd0); 33 words differ (first +0x0)
s32 func_02027e18(void) {
    s32 v1;
    struct Unk02027e18Z *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk02027e18Z *v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0201943c();
    func_02019758(0);
    func_0202f7e0();
    v2 = func_0201955c(0);
    v3 = data_020d4ef4;
    if (v3 != 0) {
        return v3;
    }
    func_020537c4(data_020d4f14, 0, 0xa2);
    v4 = 0;
    data_020d4ef0 = v4;
    if (v1 > 0) {
        do {
            v5 = data_020d4ef0;
            v6 = &v2[func_020193bc(v4 + 1)];
            v4++;
            ((u16 *) data_020d4f14)[v5] = v6->mUnk_04;
            data_020d4ef0 = v5 + 1;
        } while (v4 < v1);
    }
    v7 = data_020d4ef0;
    v8 = v7 / 4;
    v9 = v7 % 4;
    data_020d4eec = v8;
    if (v9 != 0) {
        v9 = v8 + 1;
        data_020d4eec = v9;
    }
    return v9;
}

void *func_02027e0c(void) {
    return data_020d51c0;
}

void func_02027d70(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d4c74 = 0;
    data_020d4c6c = 0;
    func_0202ed64();
    func_02027c80();
    func_02027b44();
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0202750c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02027d30;
    v1->mUnk_14 = (s32(*)()) func_02027cf0;
    func_0202c1a0(1);
    data_020d4c6c = func_020263d4();
}

void func_02027d30(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    if (data_020d4c74 == 0) {
        return;
    }
    func_0202ed64();
    v1->mUnk_1c = data_020d4c74;
    v1->mUnk_00 = (s32(*)()) func_0202f834;
}

void func_02027cf0(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d4c78;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

s32 func_02027c80(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x1f00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 7, 0xa);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x1f00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: regs, order: 8 words differ (first +0x8)
void func_02027bac(s32 a0) {
    s32 v1;
    s32 v2;
    u8 b4[224];

    v1 = (s32) b4;
    for (v2 = 0xe; v2 != 0; v2--) {
        *(struct Unk02027bacZ *) ((u8 *) v1) = *(struct Unk02027bacZ *) ((u8 *) data_020815a4);
    }
    func_0202e4c4((void *) (a0 * 0x1c + (s32) b4), 0);
    if (a0 == 7) {
        func_0202e404(0, 2, 4, 8, (void *) ((s32) data_020af340));
        return;
    }
    if (a0 == 4) {
        func_0202e404(0, 1, 1, 8, (void *) ((s32) data_020af364));
        return;
    }
    if (a0 != 5) {
        return;
    }
    func_0202e404(0, 1, 1, 8, (void *) ((s32) data_020af388));
}

// non-matching: size, frame: 24 bytes larger (0x80 vs 0x68); 22 words differ (first +0x4)
void func_02027b44(void) {
    s32 v5;
    struct Unk020226d0 *v4;
    struct Unk020d34c4 *v3;
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    for (v2 = 0xf; v2 != 0; v2--) {
        v1->mUnk_00 = data_02081684.mUnk_00;
    }
    v3 = &data_020d4c78;
    v4 = &b0;
    v5 = 0;
    do {
        func_0202e0b8(v4, v3);
        v5++;
        v3++;
        v4++;
    } while (v5 < 6);
    func_0202e38c(3);
}
