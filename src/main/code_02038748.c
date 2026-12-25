#include "main/code_02038748.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02039334.h"
#include "main/code_02039f88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02039284(void) {
    struct Unk02039284Z *v1;
    struct Unk021139ac *v2;
    s32 v3;
    struct Unk020b6438 *v4;

    v1 = func_0202f368();
    v2 = func_0206e764();
    v3 = v1->mUnk_30;
    v4 = data_0210cc20;
    if (v1->mUnk_28 < data_0210cc24->mUnk_00 * v4->mUnk_0c[v3] || v4->mUnk_02 - 1 <= v3) {
        v1->mUnk_2c = v1->mUnk_2c + 1;
        if (v1->mUnk_2c != 0x64 && v2->mUnk_04 != 1) {
            return;
        }
        v1->mUnk_2c = 0;
        func_02038384(1);
        v1->mUnk_00 = (s32(*)()) func_020390ac;
        return;
    }
    func_02038384(1);
    v1->mUnk_00 = (s32(*)()) func_020390ac;
}

// non-matching: size: 8 bytes smaller (0x1d0 vs 0x1d8); 31 words differ (first +0x174)
void func_020390ac(void) {
    struct Unk020390acZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk020b6438 *v5;

    v1 = func_0202f368();
    func_0206e764();
    v2 = (v1->mUnk_28 - 1) / data_0210cc24->mUnk_00;
    v3 = 0;
    if (data_0210cc28 != 0xe) {
        if (func_0202bdf4(data_0210cc3c[v2]) != 0) {
            v3 = 1;
        }
    } else {
        v3 = 1;
    }
    if (v3 != 1) {
        return;
    }
    v4 = v1->mUnk_30;
    v5 = data_0210cc20;
    if (v1->mUnk_28 >= data_0210cc24->mUnk_00 * v5->mUnk_0c[v4]) {
        if (v5->mUnk_02 - 1 <= v4) {
            v1->mUnk_28 = 0;
            v1->mUnk_30 = 0;
            v1->mUnk_3c = v1->mUnk_3c + 1;
            if (v1->mUnk_3c < data_0210cc2c.mUnk_00) {
                func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v2]));
                func_02038fdc();
                func_0202e5e0(&data_0210ce48);
                v1->mUnk_24 = 0;
                v1->mUnk_3a = -1;
                v1->mUnk_00 = (s32(*)()) func_02039f88;
                return;
            }
            func_0203773c(0);
            func_02038384(0);
            v1->mUnk_00 = (s32(*)()) func_02038fa8;
            return;
        }
        v1->mUnk_30 = v4 + 1;
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v2]));
        func_02038fdc();
        v1->mUnk_00 = (s32(*)()) func_02039e84;
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v2]));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
    v1->mUnk_34 = v1->mUnk_34 + 1;
    v1->mUnk_2c = 0;
    v1->mUnk_00 = (s32(*)()) func_02039d00;
}

// non-matching: size, frame: 4 bytes smaller (0xcc vs 0xd0); 25 words differ (first +0x0)
void func_02038fdc(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c **v5;
    struct Unk0210bc6c **v6;
    struct Unk0210bc6c **v7;
    s32 v8;

    v1 = func_0202f368();
    for (v2 = 0; v2 < 0xa; v2++) {
        v3 = v2 + 2;
        if (*(s32 *) ((u8 *) data_0210cc3c + (v3 << 2)) != 0) {
            func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v3]));
        }
    }
    v4 = 0;
    if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210cc20) + (*(s32 *) ((u8 *) v1 + 0x30) << 1) + 0xc) <= 0) {
        return;
    }
    v5 = data_0210cc3c;
    v6 = v5;
    v7 = v5;
    do {
        if (*(s32 *) ((u8 *) v7 + (v4 << 2)) != 0) {
            func_0202b1a0((struct Unk0206dd7c **) v5);
        }
        v8 = v4 + 0xc;
        if (*(s32 *) ((u8 *) v6 + (v8 << 2)) != 0) {
            func_0202b1a0((struct Unk0206dd7c **) (&v6[v8]));
        }
        v4++;
        v5++;
    } while (v4 < *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210cc20) + (*(s32 *) ((u8 *) v1 + 0x30) << 1) + 0xc));
}

void func_02038fa8(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02038f70(void) {
    struct Unk02038f70Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_3c == 2 ? 1 : 2;
    func_0203773c(v2);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02038fa8;
}

// non-matching: order: 26 words differ (first +0x28)
void func_02038e60(s32 a0) {
    s32 v1;
    struct Unk0210bc6c *v2;

    v1 = ((struct Unk02038e60Z *) func_0202f368())->mUnk_28 % data_0210cc24->mUnk_00 + 2;
    if (a0 != 1 && a0 != 4) {
        if (a0 == 0) {
            v2 = data_0210cc3c[v1];
            data_0210cc34.mUnk_02 = v2->mUnk_08 - 0x20;
            data_0210cc34.mUnk_06 = v2->mUnk_08 + 0x20;
            data_0210cc34.mUnk_00 = v2->mUnk_06 - 0xf;
            data_0210cc34.mUnk_04 = v2->mUnk_06 + 0xf;
        } else {
            v2 = data_0210cc3c[v1];
            data_0210cc34.mUnk_02 = v2->mUnk_08 - 0x28;
            data_0210cc34.mUnk_06 = v2->mUnk_08 + 0x28;
            data_0210cc34.mUnk_00 = v2->mUnk_06 - 0x20;
            data_0210cc34.mUnk_04 = v2->mUnk_06 + 0x20;
        }
    } else {
        v2 = data_0210cc3c[v1];
        data_0210cc34.mUnk_02 = v2->mUnk_08 - 0xf;
        data_0210cc34.mUnk_06 = v2->mUnk_08 + 0xf;
        data_0210cc34.mUnk_00 = v2->mUnk_06 - 0x20;
        data_0210cc34.mUnk_04 = v2->mUnk_06 + 0x20;
    }
    v2->mUnk_1a = 0x1f;
}

void func_02038db8(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 3) {
        v2 = 2;
    }
    data_0210ca50 = v2;
    func_02038cd4();
    func_02038c38();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02038b8c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02038d7c;
    func_0202c1a0(1);
}

void func_02038d7c(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 9; v1++) {
        (*(struct Unk0210ca5c *) data_0210ca5c).mUnk_00[v1] = 0;
    }
    func_02038c04();
}

s32 func_02038cd4(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02038cd4Z *) ((u8 *) b4) = *(struct Unk02038cd4Z *) ((u8 *) data_0208224c);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b60e4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0xa0 vs 0x9c); 14 words differ (first +0x8)
void func_02038c38(void) {
    s32 v2;
    struct Unk020379c8 *v1;
    struct Unk020379c8 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082284.mUnk_00;
    }
    func_020379c8(&b0, 0x18, data_0210ca50 + 0xa);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210cae8);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210cb50);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210cbb8);
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_0210ca80);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02038c04(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210ca80;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02038b8c(void) {
    struct Unk02038748Z *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = 0;
    v1->mUnk_24 = 0;
    func_02038b48();
    func_020389a0();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394((s16) ((s16) data_020b5eb2[data_0210ca50].mUnk_00 * 0x3c));
    v1->mUnk_00 = (s32(*)()) func_02038b5c;
}

void func_02038b5c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02038748;
}

s32 func_02038b48(void) {
    return func_02019b4c(data_0210cbb8);
}

// non-matching: size: 8 bytes smaller (0x1a0 vs 0x1a8); 23 words differ (first +0x160)
void func_020389a0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;

    v1 = func_0202b024(3, &data_0210ca80, 7, -1, 0);
    (*(struct Unk020389a0X *) data_0210ca5c).mUnk_20 = v1;
    func_0202b014(v1, 0x82, 0x60, 0);
    func_0202bd2c((struct Unk0202bd2cY *) (*(struct Unk020389a0X *) data_0210ca5c).mUnk_20);
    v2 = func_0202b024(3, &data_0210ca80, 6, -1, 0);
    (*(struct Unk020389a0X *) data_0210ca5c).mUnk_1c = v2;
    func_0202b014(v2, 0x82, 0x60, 2);
    for (v3 = 0; v3 < 7; v3++) {
        (*(struct Unk020389a0X *) data_0210ca5c).mUnk_00[v3] = func_0202b024(1, &data_0210cae8, -1, 0, 0);
        func_0202b014((*(struct Unk020389a0X *) data_0210ca5c).mUnk_00[v3], -0x32, 0x60, 1);
    }
    v4 = data_0210ca50 << 3;
    func_0202b014((*(struct Unk020389a0X *) data_0210ca5c).mUnk_00[0], *(s16 *) ((u8 *) data_020b5eac + v4),
                  *(s16 *) ((u8 *) data_020b5eae + v4), 1);
    v5 = (*(struct Unk020389a0X *) data_0210ca5c).mUnk_00[0];
    data_0210ca54.mUnk_02 = v5->mUnk_08 - 0x20;
    data_0210ca54.mUnk_06 = v5->mUnk_08 + 0x20;
    data_0210ca54.mUnk_00 = v5->mUnk_06 - 8;
    data_0210ca54.mUnk_04 = v5->mUnk_06 + 8;
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
}

void func_02038748(void) {
    struct Unk02038748Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0202f35c *v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 2) {
        func_0203773c(2);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02038668;
        return;
    }
    if (v2->mUnk_04 == 1) {
        v3 = v2->mUnk_00;
        if (data_0210ca54.mUnk_00 <= v3 && v3 <= data_0210ca54.mUnk_04) {
            v4 = data_0210ca54.mUnk_02 + 0xa;
            v5 = v2->mUnk_02;
            if (v5 < v4) {
                v1->mUnk_1c = v1->mUnk_1c | 4;
            }
            v6 = data_0210ca54.mUnk_06 - 0xa;
            v7 = v2->mUnk_02;
            if (v7 > v6) {
                v1->mUnk_1c = v1->mUnk_1c | 8;
            }
            v1->mUnk_1c = v1->mUnk_1c | 0x40;
            v8 = v1->mUnk_1c;
            if ((v8 & 4) == 0) {
                return;
            }
            if ((v8 & 8) == 0) {
                return;
            }
            func_0202ec14(0x57);
            func_0202bfe4(data_0210ca5c[v1->mUnk_24], 5);
            v1->mUnk_1c = v1->mUnk_1c & 0xffb3;
            v9 = func_0202f564((s32(*)()) func_02038698, 0x15);
            v9->mUnk_24 = v1->mUnk_24;
            v9->mUnk_20 = 0;
            v1->mUnk_24 = v1->mUnk_24 + 1;
            v10 = v1->mUnk_24;
            v11 = data_0210ca50 << 3;
            if (v10 >= *(s16 *) ((u8 *) data_020b5eb2 + v11)) {
                func_0203773c(0);
                v1->mUnk_00 = (s32(*)()) func_02038668;
                return;
            }
            func_0202b014(data_0210ca5c[v10],
                          (s16) (*(s16 *) ((u8 *) data_020b5eac + v11) - v10 * *(s16 *) ((u8 *) data_020b5eb0 + v11)),
                          *(s16 *) ((u8 *) data_020b5eae + v11), 1);
            data_0210ca54.mUnk_02 = data_0210ca5c[v1->mUnk_24]->mUnk_08 - 0x20;
            data_0210ca54.mUnk_06 = data_0210ca5c[v1->mUnk_24]->mUnk_08 + 0x20;
            data_0210ca54.mUnk_00 = data_0210ca5c[v1->mUnk_24]->mUnk_06 - 8;
            data_0210ca54.mUnk_04 = data_0210ca5c[v1->mUnk_24]->mUnk_06 + 8;
            return;
        }
    }
    v12 = v1->mUnk_1c;
    if ((v12 & 4) != 0) {
        v1->mUnk_1c = v12 & 0xfffb;
    }
    v13 = v1->mUnk_1c;
    if ((v13 & 8) != 0) {
        v1->mUnk_1c = v13 & 0xfff7;
    }
}
