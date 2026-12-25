#include "main/code_0201c690.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0201cfa4Z *func_0201cfa4(u8 *a0) {
    s32 v3;
    s32 v5;
    struct Unk0201cfa4Z *v6;
    s32 v4;
    struct Unk020d3328 *v1;
    struct Unk0201cfa4Z *v2;

    v1 = func_020197fc();
    if (func_020197fc()->mUnk_16 == 1) {
        v2 = (struct Unk0201cfa4Z *) v1->mUnk_24;
        v3 = v2->mUnk_14;
        if (v3 == 5) {
            return v2;
        }
        v4 = data_020a9dc0[v3].mUnk_00 << 1;
    } else {
        v4 = 4;
    }
    data_020d37a0.mUnk_00 = 1;
    v5 = 0;
    if (v4 > 0) {
        do {
            if (func_020197fc()->mUnk_16 == 3) {
                v6 = (struct Unk0201cfa4Z *) func_0202f564((s32(*)()) func_0201c9bc, 0x10);
            } else {
                v6 = (struct Unk0201cfa4Z *) func_0202f564((s32(*)()) func_0201ccd8, 0x10);
                v6->mUnk_24 = v1->mUnk_24->mUnk_14;
            }
            v5++;
            v6->mUnk_2c = a0;
        } while (v5 < v4);
        return v6;
    }
    return &data_020d37a0;
}

// non-matching: regs, order: 149 words differ (first +0x10)
void func_0201ccd8(void) {
    struct Unk0201ccd8Y *v1;
    s32 v2;
    struct Unk021139dc *v3;
    u16 v4;
    struct Unk021139dc *v5;
    u16 v6;
    struct Unk021139dc *v7;
    struct Unk021139dc *v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 9) {
        switch (v2) {
            case 0:
                v1->mUnk_30 = func_0202b024(1, v1->mUnk_2c, -1, 0, 1);
                v1->mUnk_30->mUnk_0a = 0xa;
                v1->mUnk_30->mUnk_1a = 0x14;
                v3 = func_0206eab8();
                v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
                v1->mUnk_28 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x10e) >> 0x10);
                v1->mUnk_20 = -2;
                break;
            case -2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                if (v1->mUnk_1c > v1->mUnk_28) {
                    v1->mUnk_1c = 0;
                    v1->mUnk_20 = -1;
                }
                break;
            case -1:
                func_0202bea8(v1->mUnk_30, 0x800);
                v4 = data_020a9db8[v1->mUnk_24].mUnk_00;
                v5 = func_0206eab8();
                v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                if (v4 == 0) {
                    v6 = v5->mUnk_00 >> 0x10;
                } else {
                    v6 = (u32) ((v5->mUnk_00 >> 0x10) * v4) >> 0x10;
                }
                v1->mUnk_30->mUnk_06 = data_020a9db4[v1->mUnk_24].mUnk_00 + v6;
                v7 = func_0206eab8();
                v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
                v1->mUnk_30->mUnk_08 =
                    data_020a9dbc[v1->mUnk_24].mUnk_00 - (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x14) >> 0x10);
                v1->mUnk_20 = 1;
                v1->mUnk_1c = 0;
                break;
            case 1:
                v1->mUnk_30->mUnk_1a = func_0202bdcc(v1->mUnk_30);
                if (func_0202bdf4(v1->mUnk_30) != 1) {
                    return;
                }
                v8 = func_0206eab8();
                v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
                v1->mUnk_28 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 0x10e) >> 0x10);
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 9;
                break;
            case 9:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                if (v1->mUnk_1c <= v1->mUnk_28) {
                    return;
                }
                func_0202be24(1, v1->mUnk_30);
                v1->mUnk_20 = -1;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_30));
        v1->mUnk_10 = 1;
    }
}

// non-matching: regs, order: 166 words differ (first +0x24)
void func_0201c9bc(void) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk021139dc *v11;

    v1 = (s32) func_0202f368();
    if (*(s32 *) ((u8 *) &data_020d37a0) == 0) {
        *(s32 *) ((u8 *) v1 + 0x20) = 0x63;
    }
    v2 = *(s32 *) ((u8 *) v1 + 0x20);
    if (v2 <= 9) {
        switch (v2) {
            case 0:
                *(s32 *) ((u8 *) v1 + 0x30) = (s32) func_0202b024(1, (void *) (*(s32 *) ((u8 *) v1 + 0x2c)), 0, -1, 1);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0xa) = 0x28;
                v3 = func_0206eab8();
                *(s32 *) ((u8 *) v3) = *(s32 *) ((u8 *) v3 + 4) * *(s32 *) ((u8 *) v3) + *(s32 *) ((u8 *) v3 + 8);
                *(s32 *) ((u8 *) v1 + 0x28) = (u16) ((u32) (((u32) * (s32 *) ((u8 *) v3) >> 0x10) * 0x168) >> 0x10);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0x1a) = 0;
                *(s32 *) ((u8 *) v1 + 0x20) = -2;
                break;
            case -2:
                (*(s32 *) ((u8 *) v1 + 0x1c))++;
                if (*(s32 *) ((u8 *) v1 + 0x1c) > *(s32 *) ((u8 *) v1 + 0x28)) {
                    *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                    *(s32 *) ((u8 *) v1 + 0x20) = -1;
                }
                break;
            case -1:
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0xc) = 0;
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0xe) = 0;
                v4 = func_0206eab8();
                *(s32 *) ((u8 *) v4) = *(s32 *) ((u8 *) v4 + 4) * *(s32 *) ((u8 *) v4) + *(s32 *) ((u8 *) v4 + 8);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 6) =
                    (u16) ((u32) (((u32) * (s32 *) ((u8 *) v4) >> 0x10) * 0x60) >> 0x10) + 0x50;
                v5 = func_0206eab8();
                *(s32 *) ((u8 *) v5) = *(s32 *) ((u8 *) v5 + 4) * *(s32 *) ((u8 *) v5) + *(s32 *) ((u8 *) v5 + 8);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 8) =
                    (u16) ((u32) (((u32) * (s32 *) ((u8 *) v5) >> 0x10) * 0x60) >> 0x10) + 0x30;
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0x1a) = 0x1f;
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0x1a) = 0x10;
                *(s32 *) ((u8 *) v1 + 0x20) = 1;
                *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                break;
            case 1:
                (*(s32 *) ((u8 *) v1 + 0x1c))++;
                v6 = *(s32 *) ((u8 *) v1 + 0x1c);
                if (v6 < 0x5a) {
                    v7 = v6 * 0x1800;
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0xe) = v7 / 0x5a;
                    v8 = *(s32 *) ((u8 *) v1 + 0x30);
                    *(u16 *) ((u8 *) v8 + 0xc) = *(u16 *) ((u8 *) v8 + 0xe);
                    v9 = *(s32 *) ((u8 *) v1 + 0x1c);
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0x1a) = 0x10 - (v9 << 4) / 0x5a;
                    return;
                }
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x30) + 0xe) = 0;
                v10 = *(s32 *) ((u8 *) v1 + 0x30);
                *(u16 *) ((u8 *) v10 + 0xc) = *(u16 *) ((u8 *) v10 + 0xe);
                v11 = func_0206eab8();
                *(s32 *) ((u8 *) v11) = *(s32 *) ((u8 *) v11 + 4) * *(s32 *) ((u8 *) v11) + *(s32 *) ((u8 *) v11 + 8);
                *(s32 *) ((u8 *) v1 + 0x28) = (u16) ((u32) (((u32) * (s32 *) ((u8 *) v11) >> 0x10) * 0x10e) >> 0x10);
                *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                *(s32 *) ((u8 *) v1 + 0x20) = 9;
                break;
            case 9:
                (*(s32 *) ((u8 *) v1 + 0x1c))++;
                if (*(s32 *) ((u8 *) v1 + 0x1c) > *(s32 *) ((u8 *) v1 + 0x28)) {
                    *(s32 *) ((u8 *) v1 + 0x20) = -1;
                }
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (v1 + 0x30));
        *(s32 *) ((u8 *) v1 + 0x10) = 1;
    }
}

struct Unk020d37a0 *func_0201c9a8(void) {
    data_020d37a0.mUnk_00 = 0;
    return (struct Unk020d37a0 *) (&data_020d37a0);
}

void func_0201c8e8(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d34b8 = 0;
    data_020d34b0 = -1;
    func_0201c800();
    func_0201c7a4();
    func_0201c690();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0201c078, 0x10);
    func_0202f564((s32(*)()) func_0201c740, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0201c8b4;
    v1->mUnk_14 = (s32(*)()) func_0201c874;
    func_0202c1a0(1);
    func_0202edb0(1);
}

void func_0201c8b4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d34b8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0201c874(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d34c4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

s32 func_0201c800(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0x60 vs 0x5c); 9 words differ (first +0x14)
void func_0201c7a4(void) {
    struct Unk02080b14 *v1;
    struct Unk0201c7a4Z *v2;
    s32 v3;
    struct Unk0201c7a4Z b0;
    u8 b28[28];
    u8 b56[32];

    v1 = &data_02080b14;
    v2 = &b0;
    for (v3 = 5; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    func_0202e4c4(&b0, 0);
    func_0202e4c4(b28, 0);
    func_0202e4c4(b56, 0);
}

void func_0201c740(void) {
    struct Unk0201c740Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = -v1->mUnk_1c;
    *(volatile s32 *) 0x400101c = 0x1ff & (v2 / 4);
    v3 = v1->mUnk_1c;
    *(volatile s32 *) 0x400001c = 0x1ff & (v3 / 4);
}

// non-matching: size: 8 bytes larger (0xb8 vs 0xb0); 24 words differ (first +0x8)
void func_0201c690(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u8 b4[284];

    v1 = (s32) b4;
    for (v2 = 0x11; v2 != 0; v2--) {
        *(struct Unk0201c690Z *) ((u8 *) v1) = *(struct Unk0201c690Z *) ((u8 *) data_02080b68);
    }
    *(struct Unk0201c690Y *) ((u8 *) v1) = *(struct Unk0201c690Y *) ((u8 *) data_02080b68);
    v3 = (s32) &data_020d34c4;
    v4 = (s32) b4;
    v5 = 0;
    do {
        func_0202e0b8((struct Unk020226d0 *) v4, (struct Unk020d34c4 *) v3);
        v5++;
        v3 += 0x68;
        v4 += 0x28;
    } while (v5 < 7);
    func_0202e404(1, 2, 5, 3, (void *) ((s32) data_020a9838));
    func_0202e404(1, 2, 3, 1, (void *) ((s32) data_020a9858));
    func_0202e38c(3);
}
