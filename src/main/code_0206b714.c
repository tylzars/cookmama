#include "main/code_0206b714.h"
#include "code_020015b0.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_0205b34c.h"
#include "main/code_0205cc84.h"
#include "main/code_0206aa8c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0206c3a4(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0206c338;
}

void func_0206c338(void) {
    struct Unk0206c338Z *v1;

    v1 = func_0202f368();
    data_020beb1c[v1->mUnk_44]();
    if (v1->mUnk_44 == 5) {
        return;
    }
    if (v1->mUnk_50 == 2) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_40 != 6) {
        return;
    }
    v1->mUnk_56 = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0206c2b8;
}

void func_0206c2b8(void) {
    struct Unk0206c2b8Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_56 == 0) {
        v2 = v1->mUnk_40;
        if (v2 == 6) {
            func_02019818(0);
        } else if (v2 >= 4) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_56 = v1->mUnk_56 + 1;
    if (func_02019808() == 3) {
        data_02113520 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0206c1fc(void) {
    struct Unk0206c1fcW *v1;

    v1 = func_0202f368();
    if (v1->mUnk_56 == 0) {
        v1->mUnk_48 = 1;
        v1->mUnk_38->mUnk_06 = 0xc0;
        v1->mUnk_38->mUnk_08 = 0x30;
        v1->mUnk_38->mUnk_1a = 0x1f;
        v1->mUnk_56 = 1;
    }
    if (v1->mUnk_4c == 0) {
        return;
    }
    func_0202ec14(0xb);
    func_0202bda4(v1->mUnk_28);
    func_0202bda4(v1->mUnk_2c);
    func_0202c03c(v1->mUnk_28, 1);
    func_0202c03c(v1->mUnk_2c, 2);
    v1->mUnk_28->mUnk_1a = 0x1f;
    v1->mUnk_2c->mUnk_1a = 0x1f;
    v1->mUnk_56 = 0;
    v1->mUnk_4c = 0;
    v1->mUnk_48 = v1->mUnk_4c;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size: 4 bytes larger (0xdc vs 0xd8); 13 words differ (first +0x54)
void func_0206c124(void) {
    struct Unk0206c124X *v1;
    struct Unk021139ac *v2;
    s32 v3;
    struct Unk0202add4 b0;
    struct Unk0206c124V b8;

    v1 = func_0202f368();
    v2 = func_0206e764();
    if (v1->mUnk_56 == 0) {
        v1->mUnk_38->mUnk_06 = 0x30;
        v1->mUnk_38->mUnk_08 = 0x60;
        v1->mUnk_56 = 1;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    b0.mUnk_04 = v2->mUnk_00;
    b0.mUnk_00 = b0.mUnk_04;
    b0.mUnk_06 = v2->mUnk_02;
    v3 = b0.mUnk_06;
    b8.mUnk_00 = -0x10;
    b8.mUnk_04 = 0x70;
    b0.mUnk_02 = v3;
    b8.mUnk_02 = 0x20;
    b8.mUnk_06 = 0xa0;
    if (func_0202add4(&b0, (struct Unk0202add4 *) (&b8)) != 1) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_56 = 0;
    v1->mUnk_30->mUnk_1a = 0x1f;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0206c030(void) {
    struct Unk0206c030V *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (v1->mUnk_56 == 0) {
        v1->mUnk_48 = 2;
        v1->mUnk_38->mUnk_06 = 0xe0;
        v1->mUnk_38->mUnk_08 = 0x90;
        v1->mUnk_3c->mUnk_06 = 0xa0;
        v1->mUnk_3c->mUnk_08 = 0x90;
        v1->mUnk_3c->mUnk_1a = 0x1f;
        v1->mUnk_56 = 1;
    }
    if (v1->mUnk_4c == 0) {
        return;
    }
    func_0202ec14(0xb);
    if (v1->mUnk_4c == 2) {
        func_0202c03c(v1->mUnk_34, 4);
    } else {
        func_0202c03c(v1->mUnk_34, 1);
    }
    v1->mUnk_34->mUnk_1a = 0x1f;
    v1->mUnk_3c->mUnk_1a = 0;
    v1->mUnk_38->mUnk_1a = v1->mUnk_3c->mUnk_1a;
    v1->mUnk_56 = 0;
    v1->mUnk_4c = 0;
    v1->mUnk_48 = v1->mUnk_4c;
    v1->mUnk_1c->mUnk_20 = 4;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size, frame: 52 bytes smaller (0x170 vs 0x1a4); 35 words differ (first +0x0)
void func_0206be8c(void) {
    struct Unk0206be8cX *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_50;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 > 0x50) {
            return;
        }
        if (v4 < 0x40) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x30) {
            return;
        }
        if (v5 > 0x60) {
            return;
        }
        v1->mUnk_1c->mUnk_20 = 1;
        v1->mUnk_50 = 1;
        v1->mUnk_52 = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_50 = 0;
            v1->mUnk_1c->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 < v1->mUnk_52) {
            v1->mUnk_50 = 0;
            v1->mUnk_1c->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x30 && v7 <= 0x60) {
            if (v6 >= 0x78) {
                func_0202bfe4(v1->mUnk_20, 0);
                func_0202bfe4(v1->mUnk_28, 1);
                func_0202ec14(0x21);
                v1->mUnk_20->mUnk_1a = 0x1f;
                v1->mUnk_50 = 2;
            }
            v1->mUnk_52 = v3->mUnk_00;
            return;
        }
        v1->mUnk_50 = 0;
        v1->mUnk_1c->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_20) == 0) {
        return;
    }
    v1->mUnk_56 = 0;
    v1->mUnk_50 = 0;
    v1->mUnk_1c->mUnk_20 = 5;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size, frame: 52 bytes smaller (0x164 vs 0x198); 35 words differ (first +0x0)
void func_0206bcf4(void) {
    struct Unk0206bcf4X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_50;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0xb0) {
            return;
        }
        if (v4 > 0xc0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x30) {
            return;
        }
        if (v5 > 0x60) {
            return;
        }
        v1->mUnk_1c->mUnk_20 = 1;
        v1->mUnk_50 = 1;
        v1->mUnk_52 = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_50 = 0;
            v1->mUnk_1c->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 > v1->mUnk_52) {
            v1->mUnk_50 = 0;
            v1->mUnk_1c->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x30 && v7 <= 0x60) {
            if (v6 <= 0x88) {
                func_0202bfe4(v1->mUnk_24, 2);
                func_0202bfe4(v1->mUnk_2c, 3);
                func_0202ec14(0x21);
                v1->mUnk_24->mUnk_1a = 0x1f;
                v1->mUnk_50 = 2;
            }
            v1->mUnk_52 = v3->mUnk_00;
            return;
        }
        v1->mUnk_50 = 0;
        v1->mUnk_1c->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_24) == 0) {
        return;
    }
    v1->mUnk_56 = 0;
    v1->mUnk_50 = 0;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size: 8 bytes larger (0xe0 vs 0xd8); 17 words differ (first +0x10)
void func_0206bc1c(void) {
    struct Unk0206bc1cV *v1;
    s32 v2;
    struct Unk0206bc1cX *v3;
    s32 v4;
    struct Unk0206bc1cW *v5;
    s32 v6;
    struct Unk0206bc1cX *v7;
    struct Unk0206bc1cW *v8;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_56 = v1->mUnk_56 + 1;
    do {
        v3 = &v1->mUnk_00[v2];
        v2++;
        v4 = v1->mUnk_56 * 0x88;
        (*(struct Unk0206bc1cZ **) ((u8 *) v3 + 0x20))->mUnk_08 = 0x48 - v4 / 0x10;
    } while (v2 <= 5);
    v5 = v1->mUnk_34;
    v5->mUnk_08 = v5->mUnk_08 - 0x10;
    if (v1->mUnk_56 != 0x10) {
        return;
    }
    func_0206ce88();
    v6 = 0;
    v1->mUnk_56 = v6;
    do {
        v7 = &v1->mUnk_00[v6];
        v6++;
        (*(struct Unk0206bc1cY **) ((u8 *) v7 + 0x20))->mUnk_08 = 0x48;
        (*(struct Unk0206bc1cY **) ((u8 *) v7 + 0x20))->mUnk_1a = 0;
    } while (v6 <= 5);
    v8 = v1->mUnk_34;
    v8->mUnk_08 = v8->mUnk_08 - 0x10;
    v1->mUnk_40 = v1->mUnk_40 + 1;
    if (v1->mUnk_40 < 6) {
        v1->mUnk_44 = 0;
    } else {
        v1->mUnk_44 = v1->mUnk_44 + 1;
    }
}

void func_0206bc10(void) {
    func_0202f368();
}

void func_0206bb90(void) {
    struct Unk0205d0fcY *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_021135f4, 1, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x60;
    v1->mUnk_1c->mUnk_08 = 0x48;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = 2;
    v1->mUnk_14 = (s32(*)()) func_0206ba5c;
    v1->mUnk_00 = (s32(*)()) func_0206ba6c;
}

// non-matching: regs, order: 14 words differ (first +0xc8)
void func_0206ba6c(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 != 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = 2;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 4) {
            func_0202c03c(v1->mUnk_1c, 1);
            v1->mUnk_1c->mUnk_06 = 0x60;
            v1->mUnk_1c->mUnk_08 = 0x48;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 != 5) {
            return;
        }
        func_0202c03c(v1->mUnk_1c, 2);
        v1->mUnk_1c->mUnk_06 = 0xa0;
        v1->mUnk_1c->mUnk_08 = 0x48;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = (s16) ((struct Unk0206ba6cX *) data_0207c53c)[v3 + ((u32) (v3 >> 4) >> 0x1b) >> 9].mUnk_00 * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_0206ba5c(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

void func_0206b9b4(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0211337c = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
    }
    func_0206b8d4();
    func_0206b854();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0206b714, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206b978;
    v1->mUnk_14 = (s32(*)()) func_0206b95c;
    func_0202c1a0(1);
}

void func_0206b978(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_0211337c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_0211337c = 0;
    }
}

void func_0206b95c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0206b820();
}

s32 func_0206b8d4(void) {
    s32 v1;
    struct Unk0206b8d4Y b4;

    b4.mUnk_00 = data_02084878.mUnk_00;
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

// non-matching: size, frame: 12 bytes larger (0x8c vs 0x80); 18 words differ (first +0x8)
void func_0206b854(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk0206b854Z *) ((u8 *) v1) = *(struct Unk0206b854Z *) ((u8 *) data_02084894);
    }
    *(struct Unk0206b854Y *) ((u8 *) v1) = *(struct Unk0206b854Y *) ((u8 *) data_02084894);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02113380));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_021133e8));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_02113450));
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_021134b8));
}

void func_0206b820(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113380;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0206b714(void) {
    struct Unk0206b714Y *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk0206b714Z *v4;
    struct Unk0206b714W b0;

    v1 = func_0202f368();
    v2 = func_020197fc();
    b0.mUnk_00 = data_0208486c.mUnk_00;
    b0.mUnk_02 = data_0208486c.mUnk_02;
    b0.mUnk_04 = data_0208486c.mUnk_04;
    b0.mUnk_06 = data_0208486c.mUnk_06;
    b0.mUnk_08 = data_0208486c.mUnk_08;
    func_02019b4c(data_021134b8);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (v2->mUnk_16 == 4) {
        func_02038394((s16) ((s16) * (s16 *) ((u8 *) &b0 + (v2->mUnk_30.mUnk_00 << 1)) * 0x3c));
    } else {
        func_02038394(0xe10);
    }
    func_0206b624();
    for (v3 = 0; v3 < 0xc; v3++) {
        v4 = (struct Unk0206b714Z *) func_0202f564((s32(*)()) func_0206af60, 0x11);
        v4->mUnk_24 = v1;
        v4->mUnk_28 = v3;
    }
    v1->mUnk_24 = (struct Unk0206b714Z *) func_0202f564((s32(*)()) func_0206ad64, 0x10);
    func_0202f564((s32(*)()) func_0206e510, 0x15);
    v1->mUnk_00 = (s32(*)()) func_0206b5f4;
}
