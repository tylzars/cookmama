#include "main/code_0206c3d4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0206b714.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0206ce78(void *a0, s32 a1) {
    func_0206ce20(a0, a1, 0);
}

void func_0206ce20(s32 (**a0)(), s32 a1, s32 a2) {
    struct Unk0211372cB *v1;

    func_0206cd90();
    v1 = (struct Unk0211372cB *) func_0202f564((s32(*)()) func_0206cd50, 0x10);
    data_0211372c = v1;
    v1->mUnk_28 = (s32 *) a0;
    data_0211372c->mUnk_30 = a1;
    data_0211372c->mUnk_34 = a2;
    data_0211372c->mUnk_14 = (s32(*)()) func_0206cdf8;
}

void func_0206cdf8(void) {
    data_0211372c = 0;
    func_0202b0f0();
    func_0206cd7c();
}

void func_0206cd90(void) {
    struct Unk0206cd90Y *v1;
    struct Unk0206cd90Y b4;

    v1 = &b4;
    v1->mUnk_00 = data_020849d4.mUnk_00;
    func_0202e0b8((struct Unk020226d0 *) v1, &data_02113730);
    func_0202e404(1, 2, 0, 3, data_020bed98);
}

void func_0206cd7c(void) {
    func_0202e5e0(&data_02113730);
}

void func_0206cd50(void) {
    func_0206cc54();
    data_0211372c->mUnk_00 = (s32(*)()) func_0206cba8;
}

struct Unk020553c0Y *func_0206cc54(void) {
    struct Unk020553c0Y *v1;
    struct Unk020553c0Y *v2;
    s32 v3;
    s32 v4;
    struct Unk020553c0Y *v5;

    v1 = func_0202b024(4, &data_02113730, 0, -1, 0);
    v1->mUnk_06 = 0x80;
    v1->mUnk_08 = 0x60;
    v1->mUnk_0a = 2;
    v2 = func_0202b024(4, &data_02113730, 1, -1, 0);
    v3 = 0;
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = v3;
    v4 = -1;
    do {
        data_0211372c->mUnk_1c[v3] = func_0202b024(4, &data_02113730, 7, v4, 0);
        data_0211372c->mUnk_1c[v3]->mUnk_06 = 8;
        data_0211372c->mUnk_1c[v3]->mUnk_08 = 0x60;
        v5 = data_0211372c->mUnk_1c[v3];
        v3++;
        v5->mUnk_0a = 1;
    } while (v3 < 3);
    return v5;
}

void func_0206cba8(void) {
    struct Unk0211372cB *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0211372cB *v6;
    s32 v7;
    struct Unk020553c0Y *v8;

    v1 = data_0211372c;
    v2 = *v1->mUnk_28 * 0xf0 / v1->mUnk_30;
    if (v2 == 0) {
        return;
    }
    if (v1->mUnk_34 != 0) {
        v1->mUnk_2c = v2;
    } else {
        v3 = v1->mUnk_2c;
        v4 = v2 + 1;
        if (v3 < v4) {
            v1->mUnk_2c = v3 + 1;
        } else if (v3 > v4) {
            v1->mUnk_2c = v3 - 1;
        } else {
            v1->mUnk_2c = v2;
        }
    }
    for (v5 = 0; v5 < 3; v5++) {
        v6 = data_0211372c;
        v7 = v6->mUnk_2c - v5 * 0x60;
        if (v7 <= 0) {
            return;
        }
        v8 = v6->mUnk_1c[v5];
        v8->mUnk_06 = v7 + 8;
    }
}

s32 func_0206cb6c(void) {
    struct Unk0211372cB *v1;

    v1 = data_0211372c;
    return v1->mUnk_2c == *v1->mUnk_28 * 0xf0 / v1->mUnk_30;
}

void func_0206cad8(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02113520 = 0;
    func_0206c9f8();
    func_0206c970();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0206c8d4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206ca9c;
    v1->mUnk_14 = (s32(*)()) func_0206ca80;
    func_0202c1a0(1);
}

void func_0206ca9c(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02113520;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02113520 = 0;
    }
}

void func_0206ca80(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0206c93c();
}

s32 func_0206c9f8(void) {
    s32 v1;
    struct Unk0206c9f8Y b4;

    b4.mUnk_00 = data_02084918.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xa0 vs 0x88); 23 words differ (first +0x0)
void func_0206c970(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02084934.mUnk_00;
    }
    func_0202e0b8(&b0, &data_02113524);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0211358c);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_021135f4);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0211365c);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_021136c4);
}

void func_0206c93c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113524;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0206c8d4(void) {
    struct Unk0206c8d4Z *v1;

    v1 = func_0202f368();
    func_02019b4c(data_021136c4);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x708);
    func_0206d550(0x45, 6);
    func_0206c5e8();
    v1->mUnk_1c = func_0202f564((s32(*)()) func_0206bb90, 0x11);
    v1->mUnk_00 = (s32(*)()) func_0206c3a4;
}

// non-matching: size, frame: 28 bytes larger (0x308 vs 0x2ec); 68 words differ (first +0x4)
void func_0206c5e8(void) {
    struct Unk0206c5e8W *v1;
    struct Unk020552c0Z *v2;
    struct Unk020552c0Z *v3;
    struct Unk020552c0Z *v4;
    s32 v5;
    s32 v6;
    struct Unk020552c0Z *v7;
    s32 v8;
    s32 v9;
    struct Unk0206c5e8X *v10;
    s32 v11;
    s32 v12;
    struct Unk0206c5e8X *v13;
    struct Unk0202f35c *v14;
    struct Unk0202f35c *v15;
    struct Unk0202f35c *v16;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021135f4, 0, -1, 0);
    v2->mUnk_06 = 0x30;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x32;
    v3 = func_0202b024(1, &data_02113524, 6, -1, 0);
    v3->mUnk_06 = 0x38;
    v3->mUnk_08 = 0x68;
    v3->mUnk_0a = 0x28;
    v4 = func_0202b024(1, &data_0211365c, 0, -1, 0);
    v5 = 0;
    v4->mUnk_06 = 0xc0;
    v4->mUnk_08 = 0x30;
    v4->mUnk_0a = 0x32;
    v6 = -1;
    do {
        v7 = func_0202b024(1, &data_0211365c, 3, v6, 0);
        v7->mUnk_06 = 0xe0 - v5 * 0x40;
        v7->mUnk_08 = 0x90;
        v5++;
        v7->mUnk_0a = 0x32;
    } while (v5 < 2);
    v8 = 0;
    v9 = 0;
    do {
        *(struct Unk020552c0Z **) ((u8 *) v1 + (v8 << 2) + 0x20) = func_0202b024(1, &data_0211358c, 0, -1, 0);
        (*(struct Unk020552c0Z **) ((u8 *) v1 + (v8 << 2) + 0x20))->mUnk_06 = 0x80;
        v10 = &v1->mUnk_00[v8];
        (*(struct Unk020552c0Z **) ((u8 *) v1 + (v8 << 2) + 0x20))->mUnk_08 = 0x48;
        (*(struct Unk0206c5e8Y **) ((u8 *) v10 + 0x20))->mUnk_0a = v8 < 2 ? 0xb - v8 : 0x1e;
        v8++;
        (*(struct Unk0206c5e8Y **) ((u8 *) v10 + 0x20))->mUnk_1a = 0;
    } while (v8 < 4);
    v1->mUnk_30 = func_0202b024(1, &data_0211358c, 0x20, -1, 0);
    v1->mUnk_30->mUnk_06 = 0x80;
    v1->mUnk_30->mUnk_08 = 0x48;
    v1->mUnk_30->mUnk_0a = 0x15;
    v1->mUnk_30->mUnk_1a = 0;
    v1->mUnk_34 = func_0202b024(1, &data_02113524, 1, -1, 0);
    v1->mUnk_34->mUnk_06 = 0x80;
    v1->mUnk_34->mUnk_08 = 0x38;
    v1->mUnk_34->mUnk_0a = 0x14;
    v11 = 0;
    v1->mUnk_34->mUnk_1a = v11;
    v12 = 0;
    do {
        v13 = &v1->mUnk_00[v11 + 6];
        *(struct Unk020552c0Z **) ((u8 *) v13 + 0x20) = func_0202b024(1, &data_021135f4, 0, 2, 0);
        v11++;
        (*(struct Unk020552c0Z **) ((u8 *) v13 + 0x20))->mUnk_0a = 0xa;
        (*(struct Unk020552c0Z **) ((u8 *) v13 + 0x20))->mUnk_1a = v12;
    } while (v11 < 2);
    do {
        v14 = func_0202f564((s32(*)()) func_0206c454, 0x11);
        v14->mUnk_20 = v1;
        v14->mUnk_24 = v12;
        v14->mUnk_28 = 1;
        v15 = func_0202f564((s32(*)()) func_0206c454, 0x11);
        v15->mUnk_20 = v1;
        v15->mUnk_24 = v12;
        v15->mUnk_28 = 2;
        v16 = func_0202f564((s32(*)()) func_0206c454, 0x11);
        v16->mUnk_20 = v1;
        v16->mUnk_24 = v12;
        v12++;
        v16->mUnk_28 = 3;
    } while (v12 < 6);
}

void func_0206c454(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    u8 b4[12];

    v1 = func_0202f368();
    v2 = (s32) b4;
    *(struct Unk0206c454Z *) ((u8 *) v2) = *(struct Unk0206c454Z *) ((u8 *) data_0208490c);
    *(s32 *) ((u8 *) v1 + 0x1c) = (s32) func_0202b024(
        1, (void *) ((s32) &data_02113524), *(s32 *) ((u8 *) v2 + (*(s32 *) ((u8 *) v1 + 0x28) - 1 << 2)), -1, 0);
    v3 = *(s32 *) ((u8 *) v1 + 0x28);
    switch (v3) {
        case 1:
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = (*(s32 *) ((u8 *) v1 + 0x24) << 1) + 0xc0;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = 0x30;
            break;
        case 2:
            v4 = *(s32 *) ((u8 *) v1 + 0x24) << 0x10;
            v5 = *(s16 *) ((u8 *) data_0207c53c + (v4 / 6 >> 4 << 2)) << 3;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = v5 / 0x1000 + 0xa0;
            v6 = *(s32 *) ((u8 *) v1 + 0x24) << 0x10;
            v7 = *(s16 *) ((u8 *) data_0207c53c + ((v6 / 6 >> 4 << 1) + 1 << 1)) << 3;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = 0x90 - v7 / 0x1000;
            break;
        case 3:
            v8 = *(s32 *) ((u8 *) v1 + 0x24);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = (v8 % 3 << 4) + 0xd0;
            v9 = *(s32 *) ((u8 *) v1 + 0x24);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = (v9 / 3 << 5) + 0x80;
            break;
    }
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0xa) = *(s32 *) ((u8 *) v1 + 0x24) + 0x28;
    *(s32 *) ((u8 *) v1) = (s32) func_0206c3d4;
}

void func_0206c3d4(void) {
    struct Unk0206c3d4Y *v1;
    s32 v2;
    struct Unk0206c3d4Z *v3;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    if ((u32) (v2 - 2) <= 1) {
        v3 = v1->mUnk_20;
        if (v3->mUnk_48 != 2) {
            return;
        }
    } else {
        v3 = v1->mUnk_20;
        if (v3->mUnk_48 != v2) {
            return;
        }
    }
    if (v3->mUnk_4c != 0) {
        return;
    }
    if (func_0202ac30(v1->mUnk_1c, 0) == 0) {
        return;
    }
    v1->mUnk_20->mUnk_4c = v1->mUnk_28;
    func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_1c));
    v1->mUnk_10 = 1;
}
