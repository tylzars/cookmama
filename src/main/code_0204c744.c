#include "main/code_0204c744.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204ba60.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size, frame: 8 bytes larger (0x548 vs 0x540); 81 words differ (first +0x134)
void func_0204cec4(void) {
    struct Unk0204cec4Z *v1;
    struct Unk0211399c *v2;
    struct Unk020d3328 *v3;
    s32 v4;
    s32 v5;
    struct Unk0204cec4W *v6;
    struct Unk0204cec4W *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    struct Unk0210bc6c *v23;
    struct Unk0210bc6c *v24;
    s32 v25;
    s32 v26;
    struct Unk0204cec4U *v27;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_2e >= data_020ba4ce[data_021100d0].mUnk_00 && data_021100c8->mUnk_16 != 4) {
        func_0203773c(0);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0204c9b8;
        return;
    }
    if (v1->mUnk_30 == 0 && func_02038374() == 2) {
        v3 = data_021100c8;
        if (v3->mUnk_16 == 4) {
            v3->mUnk_30.mUnk_02 = v1->mUnk_2e;
            data_021100c8->mUnk_30.mUnk_04 = 1;
            func_0203773c(0);
        } else {
            v4 = data_020ba4ce[data_021100d0].mUnk_00;
            if (v1->mUnk_2e >= v4 / 2) {
                func_0203773c(1);
            } else {
                func_0203773c(2);
            }
        }
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0204c9b8;
        return;
    }
    v5 = 0;
    if (data_020ba4cc[data_021100d0].mUnk_00 > 0) {
        v6 = data_021100d4;
        v7 = v6;
        v8 = 0;
        v9 = 0;
        v10 = 0x77;
        while ((v6->mUnk_00 & 8) == 0) {
            v11 = v5 + 8;
            if (func_0202ac30(data_021100fc[v11], v9) != 0) {
                v1->mUnk_2c = v5;
                func_0202ec14(0x77);
                v1->mUnk_28 = v2->mUnk_00;
                v1->mUnk_24 = v1->mUnk_24 | 1;
                v6->mUnk_0c[v6->mUnk_0a ^ 1] = (s16) v6->mUnk_0c[v6->mUnk_0a ^ 1] + 2;
                v12 = data_020ba4cc[data_021100d0].mUnk_06 << 1;
                if ((s16) v6->mUnk_0c[v6->mUnk_0a ^ 1] > v12) {
                    v6->mUnk_0c[v7[(s16) v1->mUnk_2c].mUnk_0a ^ 1] = v12;
                }
                v13 = 0;
                do {
                    func_0202bfe4(data_021100fc[v6->mUnk_10 + 2], 0);
                    v14 = data_021100fc[v11];
                    func_0202b014(data_021100fc[v6->mUnk_10 + 2], v14->mUnk_06, v14->mUnk_08, 0x15);
                    v13++;
                    v15 = v6->mUnk_10 + 1;
                    v6->mUnk_10 = v15 % 6;
                } while (v13 < 2);
            }
            v5++;
            v6++;
            if (v5 < data_020ba4cc[data_021100d0].mUnk_00) {
                continue;
            }
            break;
        }
    }
    v16 = v1->mUnk_24;
    if ((v16 & 1) == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_24 = v16 & 0xfffe;
        return;
    }
    v17 = v1->mUnk_28;
    v18 = v2->mUnk_00;
    if (v17 + 0xa >= v18 || data_021100fc[v1->mUnk_2c + 8]->mUnk_06 > 0x80) {
        if (v18 >= v17 - 0xa) {
            return;
        }
        if (data_021100fc[v1->mUnk_2c + 8]->mUnk_06 < 0x80) {
            return;
        }
    }
    func_0202ec14(0x34);
    v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    v19 = (s16) v1->mUnk_2c * 0x14;
    *(s32 *) ((u8 *) data_021100d4 + v19) |= 8;
    v20 = v2->mUnk_00;
    v21 = v1->mUnk_28 + 0xa;
    if (v21 >= v20) {
        data_021100dc[(s16) v1->mUnk_2c].mUnk_00 = 2;
    } else {
        data_021100dc[(s16) v1->mUnk_2c].mUnk_00 = 4;
    }
    v22 = v1->mUnk_2c;
    if (data_021100dc[(s16) v22].mUnk_00 == 4) {
        v23 = data_021100fc[v22 + 8];
        if (v23->mUnk_06 == 0x80) {
            func_0202bfe4(v23, 0);
        } else {
            func_0202bfe4(v23, 3);
        }
    } else {
        v24 = data_021100fc[v22 + 8];
        if (v24->mUnk_06 == 0x80) {
            func_0202bfe4(v24, 2);
        } else {
            func_0202bfe4(v24, 1);
        }
    }
    v25 = v1->mUnk_2c;
    v26 =
        data_021100dc[v25].mUnk_00 == 2
            ? (data_021100e0[v25].mUnk_00[data_021100de[v25].mUnk_00] / data_020ba4d2[data_021100d0].mUnk_00 << 2) + 6
            : (data_021100e0[v25].mUnk_00[data_021100de[v25].mUnk_00] / data_020ba4d2[data_021100d0].mUnk_00 << 2) + 4;
    func_0202bfe4(data_021100fc[v25], v26);
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v27 = (struct Unk0204cec4U *) func_0202f564((s32(*)()) func_0204cc40, 0x15);
    v27->mUnk_24 = v1->mUnk_2c;
    v27->mUnk_1c = &v1->mUnk_24;
    v27->mUnk_20 = &v1->mUnk_2e;
    v27->mUnk_28 = &v1->mUnk_30;
}

// non-matching: pool, regs, order: 95 words differ (first +0x30)
void func_0204cc40(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;

    v1 = func_0202f368();
    v2 = (s32) data_021100d8;
    v3 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    (*(s32 *) ((u8 *) v2 + v3))++;
    v4 = *(s16 *) ((u8 *) v1 + 0x24);
    v5 = *(s32 *) ((u8 *) data_021100fc + (v4 + 8 << 2));
    v2 = *(s16 *) ((u8 *) data_021100dc + (s16) v4 * 0x14) == 4 ? 2 : -2;
    *(u16 *) ((u8 *) v5 + 6) = *(s16 *) ((u8 *) v5 + 6) + v2;
    v6 = *(s16 *) ((u8 *) v1 + 0x24);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_021100fc + (v6 << 2)) + 6) =
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_021100fc + (v6 + 8 << 2)) + 6);
    v7 = *(s16 *) ((u8 *) v1 + 0x24);
    if (*(s32 *) ((u8 *) data_021100d8 + v7 * 0x14) == 0xc) {
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_021100fc + (v7 << 2))),
                      *(s16 *) ((u8 *) data_021100dc + v7 * 0x14) == 2
                          ? (*(s16 *) ((u8 *) data_021100e0 + ((*(s16 *) ((u8 *) data_021100de + v7 * 0x14) ^ 1) << 1) +
                                       v7 * 0x14) /
                                 *(s16 *) ((u8 *) data_020ba4d2 + *(s32 *) ((u8 *) &data_021100d0) * 0xa)
                             << 2) +
                                7
                          : (*(s16 *) ((u8 *) data_021100e0 + ((*(s16 *) ((u8 *) data_021100de + v7 * 0x14) ^ 1) << 1) +
                                       v7 * 0x14) /
                                 *(s16 *) ((u8 *) data_020ba4d2 + *(s32 *) ((u8 *) &data_021100d0) * 0xa)
                             << 2) +
                                5);
    }
    v8 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    if (*(s32 *) ((u8 *) data_021100d8 + v8) <= 0x1e) {
        return;
    }
    *(s32 *) ((u8 *) data_021100d8 + v8) = 0;
    v9 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    *(u16 *) ((u8 *) data_021100de + v9) = *(s16 *) ((u8 *) data_021100de + v9) ^ 1;
    v10 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    v11 = v10 + (s32) data_021100e0;
    v12 = (*(s16 *) ((u8 *) data_021100de + v10) ^ 1) << 1;
    *(u16 *) ((u8 *) v11 + v12) = *(s16 *) ((u8 *) v11 + v12) + 1;
    v13 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    v14 = v13 + (s32) data_021100e0;
    v15 = *(s16 *) ((u8 *) data_020ba4d2 + *(s32 *) ((u8 *) &data_021100d0) * 0xa) << 1;
    v16 = (*(s16 *) ((u8 *) data_021100de + v13) ^ 1) << 1;
    if (*(s16 *) ((u8 *) v14 + v16) > v15) {
        *(u16 *) ((u8 *) v14 + v16) = v15;
    }
    v17 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    if (*(s16 *) ((u8 *) data_021100e0 + v17) >= v15 && *(s16 *) ((u8 *) data_021100e2 + v17) >= v15) {
        *(s32 *) ((u8 *) v1) = (s32) func_0204c9ec;
        return;
    }
    v18 = *(s32 *) ((u8 *) v1 + 0x28);
    *(u16 *) ((u8 *) v18) = *(s16 *) ((u8 *) v18) - 1;
    v19 = (s16) * (s16 *) ((u8 *) v1 + 0x24) * 0x14;
    *(s32 *) ((u8 *) data_021100d4 + v19) &= 0xfff7;
    *(s32 *) ((u8 *) v1 + 0x10) = 1;
}

void func_0204c9ec(void) {
    struct Unk0204c9ecZ *v1;
    s32 v2;
    struct Unk0206dd7c *v3;
    struct Unk0206dd7c *v4;
    s16 v5;
    s32 v6;
    s16 *v7;
    s32 v8;
    s32 v9;
    s16 *v10;

    v1 = func_0202f368();
    v2 = ((struct Unk0204c9ecX *) data_020ba4cc)[data_021100d0].mUnk_00 - 1;
    v3 = ((struct Unk0206dd7c **) data_021100fc)[v1->mUnk_24 + 8];
    v3->mUnk_08 = v3->mUnk_08 - 5;
    v4 = ((struct Unk0206dd7c **) data_021100fc)[v1->mUnk_24];
    v4->mUnk_08 = v4->mUnk_08 - 5;
    v5 = 0x60 - v2 * 0x19;
    v6 = v1->mUnk_24 + 8;
    if (((struct Unk0206dd7c **) data_021100fc)[v6]->mUnk_08 >= -0x32) {
        return;
    }
    func_0202b1a0(&((struct Unk0206dd7c **) data_021100fc)[v6]);
    func_0202b1a0(&((struct Unk0206dd7c **) data_021100fc)[v1->mUnk_24]);
    v7 = v1->mUnk_20;
    *v7 = *v7 + 1;
    if (*v1->mUnk_20 < ((struct Unk0204c9ecW *) data_020ba4ce)[data_021100d0].mUnk_00 || data_021100c8->mUnk_16 == 4) {
        ((struct Unk0206dd7c **) data_021100fc)[v1->mUnk_24 + 8] = func_0202b024(1, &data_02110190, 0, -1, 0);
        v8 = v1->mUnk_24;
        func_0202b014((struct Unk0210bc6c *) ((struct Unk0206dd7c **) data_021100fc)[v8 + 8], 0x80,
                      (s16) (v5 + v8 * 0x28), (s16) (0x14 - (v8 << 1)));
        ((struct Unk0206dd7c **) data_021100fc)[v1->mUnk_24] = func_0202b024(1, &data_02110190, 0x10, -1, 0);
        v9 = v1->mUnk_24;
        func_0202b014((struct Unk0210bc6c *) ((struct Unk0206dd7c **) data_021100fc)[v9], 0x80, (s16) (v5 + v9 * 0x28),
                      (s16) (0x13 - (v9 << 1)));
    }
    ((struct Unk0204c9ecS *) data_021100e0)[(s16) v1->mUnk_24].mUnk_00 = 0;
    data_021100e2[(s16) v1->mUnk_24].mUnk_00 = 0;
    data_021100e4[(s16) v1->mUnk_24].mUnk_00 = 0;
    ((struct Unk0204c9ecT *) data_021100de)[(s16) v1->mUnk_24].mUnk_00 = 0;
    ((struct Unk0204c9ecU *) data_021100d4)[(s16) v1->mUnk_24].mUnk_00 = 0;
    func_0206ce88();
    v10 = v1->mUnk_28;
    *v10 = *v10 - 1;
    v1->mUnk_10 = 1;
}

void func_0204c9b8(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204c8dc(void) {
    struct Unk0204c8dcZ *v1;

    v1 = func_0202f368();
    func_0204c7f8();
    func_0204c778();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_02019b4c(data_02110060);
    v1->mUnk_30 = 0;
    v1->mUnk_3c = 0;
    v1->mUnk_3a = 0;
    data_0210fec0 = &data_020b9ba8;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x190);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0204c70c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204c8a0;
    func_0202c1a0(1);
}

void func_0204c8a0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x16; v1++) {
        (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v1] = 0;
    }
    func_0204c744();
}

s32 func_0204c7f8(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0204c7f8Z *) ((u8 *) b4) = *(struct Unk0204c7f8Z *) ((u8 *) data_020833e0);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020ba28c));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_0204c778(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02083418.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210ff28);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210ff90);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210fff8);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_02110060);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0204c744(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210ff28;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}
