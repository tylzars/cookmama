#include "main/code_02069df8.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02067940.h"
#include "main/code_020692b4.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0206a9e4(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_021132a8 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
    }
    func_0206a904();
    func_0206a8a0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0206a7b8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206a9a8;
    v1->mUnk_14 = (s32(*)()) func_0206a98c;
    func_0202c1a0(1);
}

void func_0206a9a8(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_021132a8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_021132a8 = 0;
    }
}

void func_0206a98c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0206a86c();
}

s32 func_0206a904(void) {
    s32 v1;
    struct Unk0206a904Y b4;

    b4.mUnk_00 = data_02084828.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0206a8a0(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02084844.mUnk_00;
    func_0202e0b8(v1, &data_021132ac);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) data_02113314);
}

void func_0206a86c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_021132ac;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 2);
}

void func_0206a7b8(void) {
    s32 (**v1)();
    struct Unk020d3328 *v2;
    struct Unk0206a7b8Z b0;

    v1 = func_0202f368();
    v2 = func_020197fc();
    b0.mUnk_00 = data_0208481c.mUnk_00;
    b0.mUnk_02 = data_0208481c.mUnk_02;
    b0.mUnk_04 = data_0208481c.mUnk_04;
    b0.mUnk_06 = data_0208481c.mUnk_06;
    b0.mUnk_08 = data_0208481c.mUnk_08;
    func_02019b4c(data_02113314);
    func_0206ce78(v1 + 18, 0x1e);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (v2->mUnk_16 == 4) {
        func_02038394(*(s16 *) ((u8 *) &b0 + (v2->mUnk_30.mUnk_00 << 1)));
    } else {
        func_02038394(0xe10);
    }
    func_0206a6a4();
    *v1 = (s32(*)()) func_0206a668;
}

void func_0206a6a4(void) {
    struct Unk0206a6a4Y *v1;
    struct Unk02067af4Z *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021132ac, 7, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0xa;
    v1->mUnk_1c = func_0202b024(1, &data_021132ac, 1, -1, 1);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_0a = 0x28;
    v1->mUnk_20 = func_0202b024(1, &data_021132ac, 0, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = -0x20;
    v1->mUnk_20->mUnk_0a = 0x1e;
    v1->mUnk_24 = func_0202b024(1, &data_021132ac, 5, -1, 0);
    v1->mUnk_24->mUnk_06 = 0x80;
    v1->mUnk_24->mUnk_08 = -0x30;
    v1->mUnk_24->mUnk_0a = 0x23;
}

void func_0206a668(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206dd6c(0x80, 0x60);
    *v1 = (s32(*)()) func_0206a518;
}

void func_0206a518(void) {
    struct Unk0206a518Y *v1;
    struct Unk0206a518Z *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0206a518Z *v6;

    v1 = func_0202f368();
    func_02069df8();
    if (v1->mUnk_28 != 2) {
        func_0206a15c();
    } else {
        v2 = v1->mUnk_24;
        if (v2->mUnk_08 > -0x30) {
            v1->mUnk_3c = v1->mUnk_3c + 1;
            if (v1->mUnk_3c == 0x18) {
                func_0202ec14(0x20);
            }
            v3 = v1->mUnk_3c;
            v4 = v3 % 0x1e;
            v5 = ((struct Unk0206a518X *) data_0207c53c)[(v4 << 0x10) / 0x1e >> 4].mUnk_00 << 4;
            v1->mUnk_24->mUnk_06 = v5 / 0x1000 + 0x80;
            v6 = v1->mUnk_24;
            v6->mUnk_08 = v6->mUnk_08 - 2;
        } else {
            v2->mUnk_06 = 0x80;
            v1->mUnk_24->mUnk_08 = -0x30;
            v1->mUnk_28 = 0;
            v1->mUnk_38 = 0;
            v1->mUnk_3c = 0;
            v1->mUnk_2c = 0;
        }
    }
    if (v1->mUnk_38 != 0) {
        return;
    }
    if (v1->mUnk_40 != 0) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_48 != 0x1e) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0206a430;
}

void func_0206a430(void) {
    struct Unk0206a430Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_44 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_48 == 0x1e) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_48;
            if (v3 == 0x1e && v1->mUnk_4c == 0) {
                func_02019818(0);
            } else if (v3 >= 0x18) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_44 = v1->mUnk_44 + 1;
    if (func_02019808() == 3) {
        data_021132a8 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0206a15c(void) {
    struct Unk0206a15cY *v1;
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

    v1 = func_0202f368();
    v2 = v1->mUnk_38;
    switch (v2) {
        case 0:
            if (v1->mUnk_28 == 1) {
                v1->mUnk_3c = 0;
                v1->mUnk_38 = 1;
                v3 = v1->mUnk_2c * 0x50;
                v1->mUnk_30 = 0x64 - v3 / 0xa;
                return;
            }
            if (v1->mUnk_40 != 0) {
                return;
            }
            v4 = v1->mUnk_3c;
            if (v4 % 0x3c == 0 && (v5 = v1->mUnk_2c) != 0) {
                v1->mUnk_2c = v5 - 1;
            }
            v1->mUnk_3c = v1->mUnk_3c + 1;
            if (v1->mUnk_3c != 0x78) {
                return;
            }
            v1->mUnk_2c = 0;
            v1->mUnk_3c = 0;
            v1->mUnk_38 = 1;
            v1->mUnk_30 = 0x64;
            break;
        case 1:
            if (v1->mUnk_3c < 0xf) {
                v6 = v1->mUnk_40;
                if (v6 == 1) {
                    return;
                }
                if (v6 == 2) {
                    return;
                }
            }
            v1->mUnk_3c = v1->mUnk_3c + 1;
            v7 = v1->mUnk_30 * 0x1e;
            v8 = v7 / 0x64;
            v9 = (s16) ((struct Unk0206a15cX *) data_0207c53c)[(v1->mUnk_3c << 0xe) / v8 >> 4].mUnk_00 * 0x90;
            v1->mUnk_24->mUnk_08 = v9 / 0x1000 - 0x30;
            if (v1->mUnk_3c != v8) {
                return;
            }
            func_0202bfe4(v1->mUnk_24, 1);
            func_0202bfe4(v1->mUnk_1c, 0);
            func_0202bea8(v1->mUnk_24, 0x64000 / v1->mUnk_30);
            func_0202bea8(v1->mUnk_1c, 0x64000 / v1->mUnk_30);
            v1->mUnk_3c = 0;
            v1->mUnk_38 = 2;
            func_0202ec14(0x1a);
            break;
        case 2:
            if (func_0202bdf4(v1->mUnk_24) != 0) {
                v1->mUnk_28 = 0;
                v1->mUnk_38 = 3;
            }
            break;
        case 3:
            v1->mUnk_3c = v1->mUnk_3c + 1;
            v10 = v1->mUnk_30 * 0x1e;
            v11 = v10 / 0x64;
            v12 = (s16) ((struct Unk0206a15cX *) data_0207c53c)[(v1->mUnk_3c << 0xe) / v11 >> 4].mUnk_00 * 0x90;
            v1->mUnk_24->mUnk_08 = 0x60 - v12 / 0x1000;
            if (v1->mUnk_3c == v11) {
                v1->mUnk_3c = 0;
                v1->mUnk_38 = 0;
            }
            break;
    }
}

// non-matching: regs, order: 20 words differ (first +0x128)
void func_02069df8(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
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

    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x40);
    switch (v2) {
        case 0:
            if (func_02038374() == 2) {
                return;
            }
            if (*(s32 *) ((u8 *) v1 + 0x48) == 0x1e) {
                return;
            }
            if (*(s32 *) ((u8 *) v1 + 0x28) == 2) {
                return;
            }
            if (func_0202ac30((void *) (*(s32 *) ((u8 *) v1 + 0x1c)), 0) == 0) {
                return;
            }
            func_0206dc78(4);
            v3 = *(s32 *) ((u8 *) v1 + 0x38);
            if (v3 == 3) {
                v4 = *(s32 *) ((u8 *) v1 + 0x2c);
                if (v4 < 0xa) {
                    *(s32 *) ((u8 *) v1 + 0x2c) = v4 + 1;
                }
            } else if (v3 == 2 || (v3 == 1 && *(s32 *) ((u8 *) v1 + 0x3c) >= 0xf)) {
                *(s32 *) ((u8 *) v1 + 0x3c) = 0;
                func_0202bda4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)));
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)), 5);
                *(s32 *) ((u8 *) v1 + 0x28) = 2;
                (*(s32 *) ((u8 *) v1 + 0x4c))++;
            }
            v5 = *(s32 *) ((u8 *) v1 + 0x2c) * 0x50;
            *(s32 *) ((u8 *) v1 + 0x34) = 0x64 - v5 / 0xa;
            *(s32 *) ((u8 *) v1 + 0x40) = 1;
            break;
        case 1:
            (*(s32 *) ((u8 *) v1 + 0x44))++;
            v6 = *(s32 *) ((u8 *) v1 + 0x44) << 0xe;
            v7 = (s16) * (s16 *) ((u8 *) data_0207c53c + ((v6 + (v6 >> 0x1f) >> 5 << 1) + 1 << 1)) * 0x18;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 8) = 0x58 - v7 / 0x1000;
            if (*(s32 *) ((u8 *) v1 + 0x44) != 2) {
                return;
            }
            if (*(s32 *) ((u8 *) v1 + 0x28) != 2) {
                func_0202ec14(0x7a);
                func_02069d40(0);
                (*(s32 *) ((u8 *) v1 + 0x48))++;
            } else {
                func_0202ec14(0x7b);
                func_02069d40(1);
            }
            *(s32 *) ((u8 *) v1 + 0x44) = 0;
            *(s32 *) ((u8 *) v1 + 0x40) = 2;
            break;
        case 2:
            (*(s32 *) ((u8 *) v1 + 0x44))++;
            v8 = *(s32 *) ((u8 *) v1 + 0x34) * 0x1e;
            v9 = v8 / 0x64;
            v10 = *(s32 *) ((u8 *) v1 + 0x44);
            v11 = v9 / 4;
            if (v10 <= v11) {
                v12 = *(s16 *) ((u8 *) data_0207c53c + ((u16) ((v10 << 0x10) / v11) >> 4 << 2)) << 2;
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = 0x60 - v12 / 0x1000;
            }
            v13 = *(s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x44) << 0xf) / v9 >> 4 << 2)) + 0x1000;
            v14 = *(s32 *) ((u8 *) v1 + 0x1c);
            if (v13 > 0x1200) {
                v13 = 0x1200;
            }
            *(u16 *) ((u8 *) v14 + 0xe) = v13;
            v15 = *(s32 *) ((u8 *) v1 + 0x1c);
            *(u16 *) ((u8 *) v15 + 0xc) = *(u16 *) ((u8 *) v15 + 0xe);
            if (*(s32 *) ((u8 *) v1 + 0x44) != v9) {
                return;
            }
            if (*(s32 *) ((u8 *) v1 + 0x28) != 2) {
                *(s32 *) ((u8 *) v1 + 0x28) = 1;
            }
            *(s32 *) ((u8 *) v1 + 0x44) = 0;
            *(s32 *) ((u8 *) v1 + 0x40) = 3;
            break;
        case 3:
            (*(s32 *) ((u8 *) v1 + 0x44))++;
            v16 = *(s32 *) ((u8 *) v1 + 0x34) * 0x1e;
            v17 = v16 / 0x64;
            v18 =
                (s16) * (s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x44) << 0xe) / v17 >> 4 << 2)) * 0x78;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 8) = 0x58 - v18 / 0x1000;
            if (*(s32 *) ((u8 *) v1 + 0x44) == v17) {
                *(s32 *) ((u8 *) v1 + 0x44) = 0;
                *(s32 *) ((u8 *) v1 + 0x40) = 0;
            }
            break;
    }
}
