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

u8 data_020b7100[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct Unk020d34c4 data_0210d1c0;
struct Unk020d34c4 data_0210d228;
struct Unk020d34c4 data_0210d290;
struct Unk020d34c4 data_0210d2f8;

void func_0203c10c(void) {
    struct Unk0203c10cZ *v1;

    v1 = func_0202f368();
    if (func_0202bdf4(data_0210d364[2]) == 0) {
        return;
    }
    v1->mUnk_28 = 0;
    func_0202b1a0((struct Unk0206dd7c **) &data_0210d364[2]);
    func_0202b1a0((struct Unk0206dd7c **) &data_0210d364[3]);
    if ((v1->mUnk_24 & 2) == 0) {
        v1->mUnk_00 = (s32(*)()) func_0203c058;
        return;
    }
    func_0203be8c();
}

void func_0203c058(void) {
    struct Unk0203c058Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    if (v1->mUnk_28 <= 0x10) {
        if (v1->mUnk_28 % 4 == 0) {
            data_0210d364[v2]->mUnk_10 -= v2 == 0 ? 0xccc : -0xccc;
            data_0210d364[v2]->mUnk_08 += 4;
        }
    } else {
        v1->mUnk_28 = 0;
        data_0210d364[v2]->mUnk_10 = 0;
        data_0210d364[v2]->mUnk_08 = 0x60;
        v1->mUnk_00 = (s32(*)()) func_0203bf5c;
        return;
    }
    v1->mUnk_28++;
}

void func_0203bf5c(void) {
    struct Unk0203bf5cZ *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    v3 = v2 == 0 ? -4 : 4;
    if ((v2 == 0 && data_0210d364[v2]->mUnk_06 > 0x5a) || (v2 == 1 && data_0210d364[v2]->mUnk_06 < 0x96)) {
        data_0210d364[v2]->mUnk_06 += v3;
        return;
    }
    data_0210d364[v2]->mUnk_06 = v2 * 0x3c + 0x5a;
    v1->mUnk_34 = v1->mUnk_34 ^ 1;
    if (v1->mUnk_34 == 0) {
        func_0206de68((s16) (data_0210d364[0]->mUnk_06 - 0x32), 0x7d, 0, 5);
    } else {
        func_0206de68((s16) (data_0210d364[1]->mUnk_06 + 0x32), 0x7d, 0, 4);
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
        data_0210d114[v1] = 0;
    }
    func_0203bc7c();
}

s32 func_0203bd34(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    func_0202e404(0, 1, 5, 8, data_020b7100);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0203bcb0(void) {
    void *v1 = func_0202f368();
    struct Unk020226d0 b0[4] = {
        {{0, 0, "data/tonaki/obj/MG022_sp00.NCBR", "data/tonaki/obj/MG022_sp00.NCER", "data/tonaki/obj/MG022_sp00.NANR",
          "data/tonaki/obj/MG022_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_0202e0b8(&b0[0], &data_0210d1c0);
    func_0202e0b8(&b0[1], &data_0210d228);
    func_0202e0b8(&b0[2], &data_0210d290);
    func_0202e0b8(&b0[3], &data_0210d2f8);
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
    return func_02019b4c(&data_0210d2f8);
}

static inline u16 func_0203b950_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_0203b950(void) {
    s32 v1;

    func_0202f368();
    data_0210d114[0] = func_0202b024(1, &data_0210d1c0, 3, -1, 0xa);
    func_0202b014(data_0210d114[0], 0x82, 0x50, 0xc);
    data_0210d114[0]->mUnk_1a = 0;
    data_0210d114[1] = func_0202b024(1, &data_0210d1c0, 4, -1, 2);
    func_0202b014(data_0210d114[1], 0x82, 0x50, 0x23);
    for (v1 = 0; v1 <= 0x28; v1++) {
        data_0210d114[v1 + 2] = func_0202b024(1, &data_0210d1c0, -1, 0, 0);
        data_0210d114[v1 + 2]->mUnk_0a = 0xb;
        func_0202bfe4(data_0210d114[v1 + 2], func_0203b950_inline(2));
        data_0210d114[v1 + 2]->mUnk_06 = -0x14;
    }
    data_0210d114[0x2a] = func_0202b024(1, &data_0210d228, 0, -1, 0);
    func_0202b014(data_0210d114[0x2a], 0x82, 0x50, data_0210d114[1]->mUnk_0a + 1);
    for (v1 = 0; v1 < 4; v1++) {
        data_0210d0f4[v1].mUnk_00 = func_0202b024(1, &data_0210d1c0, 0, -1, 0);
        data_0210d0f4[v1].mUnk_06 = 0x14;
        data_0210d0f4[v1].mUnk_04 = v1 * 0xffff / 4;
        data_0210d0f4[v1].mUnk_00->mUnk_06 =
            data_0210d0f4[v1].mUnk_06 * data_0207c53c->mUnk_00[(data_0210d0f4[v1].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
            0x82;
        data_0210d0f4[v1].mUnk_00->mUnk_08 =
            data_0210d0f4[v1].mUnk_06 * data_0207c53c->mUnk_00[(data_0210d0f4[v1].mUnk_04 >> 4) * 2] / 0x1000 + 0x50;
        data_0210d0f4[v1].mUnk_00->mUnk_0a = v1 * 5 + 0xf;
    }
    func_0206de68(0x80, 0x51, 4, -1);
}
