#include "main/code_0201d068.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

void func_0201d700(struct Unk0201d700Z *a0) {
    a0->mUnk_30 = func_0202b024(1, &data_020d380c, -1, 0, 0);
    func_0202b014(a0->mUnk_30, 0x80, 0x60, 2);
    func_0202bea8(a0->mUnk_30, 0);
    a0->mUnk_34 = func_0202b024(1, &data_020d380c, -1, 1, 0);
    func_0202b014(a0->mUnk_34, 0x80, 0x60, 2);
    func_0202bea8(a0->mUnk_34, 0);
    a0->mUnk_38 = func_0202b024(1, &data_020d380c, 4, -1, 0);
    func_0202b014(a0->mUnk_38, 0x80, 0x60, 1);
    if (func_020197fc()->mUnk_16 != 3) {
        return;
    }
    a0->mUnk_3c = func_0202b024(1, data_020d37a4, 0, -1, 0);
    func_0202b014(a0->mUnk_3c, 0x80, 0x60, 0x32);
    a0->mUnk_40 = func_0202b024(1, data_020d37a4, 1, -1, 0);
    func_0202b014(a0->mUnk_40, 0x80, 0x60, 0x33);
    a0->mUnk_44 = func_0202b024(1, data_020d37a4, 2, -1, 0);
    func_0202b014(a0->mUnk_44, 0x80, 0x60, 0x34);
    func_0202bc4c(a0->mUnk_44, 0xf);
}

s32 func_0201d674(void) {
    struct Unk020d3328 *v1;
    struct Unk0202d4f8 *v2;

    v1 = func_020197fc();
    func_0202dd68(4);
    if (v1->mUnk_16 == 3) {
        v2 = func_0201f4a0(0x18);
        func_020537ac(v2->mUnk_18, (u8 *) func_02019684(v1->mUnk_04, v1->mUnk_08));
        return func_0201f4ec(0x18, data_020d3a7c);
    }
    func_0201f4a0(0x17)->mUnk_18 = (u8 *) (v1->mUnk_24->mUnk_04 + 1);
    return func_0201f4ec(0x17, data_020d3a7c);
}

void func_0201d61c(s32 a0) {
    struct Unk0202f35c *v3;
    s32 v2;
    s32 v1;

    v1 = a0 / 8;
    v2 = 0;
    if (v1 <= 0) {
        return;
    }
    do {
        v3 = func_0202f564((s32(*)()) func_0201d400, 0x10);
        v3->mUnk_24 = v2;
        v2++;
        v3->mUnk_28 = v1;
    } while (v2 < v1);
}

void func_0201d400(void) {
    struct Unk0201d3b0 *v1;
    s32 v2;
    u16 v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v3 = v1->mUnk_28 * 0x1e;
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            if (v3 == 0) {
                v5 = v4->mUnk_00 >> 0x10;
            } else {
                v5 = (u32) ((v4->mUnk_00 >> 0x10) * v3) >> 0x10;
            }
            v1->mUnk_2c = v5;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x78) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            v1->mUnk_34[v1->mUnk_24] = func_0202b024(4, data_020d39ac, -1, 0xb, 0);
            func_0202b014(v1->mUnk_34[v1->mUnk_24], (s16) func_0201d3b0(v1), 0x60, 0xa);
            func_0202beb4(v1->mUnk_34[v1->mUnk_24]);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (func_0202bdf4(v1->mUnk_34[v1->mUnk_24]) != 1) {
                return;
            }
            v7 = func_0206eab8();
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x78) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 3:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            func_0202bfe4(v1->mUnk_34[v1->mUnk_24], 0xb);
            v1->mUnk_20 = v1->mUnk_20 - 1;
            break;
    }
}

s32 func_0201d3b0(struct Unk0201d3b0 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_28;
    v2 = 0x100 / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mUnk_24 * v2;
}

// non-matching: frame, regs, order: 183 words differ (first +0x0)
void func_0201d068(void) {
    s32 v1;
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
    struct Unk0210bc6c *v18;

    v1 = (s32) func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x20);
    if (v2 <= 4) {
        switch (v2) {
            case 0:
                v3 = func_020227c4(1, *(s32 *) ((u8 *) func_020197fc()));
                if (v3 > 2) {
                    func_0202ec14(0x12);
                    *(s32 *) ((u8 *) v1 + 0x20) = 0x63;
                    return;
                }
                *(s32 *) ((u8 *) v1 + 0x50) = (s32) func_0202b024(4, (void *) ((s32) data_020d3a14), -1, v3 + 3, 1);
                func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x50)), 0x118, 0, 2);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x50) + 0xe) = 0;
                v4 = *(s32 *) ((u8 *) v1 + 0x50);
                *(u16 *) ((u8 *) v4 + 0xc) = *(u16 *) ((u8 *) v4 + 0xe);
                *(s32 *) ((u8 *) v1 + 0x54) = (s32) func_0202b024(4, (void *) ((s32) data_020d3a14), 0x46, -1, 8);
                func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x54)), 0x11b, 3, 3);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x54) + 0x1a) = 0;
                func_0202bb50((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x54)), 1);
                if (v3 == 0) {
                    *(s32 *) ((u8 *) v1 + 0x58) = (s32) func_0202b024(4, (void *) ((s32) data_020d39ac), -1, 0xa, 1);
                    func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x58)), 0xe0, 0x48, 1);
                }
                (*(s32 *) ((u8 *) v1 + 0x20))++;
                break;
            case 1:
                (*(s32 *) ((u8 *) v1 + 0x1c))++;
                v5 = *(s32 *) ((u8 *) v1 + 0x1c);
                if (v5 <= 9) {
                    v6 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v6 + 0xc) += 0x200;
                    v7 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v7 + 0xe) = *(u16 *) ((u8 *) v7 + 0xc);
                    if (*(s32 *) ((u8 *) v1 + 0x1c) != 6) {
                        return;
                    }
                    func_0202ec14(0x14 - func_020227c4(1, *(s32 *) ((u8 *) func_020197fc())));
                    return;
                }
                if (v5 <= 0xb) {
                    v8 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v8 + 0xc) -= 0x100;
                    v9 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v9 + 0xe) = *(u16 *) ((u8 *) v9 + 0xc);
                    return;
                }
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x50) + 0xe) = 0x1000;
                v10 = *(s32 *) ((u8 *) v1 + 0x50);
                *(u16 *) ((u8 *) v10 + 0xc) = *(u16 *) ((u8 *) v10 + 0xe);
                *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                *(s32 *) ((u8 *) v1 + 0x20) = 3;
                break;
            case 2:
                (*(s32 *) ((u8 *) v1 + 0x1c))++;
                v11 = *(s32 *) ((u8 *) v1 + 0x1c);
                if (v11 <= 2) {
                    v12 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v12 + 0xc) += 0x100;
                    v13 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v13 + 0xe) = *(u16 *) ((u8 *) v13 + 0xc);
                    return;
                }
                if (v11 <= 9) {
                    v14 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v14 + 0xc) -= 0x200;
                    v15 = *(s32 *) ((u8 *) v1 + 0x50);
                    *(u16 *) ((u8 *) v15 + 0xe) = *(u16 *) ((u8 *) v15 + 0xc);
                    return;
                }
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x50) + 0xe) = 0;
                v16 = *(s32 *) ((u8 *) v1 + 0x50);
                *(u16 *) ((u8 *) v16 + 0xc) = *(u16 *) ((u8 *) v16 + 0xe);
                *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                *(s32 *) ((u8 *) v1 + 0x20) = 0x63;
                break;
            case 3:
                if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x50))) != 1) {
                    return;
                }
                func_0202bda4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x50)));
                v17 = *(s32 *) ((u8 *) v1 + 0x50);
                *(u16 *) ((u8 *) v17 + 0x18) += 3;
                v18 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x50));
                func_0202bfe4(v18, *(u16 *) ((u8 *) v18 + 0x18));
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x54) + 0x1a) = 0xb;
                (*(s32 *) ((u8 *) v1 + 0x20))++;
                break;
            case 4:
            default:
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (v1 + 0x50));
        func_0202b1a0((struct Unk0206dd7c **) (v1 + 0x54));
        func_0202b1a0((struct Unk0206dd7c **) (v1 + 0x58));
        *(s32 *) ((u8 *) v1 + 0x10) = 1;
    }
}
