#include "main/code_02031cc4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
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
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_020327f8(void) {
    struct Unk020327f8Z *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    if (v1->mUnk_1c == 0x30) {
        (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0->mUnk_0a = 0x26;
    }
    if (func_0202bdf4((*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0) == 0) {
        return;
    }
    (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0->mUnk_0a = 0x22;
    v1->mUnk_10 = 1;
}

void func_0203270c(void) {
    struct Unk0203270cZ *v1;
    struct Unk0203270cY *v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    s32 *v6;

    v1 = func_0202f368();
    v2 = (*(struct Unk0203270cW *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk0203270cW *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) data_0210b9f0);
    v3 = data_0210b874;
    if (v3 != 1 && v3 != 0x16) {
        for (v4 = 0; v4 < 6; v4++) {
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            func_0202bfe4((*(struct Unk0203270cW *) data_0210b8ac).mUnk_00[v4 + 0x39],
                          (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 3) >> 0x10) + 1);
        }
    }
    func_0202c03c((*(struct Unk0203270cW *) data_0210b8ac).mUnk_138, 0);
    v6 = v1->mUnk_24;
    *v6 = *v6 | 0x800;
    v1->mUnk_10 = 1;
}

void func_020326c0(void) {
    struct Unk02031a8cZ *v1;
    struct Unk02032598 *v2;

    v1 = func_0202f368();
    v2 = (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk0210b8ac *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) data_0210b9f0);
    v1->mUnk_10 = 1;
}

// non-matching: size: 4 bytes smaller (0x124 vs 0x128); 29 words differ (first +0x38)
void func_02032598(void) {
    struct Unk02032598Z *v1;
    struct Unk02032598Y *v2;
    s16 *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = (*(struct Unk02032598V *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk02032598V *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    v3 = v1->mUnk_34;
    v4 = *v3;
    v5 = v4 * 3;
    if (v5 < (v4 + 1) * 3) {
        do {
            v6 = v5 + 0x3f;
            (*(struct Unk02032598V *) data_0210b8ac).mUnk_00[v6] =
                func_0202b024(1, data_0210ba60, -1, (v5 / 3 + data_0210b87c->mUnk_06) * 3 + 0xb, 0);
            (*(struct Unk02032598V *) data_0210b8ac).mUnk_00[v6]->mUnk_0a = 5;
            func_020324b4(v6);
            v3 = v1->mUnk_34;
            v5++;
        } while (v5 < (*v3 + 1) * 3);
    }
    *v3 = *v3 + 1;
    func_02032410((s16) *v1->mUnk_34 * 3);
    func_0202b1a0((struct Unk0206dd7c **) data_0210b9f0);
    v1->mUnk_10 = 1;
}

// non-matching: regs: 7 words differ (first +0xa0)
struct Unk0210bc6c *func_020324b4(s32 a0) {
    struct Unk020b21c4 *v1;
    s32 v2;
    s16 v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    u16 v6;
    u16 v7;
    struct Unk0210bc6c *v8;

    v1 = data_0210b87c;
    if (v1->mUnk_04 != 2) {
        v2 = 0;
    } else {
        v2 = 0x10;
    }
    v3 = 0x20 - v1->mUnk_08;
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    data_0210b8ac[a0]->mUnk_06 = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x3c) >> 0x10) + 0x63;
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    v6 = v3;
    if (v6 == 0) {
        v7 = v5->mUnk_00 >> 0x10;
    } else {
        v7 = (u32) ((v5->mUnk_00 >> 0x10) * v6) >> 0x10;
    }
    v8 = data_0210b8ac[a0];
    v8->mUnk_08 = v2 + 0x3f - v3 + v7;
    return v8;
}

void func_02032464(void) {
    s32 v1;

    v1 = ((struct Unk02032464Z *) func_0202f368())->mUnk_32;
    if (v1 == 0) {
        func_0202ebc4(0x2c);
        return;
    }
    if (v1 == 1) {
        func_0202ebc4(0x2d);
        return;
    }
    func_0202ebc4(0x2e);
}

void func_02032430(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02032410(s32 a0) {
    func_02037748(data_0210b8ac, a0, 0x3f, 0xa);
}

s32 func_020323fc(s32 a0) {
    return (u32) (a0 - 5) <= 2;
}

void func_0203233c(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0210b548 = v2;
    v3 = v2->mUnk_14;
    if (v3 >= 3) {
        v3 = 2;
    }
    data_0210b54c = v3;
    v2->mUnk_30.mUnk_01 = 5;
    func_02032258();
    func_02032174();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df2c();
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02032068, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02032300;
    func_0202c1a0(1);
}

void func_02032300(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x3a; v1++) {
        (*(struct Unk0210b584 *) data_0210b584).mUnk_00[v1] = 0;
    }
    func_02032140();
}

s32 func_02032258(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02032258Z *) ((u8 *) b4) = *(struct Unk02032258Z *) ((u8 *) data_02081c90);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b08b4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0xf0 vs 0xe4); 24 words differ (first +0x14)
void func_02032174(void) {
    struct Unk02081d30 *v1;
    struct Unk020379c8 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk020379c8 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];

    v1 = &data_02081d30;
    v2 = &b0;
    for (v3 = 0xc; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v4 = v1->mUnk_00.mUnk_04;
    v5 = data_020b061a[data_0210b54c].mUnk_00;
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    v2->mUnk_00.mUnk_04 = v4;
    func_020379c8(&b0, 0x18, v5);
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_020b0618[data_0210b54c].mUnk_00);
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_0210b66c);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_0210b6d4);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210b73c);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0210b7a4);
    func_0202e0b8((struct Unk020226d0 *) b160, (struct Unk020d34c4 *) data_0210b80c);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02032140(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210b66c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

// non-matching: size: 4 bytes larger (0xdc vs 0xd8); 13 words differ (first +0x8)
void func_02032068(void) {
    struct Unk02032068Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_28 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = v2;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210b550 + v3) = 0;
    } while (v2 < 0x1a);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    v4 = data_0210b548;
    if (v4->mUnk_16 != 4) {
        v1->mUnk_34 = 0x1f4;
        func_02038394(0x1f4);
    } else {
        v1->mUnk_34 = data_020b0606[v4->mUnk_30.mUnk_00].mUnk_00;
        func_02038394(data_020b0604[data_0210b548->mUnk_30.mUnk_00].mUnk_00);
    }
    func_02032024();
    func_02031f18();
    func_0206ce78(&v1->mUnk_2c, v1->mUnk_34);
    v1->mUnk_00 = (s32(*)()) func_02032038;
}

void func_02032038(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02031cc4;
}

s32 func_02032024(void) {
    return func_02019b4c(data_0210b80c);
}

// non-matching: size, frame: 32 bytes larger (0x12c vs 0x10c); 53 words differ (first +0x0)
void func_02031f18(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    u8 b4[104];

    v1 = (s32) data_02081cc8;
    v2 = (s32) b4;
    v3 = 0x1a;
    do {
        v4 = *(u16 *) ((u8 *) v1);
        v5 = v1 + 2;
        v6 = *(u16 *) ((u8 *) v5);
        v1 = v5 + 2;
        v3--;
        *(u16 *) ((u8 *) v2) = v4;
        v7 = v2 + 2;
        *(u16 *) ((u8 *) v7) = v6;
        v2 = v7 + 2;
    } while (v3 != 0);
    v8 = func_0202b024(1, (void *) ((s32) data_0210b6d4), 0, -1, 1);
    *(s32 *) ((u8 *) data_0210b584 + 0xe0) = (s32) v8;
    func_0202b014(v8, 0x80, 0x60, 0xc);
    v9 = 0;
    do {
        *(s32 *) ((u8 *) data_0210b584 + (v9 << 2)) = (s32) func_0202b024(1, (void *) ((s32) &data_0210b66c), 3, -1, 9);
        func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b584 + (v9 << 2))),
                      (s16) (*(s16 *) ((u8 *) b4 + (v9 << 2)) + 0x80),
                      (s16) (*(s16 *) ((u8 *) b4 + (v9 << 2) + 2) + 0x60), 0xa);
        v10 = *(s32 *) ((u8 *) data_0210b584 + (v9 << 2));
        v9++;
        *(u16 *) ((u8 *) v10 + 0x1a) = 0;
    } while (v9 < 0x1a);
    func_0206dd6c(0x80, 0x60);
}

// non-matching: size: 108 bytes larger (0x2c0 vs 0x254); 54 words differ (first +0xa8)
void func_02031cc4(void) {
    struct Unk02031cc4Z *v1;
    struct Unk02031cc4Y *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0202f35c *v7;
    s32 v8;
    s32 v9;
    struct Unk020d3328 *v10;
    s32 v11;
    s32 v12;

    v1 = func_0202f368();
    v2 = (struct Unk02031cc4Y *) func_0206e770();
    if (func_02038374() == 2) {
        if (v1->mUnk_32 > 0) {
            return;
        }
        data_0210b548->mUnk_30.mUnk_04 = 1;
        func_0203773c(2);
        v1->mUnk_00 = (s32(*)()) func_02031a8c;
        return;
    }
    v3 = 0;
    v4 = v3;
    do {
        if (func_0202ac30((void *) ((s32 *) data_0210b584)[v3], v4) != 0 && v1->mUnk_32 < 6) {
            if ((v1->mUnk_24 & 2) == 0) {
                func_0206dc78(2);
                v1->mUnk_24 = v1->mUnk_24 | 2;
                goto l43;
            }
        l43:;
            v5 = ((struct Unk02031cc4V *) data_020b061c)[data_0210b54c].mUnk_00;
            ((s32 *) data_0210b584)[v1->mUnk_30 + 0x32] = (s32) func_0202b024(1, &data_0210b66c, -1, 0, 0);
            if (v5 == 1) {
                v6 = v1->mUnk_30;
                func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210b584)[v6 + 0x32], v2->mUnk_00,
                              (s16) (v2->mUnk_02 + 0x34), (s16) (v6 + 1));
                func_0202ec14(0x76);
                v7 = func_0202f564((s32(*)()) func_02031ac0, 0x15);
                v7->mUnk_24 = 0;
                v7->mUnk_28 = 0;
                v7->mUnk_30 = v1->mUnk_30;
                v7->mUnk_2c = &v1->mUnk_2c;
                v7->mUnk_32 = v3;
                v7->mUnk_34 = &v1->mUnk_32;
                v7->mUnk_38 = v1->mUnk_34;
                v8 = v1->mUnk_30 + 1;
                v1->mUnk_30 = v8 % 6;
                v1->mUnk_32 = v1->mUnk_32 + 1;
                break;
            }
            v9 = v1->mUnk_30;
            func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210b584)[v9 + 0x32], (s16) ((u16) v2->mUnk_00 + 0xa),
                          (s16) (v2->mUnk_02 - 0x28), (s16) (v9 + 1));
            func_0202ec14(0x33);
            v7 = func_0202f564((s32(*)()) func_02031ac0, 0x15);
            v7->mUnk_24 = 0;
            v7->mUnk_28 = 0;
            v7->mUnk_30 = v1->mUnk_30;
            v7->mUnk_2c = &v1->mUnk_2c;
            v7->mUnk_32 = v3;
            v7->mUnk_34 = &v1->mUnk_32;
            v7->mUnk_38 = v1->mUnk_34;
            v8 = v1->mUnk_30 + 1;
            v1->mUnk_30 = v8 % 6;
            v1->mUnk_32 = v1->mUnk_32 + 1;
            break;
        }
        v3++;
    } while (v3 < 0x1a);
    if (v1->mUnk_2c != v1->mUnk_34) {
        return;
    }
    v10 = data_0210b548;
    v11 = v10->mUnk_30.mUnk_00;
    v12 = v10->mUnk_30.mUnk_01 - 1;
    if (v12 <= v11) {
        v10->mUnk_30.mUnk_04 = 2;
    }
    func_0203773c(0);
    v1->mUnk_00 = (s32(*)()) func_02031a8c;
}
