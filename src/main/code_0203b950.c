#include "main/code_0203b950.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203ac18.h"
#include "main/code_0203b054.h"
#include "main/code_0203c170.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0203c10c(void) {
    struct Unk0203c10cZ *v1;

    v1 = func_0202f368();
    if (func_0202bdf4((*(struct Unk0210d364 *) data_0210d364).mUnk_08) == 0) {
        return;
    }
    v1->mUnk_28 = 0;
    func_0202b1a0((struct Unk0206dd7c **) data_0210d36c);
    func_0202b1a0((struct Unk0206dd7c **) data_0210d370);
    if ((v1->mUnk_24 & 2) == 0) {
        v1->mUnk_00 = (s32(*)()) func_0203c058;
        return;
    }
    func_0203be8c();
}

// non-matching: size: 8 bytes smaller (0xac vs 0xb4); 29 words differ (first +0xc)
void func_0203c058(void) {
    struct Unk0203c058Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c **v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c **v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    v3 = v1->mUnk_34;
    if (v2 <= 0x10) {
        if (v2 % 4 == 0) {
            v4 = data_0210d364;
            v5 = v4[v3];
            v5->mUnk_10 = v5->mUnk_10 - (v3 == 0 ? 0xccc : 0xfffff334);
            v6 = v4[v3];
            v6->mUnk_08 = v6->mUnk_08 + 4;
        }
        v1->mUnk_28 = v1->mUnk_28 + 1;
        return;
    }
    v7 = data_0210d364;
    v1->mUnk_28 = 0;
    v7[v3]->mUnk_10 = 0;
    v7[v3]->mUnk_08 = 0x60;
    v1->mUnk_00 = (s32(*)()) func_0203bf5c;
}

// non-matching: order: 20 words differ (first +0x14)
void func_0203bf5c(void) {
    struct Unk0203bf5cZ *v1;
    s32 v2;
    s32 v3;
    struct Unk0203bf5cY *v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    if (v2 == 0) {
        v3 = -4;
        v4 = (*(struct Unk0203bf5cW *) data_0210d364).mUnk_00[v2];
        if (v4->mUnk_06 > 0x5a) {
            v4->mUnk_06 = v4->mUnk_06 + v3;
            return;
        }
    } else {
        v3 = 4;
    }
    if (v2 == 1) {
        v4 = (*(struct Unk0203bf5cW *) data_0210d364).mUnk_00[v2];
        if (v4->mUnk_06 < 0x96) {
            v4->mUnk_06 = v4->mUnk_06 + v3;
            return;
        }
    }
    (*(struct Unk0203bf5cW *) data_0210d364).mUnk_00[v2]->mUnk_06 = v2 * 0x3c + 0x5a;
    v1->mUnk_34 = v1->mUnk_34 ^ 1;
    if (v1->mUnk_34 == 0) {
        func_0206de68((s16) ((*(struct Unk0203bf5cW *) data_0210d364).mUnk_00[0]->mUnk_06 - 0x32), 0x7d, 0, 5);
    } else {
        func_0206de68((s16) ((*(struct Unk0203bf5cW *) data_0210d364).mUnk_04->mUnk_06 + 0x32), 0x7d, 0, 4);
    }
    func_0206dc78(1);
    v1->mUnk_00 = (s32(*)()) func_0203c4b4;
}

void func_0203bf28(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0203be8c(void) {
    struct Unk0203be8cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210b878B *v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    if ((v1->mUnk_24 & 2) != 0) {
        v2 = 2;
    } else {
        v3 = v1->mUnk_2c;
        v4 = v1->mUnk_30;
        v2 = v4 >= v3 ? 0 : v4 >= v3 / 2 ? 1 : 2;
    }
    if (v2 == 0) {
        v5 = data_0210d360;
        v6 = v5->mUnk_00;
        v7 = v5->mUnk_01 - 1;
        if (v7 <= v6) {
            v5->mUnk_04 = 2;
        }
    } else {
        data_0210d360->mUnk_04 = 1;
    }
    func_0203773c(v2);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0203bf28;
}

void func_0203bdfc(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_0203bd34();
    func_0203bcb0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df2c();
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203bc00, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203bdc0;
    func_0202c1a0(1);
}

void func_0203bdc0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x2b; v1++) {
        ((s32 *) data_0210d114)[v1] = 0;
    }
    func_0203bc7c();
}

s32 func_0203bd34(void) {
    s32 v1;
    struct Unk0203bd34Y b4;

    b4.mUnk_00 = data_020824b8.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    func_0202e404(0, 1, 5, 8, data_020b7100);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x9c vs 0x84); 24 words differ (first +0x0)
void func_0203bcb0(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    func_0202f368();
    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020824d4.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210d1c0);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_0210d228);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210d290);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210d2f8);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203bc7c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210d1c0;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0203bc00(void) {
    struct Unk0203bc00Z *v1;

    v1 = func_0202f368();
    v1->mUnk_30 = 0;
    v1->mUnk_3c = 0x28;
    func_0203bbbc();
    func_0203b950();
    v1->mUnk_32 = 0x2bc;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(v1->mUnk_32);
    v1->mUnk_28 = -1;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_3a = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_00 = (s32(*)()) func_0203bbd0;
}

void func_0203bbd0(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0203b054;
}

s32 func_0203bbbc(void) {
    return func_02019b4c(data_0210d2f8);
}

// non-matching: size, frame: 20 bytes larger (0x280 vs 0x26c); 82 words differ (first +0x4)
void func_0203b950(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;

    func_0202f368();
    v1 = func_0202b024(1, (void *) ((s32) &data_0210d1c0), 3, -1, 0xa);
    *(s32 *) ((u8 *) data_0210d114) = (s32) v1;
    func_0202b014(v1, 0x82, 0x50, 0xc);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210d114) + 0x1a) = 0;
    v2 = func_0202b024(1, (void *) ((s32) &data_0210d1c0), 4, -1, 2);
    *(s32 *) ((u8 *) data_0210d114 + 4) = (s32) v2;
    func_0202b014(v2, 0x82, 0x50, 0x23);
    v3 = 0;
    do {
        v4 = v3 + 2;
        *(s32 *) ((u8 *) data_0210d114 + (v4 << 2)) = (s32) func_0202b024(1, (void *) ((s32) &data_0210d1c0), -1, 0, 0);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210d114 + (v4 << 2)) + 0xa) = 0xb;
        v5 = func_0206eab8();
        *(s32 *) ((u8 *) v5) = *(s32 *) ((u8 *) v5 + 4) * *(s32 *) ((u8 *) v5) + *(s32 *) ((u8 *) v5 + 8);
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210d114 + (v4 << 2))),
                      (u16) ((u32) * (s32 *) ((u8 *) v5) >> 0x10 >> 0xf));
        v3++;
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210d114 + (v4 << 2)) + 6) = -0x14;
    } while (v3 <= 0x28);
    v6 = func_0202b024(1, (void *) ((s32) data_0210d228), 0, -1, 0);
    v7 = *(s32 *) ((u8 *) data_0210d114 + 4);
    *(s32 *) ((u8 *) data_0210d114 + 0xa8) = (s32) v6;
    func_0202b014(v6, 0x82, 0x50, (s16) (*(s16 *) ((u8 *) v7 + 0xa) + 1));
    v8 = 0;
    v9 = 0xf;
    do {
        *(s32 *) ((u8 *) data_0210d0f4 + (v8 << 3)) = (s32) func_0202b024(1, (void *) ((s32) &data_0210d1c0), 0, -1, 0);
        v10 = (v8 << 3) + (s32) data_0210d0f4;
        *(u16 *) ((u8 *) v10 + 6) = 0x14;
        *(u16 *) ((u8 *) v10 + 4) = v8 * 0xffff / 4;
        v11 = (s16) * (s16 *) ((u8 *) v10 + 6) * (s16) *
              (s16 *) ((u8 *) data_0207c53c + ((*(u16 *) ((u8 *) v10 + 4) >> 4 << 1) + 1 << 1));
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210d0f4 + (v8 << 3)) + 6) = v11 / 0x1000 + 0x82;
        v12 = (s16) * (s16 *) ((u8 *) v10 + 6) * (s16) *
              (s16 *) ((u8 *) data_0207c53c + (*(u16 *) ((u8 *) v10 + 4) >> 4 << 2));
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210d0f4 + (v8 << 3)) + 8) = v12 / 0x1000 + 0x50;
        v13 = *(s32 *) ((u8 *) data_0210d0f4 + (v8 << 3));
        v8++;
        *(u16 *) ((u8 *) v13 + 0xa) = v9;
        v9 += 5;
    } while (v8 < 4);
    func_0206de68(0x80, 0x51, 4, -1);
}
