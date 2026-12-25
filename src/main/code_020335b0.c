#include "main/code_020335b0.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02032a5c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02033ec8(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x53; v1++) {
        ((s32 *) data_0210b8ac)[v1] = 0;
    }
    func_02034174();
    func_02033d30();
}

s32 func_02033e20(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02033e20Z *) ((u8 *) b4) = *(struct Unk02033e20Z *) ((u8 *) data_02081df8);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b45c4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xd4 vs 0xbc); 26 words differ (first +0x0)
void func_02033d64(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];
    u8 b200[40];

    v1 = &b0;
    for (v2 = 0xf; v2 != 0; v2--) {
        v1->mUnk_00 = data_02081e30.mUnk_00;
    }
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_0210b87c->mUnk_02);
    func_0202e0b8(&b0, &data_0210b9f8);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_0210ba60);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210bac8);
    func_0202e0b8((struct Unk020226d0 *) b160, &data_0210bb98);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_0210bc00);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210bb30);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02033d30(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210b9f8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 4 bytes larger (0xf4 vs 0xf0); 43 words differ (first +0x10)
void func_02033c40(void) {
    struct Unk02033c40Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    func_020197fc();
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_28 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = v2;
    v1->mUnk_32 = 2;
    v1->mUnk_34 = v1->mUnk_32;
    v1->mUnk_36 = v2;
    v1->mUnk_38 = data_0210b87c->mUnk_00;
    v1->mUnk_3e = data_0210b87c->mUnk_0c;
    v1->mUnk_3a = v2;
    v1->mUnk_44 = v2;
    v1->mUnk_46 = v2;
    v1->mUnk_3c = data_0210b878->mUnk_00 + 1;
    v1->mUnk_40 = data_0210b87c->mUnk_06;
    v1->mUnk_42 = data_0210b87c->mUnk_06;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210b884 + v3) = 0;
    } while (v2 < 0x14);
    func_02033b1c();
    func_020335b0();
    func_02034394(&data_0210b9f8, data_0210bc00);
    func_0202f564((s32(*)()) func_0206e510, 0x15);
    v1->mUnk_00 = (s32(*)()) func_02033c10;
}

void func_02033c10(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x2e);
    *v1 = (s32(*)()) func_02032a5c;
}

struct Unk0210bc6c *func_02033b1c(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210bc00);
    v2 = func_0202b024(4, data_0210bb30, 0, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_a8 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210bb30, 1, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_ac = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210bb30, -1, 0, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_04 = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_00 = v5;
    return func_0202b014(v5, 0x14, 0xa8, 0);
}

// non-matching: size: 8 bytes larger (0x574 vs 0x56c); 108 words differ (first +0x224)
void func_020335b0(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk020b21c4 *v18;
    struct Unk0210bc6c *v19;
    struct Unk020b21c4 *v20;
    s32 v21;
    s32 v22;
    struct Unk021139dc *v23;
    s32 v24;
    struct Unk020b21c4 *v25;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v29;

    v1 = data_0210b87c->mUnk_04;
    v2 = v1 != 2 ? 0 : 0x10;
    if (v1 == 0) {
        v6 = func_0202b024(1, &data_0210b9f8, 4, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v6;
        func_0202b014(v6, 0x81, 0x3f, 3);
        v7 = func_0202b024(1, &data_0210b9f8, 3, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b4 = v7;
        func_0202b014(v7, 0x81, 0x3f, 0x28);
    } else if (v1 == 1) {
        v3 = func_0202b024(1, &data_0210b9f8, 2, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v3;
        func_0202b014(v3, 0x81, 0x47, 0x28);
    } else {
        v4 = func_0202b024(1, &data_0210bac8, 2, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v4;
        func_0202b014(v4, 0x81, 0x3f, 3);
        v5 = func_0202b024(1, &data_0210bac8, 1, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b4 = v5;
        func_0202b014(v5, 0x81, 0x3f, 0x28);
    }
    v8 = func_0202b024(1, &data_0210b9f8, 1, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_d8 = v8;
    func_0202b014(v8, 0xb4, 0xb3, 3);
    v9 = func_0202b024(1, &data_0210b9f8, 0, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_dc = v9;
    func_0202b014(v9, 0x98, 0xb4, 2);
    v10 = func_0202b024(1, &data_0210b9f8, 9, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_148 = v10;
    func_0202b014(v10, -0x32, 0x9f, 1);
    v11 = func_0202b024(1, &data_0210b9f8, -1, 8, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b8 = v11;
    func_0202b014(v11, 0x74, 0x77, 2);
    v12 = func_0202b024(1, &data_0210b9f8, -1, 8, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_bc = v12;
    func_0202b014(v12, 0x8e, 0x77, 2);
    v13 = func_0202b024(1, &data_0210b9f8, -1, 0xb, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c0 = v13;
    func_0202b014(v13, 0x60, 0x63, 0x29);
    v14 = func_0202b024(1, &data_0210b9f8, -1, 0xb, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c4 = v14;
    func_0202b014(v14, 0xa2, 0x63, 0x29);
    v15 = func_0202b024(1, &data_0210b9f8, -1, 8, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c8 = v15;
    func_0202b014(v15, 0x74, 0x54, 0x29);
    v16 = func_0202b024(1, &data_0210b9f8, -1, 0xb, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_cc = v16;
    func_0202b014(v16, 0x8e, 0x54, 0x29);
    v17 = func_0202b024(1, data_0210ba60, 3, -1, 0);
    v18 = data_0210b87c;
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_138 = v17;
    if (v18->mUnk_04 == 1) {
        func_0202b014(v17, 0x81, 0x5b, 0x27);
    } else {
        func_0202b014(v17, 0x81, (s16) (v2 + 0x3f), 0x27);
    }
    v19 = func_0202b024(1, data_0210ba60, 0x10, -1, 0);
    v20 = data_0210b87c;
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_e0 = v19;
    func_0202b014(v19, 0x81, (s16) (v20->mUnk_08 + 0x2b + v2), 0x22);
    v21 = data_0210b874;
    if (v21 != 1 && v21 != 0x16) {
        for (v22 = 0; v22 < 6; v22++) {
            v23 = func_0206eab8();
            v24 = v22 + 0x39;
            v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v24] =
                func_0202b024(1, data_0210ba60, -1, (u16) ((u32) ((v23->mUnk_00 >> 0x10) * 3) >> 0x10) + 4, 0);
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v24]->mUnk_0a = 0x24;
            func_020324b4(v24);
        }
        func_02037748(data_0210b8ac, 6, 0x39, 0x19);
    }
    v25 = data_0210b87c;
    v26 = 0;
    if ((s16) v25->mUnk_0a * 3 > 0) {
        v27 = -1;
        do {
            v28 = v26 + 0x3f;
            v29 = v26 / 3;
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28] =
                func_0202b024(1, data_0210ba60, v27, (v29 + v25->mUnk_06) * 3 + 0xb, 0);
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28]->mUnk_0a = 5;
            if (v29 >= data_0210b87c->mUnk_0c) {
                (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28]->mUnk_06 = -0x64;
            } else {
                func_020324b4(v28);
            }
            v25 = data_0210b87c;
            v26++;
        } while (v26 < (s16) v25->mUnk_0a * 3);
    }
    func_02032410((s16) v25->mUnk_0c * 3);
}
