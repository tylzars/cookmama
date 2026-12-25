#include "main/code_0203c170.h"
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
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203b950.h"
#include "main/code_0203d760.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s16 data_020b7120[6] = {0x5dc, 0x3e8, 0x2bc, 0x1c2, 0x168, 0};
struct Unk020d34c4 data_0210d374;
struct Unk020d34c4 data_0210d3dc;
struct Unk020d34c4 data_0210d444;
u8 data_0210d4ac[104];

void func_0203cb6c(void) {
    struct Unk0203cb6cZ *v1;
    struct Unk021139ac *v2;
    s32 i;

    v1 = func_0202f368();
    v2 = func_0206e764();
    v1->mUnk_26 = v1->mUnk_26 + 1;
    if (v1->mUnk_26 <= 0x1e) {
        for (i = 0; i < v1->mUnk_2a * 4; i++) {
            data_0210d540.mUnk_00[i]->mUnk_06 -= 1;
            data_0210d540.mUnk_00[i]->mUnk_1a = v1->mUnk_26 * 0x1f / 0x1e;
        }
    }
    if (v2->mUnk_04 != 1 && v1->mUnk_26 < 0x190) {
        return;
    }
    v1->mUnk_26 = 0;
    if (v1->mUnk_6a >= v1->mUnk_30) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    if ((v1->mUnk_24 & 2) != 0) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    for (i = 0; i < 0x44; i++) {
        if (i < 0xc || i >= 0x30) {
            func_0202b1a0((struct Unk0206dd7c **) &data_0210d540.mUnk_00[i]);
        }
    }
    for (i = 0; i < 0xc; i++) {
        func_0202b014(data_0210d540.mUnk_00[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), (s16) (i % 6 * 0x14 + 0x28), 2);
        data_0210d7f0[i].mUnk_06 = i;
        data_0210d51c[i] = 1;
    }
    for (i = 0xc; i < 0x24; i++) {
        func_0202b014(data_0210d540.mUnk_00[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), -0x14, 2);
    }
    func_0203830c(0);
    v1->mUnk_00 = (s32(*)()) func_0203da40;
}

void func_0203cae8(void) {
    struct Unk0203cae8Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = v1->mUnk_6a;
    if (v2 >= v1->mUnk_30) {
        v4 = data_0210d518;
        v5 = v4->mUnk_30.mUnk_00;
        v6 = v4->mUnk_30.mUnk_01 - 1;
        if (v6 <= v5) {
            v4->mUnk_30.mUnk_04 = 2;
        }
        v3 = 0;
    } else if (v2 >= 2) {
        v3 = 1;
        data_0210d518->mUnk_30.mUnk_04 = v3;
    } else {
        v3 = 2;
        data_0210d518->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    v1->mUnk_00 = (s32(*)()) func_0203cab4;
}

void func_0203cab4(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0203ca80(struct Unk0202ae20 *a0, struct Unk0202ae20 *a1) {
    u8 b0[8];
    u8 b8[8];

    func_0202ae20(a0, (struct Unk0202add4 *) b0);
    func_0202ae20(a1, (struct Unk0202add4 *) b8);
    return func_0202add4((struct Unk0202add4 *) b0, (struct Unk0202add4 *) b8);
}

void func_0203c9d0(void) {
    struct Unk02008cf8B *v1;
    struct Unk0210b878B *v2;

    v1 = func_0202f368();
    func_020197fc();
    v2 = &func_020197fc()->mUnk_30;
    data_0210d360 = v2;
    v2->mUnk_01 = 5;
    func_0203c90c();
    func_0203c88c();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203c7a8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203c994;
    func_0202c1a0(1);
}

void func_0203c994(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 4; v1++) {
        ((s32 *) data_0210d364)[v1] = 0;
    }
    func_0203c858();
}

s32 func_0203c90c(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0203c88c(void) {
    struct Unk020226d0 b0[4] = {
        {{0, 0, "data/tonaki/obj/MG037_sp00.NCBR", "data/tonaki/obj/MG037_sp00.NCER", "data/tonaki/obj/MG037_sp00.NANR",
          "data/tonaki/obj/MG037_sp00.NCLR"}},
        {{2, "data/tonaki/obj/MG037_up00.NCGR", 0, "data/tonaki/obj/MG037_up00.NCER", "data/tonaki/obj/MG037_up00.NANR",
          "data/tonaki/obj/MG037_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_0202e0b8(&b0[0], &data_0210d374);
    func_0202e0b8(&b0[1], &data_0210d3dc);
    func_0202e0b8(&b0[2], &data_0210d444);
    func_0202e0b8(&b0[3], (struct Unk020d34c4 *) data_0210d4ac);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203c858(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210d374;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0203c7a8(void) {
    struct Unk0203c7a8Z *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v1->mUnk_28 = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_2c = 0x40;
    func_0203c764();
    func_0203c6c0();
    func_0206ce78(&v1->mUnk_30, v1->mUnk_2c);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    if (v2->mUnk_16 != 4) {
        func_02038394(0x5dc);
    } else {
        func_02038394(data_020b7120[data_0210d360->mUnk_00]);
    }
    v1->mUnk_00 = (s32(*)()) func_0203c778;
}

void func_0203c778(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0203c4b4;
}

s32 func_0203c764(void) {
    return func_02019b4c(data_0210d4ac);
}

void func_0203c6c0(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    v2 = 0x5a;
    do {
        data_0210d364[v1] = func_0202b024(1, &data_0210d374, v1, -1, 2);
        func_0202b014(data_0210d364[v1], (s16) v2, 0x60, 0xc);
        v1++;
        v2 += 0x3c;
    } while (v1 < 2);
    func_0206de68((s16) (data_0210d364[0]->mUnk_06 - 0x32), 0x7d, 0, 5);
}

void func_0203c4b4(void) {
    struct Unk0203c170Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s16 v6;
    s16 v7;
    s16 v12;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = v1->mUnk_34;
    if (func_02038374() == 2 || v1->mUnk_30 >= v1->mUnk_2c) {
        if (v1->mUnk_30 >= v1->mUnk_2c) {
            func_0206dc78(2);
        }
        func_0203be8c();
        return;
    }
    if (v1->mUnk_34 == 0) {
        v6 = data_0210d364[v4]->mUnk_06 - 0x30;
    } else {
        v6 = data_0210d364[v4]->mUnk_06 + 0x30;
    }
    v7 = data_0210d364[v4]->mUnk_08 + 0x20;
    if (v3->mUnk_04 == 1 && v6 - 0x30 <= v2->mUnk_00 && v2->mUnk_00 <= v6 + 0x30 && v7 - 0x20 <= v2->mUnk_02 &&
        v2->mUnk_02 <= v7 + 0x20) {
        v1->mUnk_24 = v1->mUnk_24 | 1;
        func_0206dc78(2);
    }
    if (v2->mUnk_04 != 1 && (v1->mUnk_24 & 1) != 0) {
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
        v1->mUnk_00 = (s32(*)()) func_0203c170;
        func_0202ec14(0x1a);
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    if ((v1->mUnk_34 == 0 && v2->mUnk_00 + 0x30 < data_0210d364[1]->mUnk_06) ||
        (v1->mUnk_34 == 1 && v2->mUnk_00 - 0x30 > data_0210d364[0]->mUnk_06)) {
        if (v1->mUnk_34 == 0) {
            v12 = v2->mUnk_00 + 0x30;
        } else {
            v12 = v2->mUnk_00 - 0x30;
        }
        data_0210d364[v4]->mUnk_06 = v12;
    } else {
        data_0210d364[v4]->mUnk_06 = data_0210d364[v1->mUnk_34 ^ 1]->mUnk_06;
    }
}

void func_0203c170(void) {
    s32 v3;
    u16 v7;
    struct Unk0203c170Z *v1;
    s32 v9;
    s16 v10;
    s16 v11;
    s16 v12;

    v1 = func_0202f368();
    v3 = v1->mUnk_34;
    if (v1->mUnk_28 <= 0x10) {
        if (v1->mUnk_28 % 4 == 0) {
            data_0210d364[v3]->mUnk_10 += v3 == 0 ? 0xccc : -0xccc;
            data_0210d364[v3]->mUnk_08 -= 4;
        }
    } else {
        v1->mUnk_28 = 0;
        data_0210d364[v3]->mUnk_08 = 0x50;
        v7 = 0;
        if (v1->mUnk_34 != 0) {
            v7 = 0x10;
        }
        v9 = data_0210d364[1]->mUnk_06 - data_0210d364[0]->mUnk_06;
        if (v9 <= 0xa) {
            if (v1->mUnk_34 == 0) {
                v11 = data_0210d364[v3]->mUnk_06 + 0x10;
            } else {
                v11 = data_0210d364[v3]->mUnk_06 - 0x10;
            }
            data_0210d364[2] = func_0202b024(1, &data_0210d374, -1, 3, v7);
            func_0202b014(data_0210d364[2], v11, 0x5d, 0xd);
            data_0210d364[3] = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34, v7);
            func_0202b014(data_0210d364[3], v11, 0x60, 0xe);
            func_0202ec14(0x32);
        } else if (v9 <= 0x20) {
            v10 = v9;
            if (v1->mUnk_34 == 0) {
                v12 = data_0210d364[v3]->mUnk_06 + v10 / 2;
            } else {
                v12 = data_0210d364[v3]->mUnk_06 - v10 / 2;
            }
            data_0210d364[2] = func_0202b024(1, &data_0210d374, -1, 2, (u16) (v7 | 1));
            func_0202b014(data_0210d364[2], v12, 0x5d, 0xd);
            data_0210d364[2]->mUnk_0c = (v10 << 0xc) / 0x20;
            data_0210d364[3] = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34, v7);
            func_0202b014(data_0210d364[3], v12, 0x60, 0xe);
            v1->mUnk_30 += data_0210d364[1]->mUnk_06 - data_0210d364[0]->mUnk_06;
            if (v1->mUnk_30 >= v1->mUnk_2c) {
                v1->mUnk_30 = v1->mUnk_2c;
                func_02038384(0);
            }
            func_0202ec14(0x32);
        } else {
            if (v1->mUnk_34 == 0) {
                v11 = data_0210d364[v3]->mUnk_06 + 0x10;
            } else {
                v11 = data_0210d364[v3]->mUnk_06 - 0x10;
            }
            data_0210d364[2] = func_0202b024(1, &data_0210d374, -1, 6, v7);
            func_0202b014(data_0210d364[2], v11, 0x5d, 0xc);
            data_0210d364[3] = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34 + 4, v7);
            func_0202b014(data_0210d364[3], v11, 0x60, 0xd);
            v1->mUnk_24 = v1->mUnk_24 | 2;
            func_0202ec14(0x19);
        }
        v1->mUnk_00 = (s32(*)()) func_0203c10c;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
}
