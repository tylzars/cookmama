#include "main/code_020422b4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02040d64.h"
#include "main/code_020418e0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 12 bytes larger (0x130 vs 0x124); 54 words differ (first +0x10)
void func_02042cfc(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u16 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = (s32) func_0202f368();
    v2 = *(s16 *) ((u8 *) &data_0210e688) * 0x14;
    v3 = *(s32 *) ((u8 *) &data_0210e68c);
    v4 = *(u16 *) ((u8 *) v3 + 0xc) * *(s16 *) ((u8 *) data_020b849c + v2);
    v5 = *(u16 *) ((u8 *) v3 + 0xe) * *(s16 *) ((u8 *) data_020b849e + v2);
    v6 = v4 + ((u32) (v4 >> 0xb) >> 0x14) >> 0xc;
    v7 = v1;
    v8 = (u32) (v5 + ((u32) (v5 >> 0xb) >> 0x14) << 4) >> 0x10;
    v1 = v6 >= *(s16 *) ((u8 *) data_020b84a8 + v2) ? (u16) (v6 - *(s16 *) ((u8 *) data_020b84a8 + v2)) : 0;
    v9 = *(u16 *) ((u8 *) data_020b84a4 + v2) + *(u16 *) ((u8 *) data_020b84a6 + v2);
    v10 = *(s16 *) ((u8 *) v7 + 0x30) + *(s16 *) ((u8 *) v7 + 0x32);
    func_0203773c(
        (v10 >= v9 &&
         v1 + (v8 >= *(s16 *) ((u8 *) data_020b84aa + v2) ? (u16) (v8 - *(s16 *) ((u8 *) data_020b84aa + v2)) : 0) == 0)
            ? 0
        : v10 >= v9 / 2 ? 1
                        : 2);
    func_02038384(0);
    *(s32 *) ((u8 *) v7) = (s32) func_02042cc8;
}

void func_02042cc8(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02042c10(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 7) {
        v2 = 6;
    }
    data_0210e3a4 = v2;
    if (v2 == 5) {
        data_0210e3a4 = 6;
    }
    func_02042b48();
    func_02042a8c();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020429d8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02042bd4;
    func_0202c1a0(1);
}

void func_02042bd4(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x1c; v1++) {
        ((s32 *) data_0210e3a8)[v1] = 0;
    }
    func_02042a58();
}

s32 func_02042b48(void) {
    s32 v1;
    struct Unk02042b48Y b4;

    b4.mUnk_00 = data_02082ae4.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    func_0202e404(0, 1, 5, 8, data_020b82d4);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xd4 vs 0xbc); 26 words differ (first +0x0)
void func_02042a8c(void) {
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
        v1->mUnk_00 = data_02082b00.mUnk_00;
    }
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_0210e3a4 + 0xa);
    func_0202e0b8(&b0, &data_0210e418);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210e480);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210e4e8);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0210e550);
    func_0202e0b8((struct Unk020226d0 *) b160, &data_0210e5b8);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_0210e620);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02042a58(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210e418;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 4 bytes larger (0x84 vs 0x80); 11 words differ (first +0x1c)
void func_020429d8(void) {
    struct Unk020429d8Y *v1;
    s32 v2;
    struct Unk020429d8Z *v3;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_1c = v2;
    v1->mUnk_24 = v2;
    v1->mUnk_4c = v2;
    v1->mUnk_2c = v2;
    do {
        v3 = &v1->mUnk_00[v2];
        v2++;
        *(u16 *) ((u8 *) v3 + 0x30) = 0;
    } while (v2 < 4);
    func_02042994();
    func_0204270c();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x708);
    func_0206d550(0x2e, 4);
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_020429a8;
}

void func_020429a8(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_020422b4;
}

s32 func_02042994(void) {
    return func_02019b4c(data_0210e620);
}

// non-matching: size: 4 bytes larger (0x28c vs 0x288); 45 words differ (first +0x18c)
void func_0204270c(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    s32 v12;
    s32 v13;

    v1 = func_0202b024(1, &data_0210e418, 0, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[0] = v1;
    func_0202b014(v1, 0x46, 0x37, 0x13);
    v2 = 0;
    v3 = 0x28;
    do {
        v4 = v2 + 6;
        (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v4] = func_0202b024(1, &data_0210e480, 1, -1, 0x82);
        func_0202b014((*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v4], (s16) v3, 0x96, (s16) (0xe - v2));
        v2++;
        v3 += 0x14;
    } while (v2 < 4);
    v5 = func_0202b024(1, &data_0210e550, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_08 = v5;
    func_0202b014(v5, 0x3c, 0x96, 0x14);
    v6 = func_0202b024(1, &data_0210e550, 0, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_0c = v6;
    func_0202b014(v6, 0x46, 0x37, 0x14);
    v7 = func_0202b024(1, &data_0210e550, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_10 = v7;
    func_0202b014(v7, 0xbe, 0x2a, 0x14);
    v8 = func_0202b024(1, &data_0210e4e8, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_04 = v8;
    func_0202b014(v8, 0xbe, 0x87, 0x14);
    v9 = func_0202b024(1, &data_0210e418, 1, -1, 2);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_28 = v9;
    func_0202b014(v9, 0xbe, 0x87, 0x13);
    v10 = func_0202b024(1, &data_0210e418, 4, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_14 = v10;
    func_0202b014(v10, 0x3c, 0x96, 0x13);
    v11 = func_0202b024(1, &data_0210e418, 6, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_48 = v11;
    func_0202b014(v11, 0x3c, 0x5f, 0xb);
    for (v12 = 0; v12 < 3; v12++) {
        v13 = v12 + 0xf;
        (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v13] = func_0202b024(1, &data_0210e418, -1, 0, 0);
        func_0202b014((*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v13], -0x32, 0x5f, 0xb);
    }
}

// non-matching: size: 16 bytes larger (0x468 vs 0x458); 33 words differ (first +0x1b8)
void func_020422b4(void) {
    struct Unk020422b4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s16 v5;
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

    v1 = func_0202f368();
    func_0206e770();
    if (v1->mUnk_24 == 4 || func_02038374() == 2) {
        v2 = v1->mUnk_24;
        v3 = v2 == 4 ? 0 : v2 > 1 ? 1 : 2;
        func_0203773c(v3);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02041620;
        return;
    }
    v4 = v1->mUnk_2c;
    switch (v4) {
        case 0:
            v5 = 0;
            v6 = 0xb;
            v7 = 0;
            v8 = -0x32;
            do {
                if (v1->mUnk_30[v5] == 0) {
                    v9 = v5 + 6;
                    if (func_0202ac30((*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9], v7) != 0) {
                        v1->mUnk_2a = v5;
                        v1->mUnk_28 = 0;
                        v1->mUnk_20 = 0;
                        v10 = 0x3c - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9]->mUnk_06;
                        v1->mUnk_3c = v10 / 0xf;
                        v11 = 0x37 - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9]->mUnk_08;
                        v1->mUnk_3e = v11 / 0xf;
                        v1->mUnk_38 = 0x3c;
                        v1->mUnk_3a = 0x37;
                        v1->mUnk_40 = 0;
                        v1->mUnk_2e = 0;
                        v1->mUnk_1c = 0;
                        v1->mUnk_28 = 0;
                        func_0202ec14(0xb);
                        v1->mUnk_2c = 1;
                        (*(struct Unk020422b4W *) data_0210e3a8).mUnk_48->mUnk_06 = v8;
                        v1->mUnk_00 = (s32(*)()) func_02041fbc;
                    }
                }
                v5++;
            } while (v5 < 4);
            break;
        case 1:
            func_0206de68(0x46, 0x23, 6, -1);
            v1->mUnk_2c = 2;
            func_02041d78();
            break;
        case 2:
            func_02041d78();
            break;
        case 3:
            if (func_0202ac30((*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6], 0) != 0) {
                v1->mUnk_20 = 0;
                v1->mUnk_28 = 0;
                v12 = 0xbe - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_06;
                v1->mUnk_3c = v12 / 0xf;
                v13 = 0x87 - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_08;
                v1->mUnk_3e = v13 / 0xf;
                v1->mUnk_38 = 0xbe;
                v1->mUnk_3a = 0x87;
                v1->mUnk_40 = 0;
                v1->mUnk_00 = (s32(*)()) func_02041fbc;
                func_0202ec14(0xb);
                v1->mUnk_2c = 4;
                (*(struct Unk020422b4W *) data_0210e3a8).mUnk_48->mUnk_06 = -0x32;
            }
            break;
        case 4:
            func_0206de68(0xbe, 0x87, 4, -1);
            v1->mUnk_2c = 5;
            func_020418e0();
            break;
        case 5:
            func_020418e0();
            break;
        case 6:
            if (func_0202ac30((*(struct Unk020422b4W *) data_0210e3a8).mUnk_28, 0) != 0) {
                v1->mUnk_20 = 0;
                v14 = v1->mUnk_24 * 0x14 + 0xaa -
                      (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_06;
                v1->mUnk_3c = v14 / 0xf;
                v15 = 0x2a - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_08;
                v1->mUnk_3e = v15 / 0xf;
                v16 = (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_10;
                if ((u32) v16 < 0x7fff) {
                    v1->mUnk_40 = -(v16 / 0xf);
                } else {
                    v17 = 0xffff - v16;
                    v1->mUnk_40 = v17 / 0xf;
                }
                (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_0a = 9 - v1->mUnk_24;
                v1->mUnk_38 = v1->mUnk_24 * 0x14 + 0xaa;
                v1->mUnk_3a = 0x2a;
                v1->mUnk_2c = 0;
                func_0206ce88();
                v1->mUnk_24 = v1->mUnk_24 + 1;
                v1->mUnk_30[v1->mUnk_2a] = 1;
                if (v1->mUnk_24 < 4) {
                    func_0202c03c((*(struct Unk020422b4W *) data_0210e3a8).mUnk_48, 6);
                    func_0202b014((*(struct Unk020422b4W *) data_0210e3a8).mUnk_48, 0x3c, 0x5f, 1);
                }
                func_0202ec14(0xb);
                v1->mUnk_00 = (s32(*)()) func_02041fbc;
            }
            break;
    }
    func_020416dc();
}
