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

u8 data_020a9838[32] = "data/com/obj/cook_U_oj00.NCLR";
u8 data_020a9858[40] = "data/is/menu/obj/info_U03_oj000.NCLR";
struct Unk0201ccd8W data_020a9db4[6] = {
    {0x36, 0x94, 0x6e, 3}, {0x50, 0x60, 0x64, 2}, {0x40, 0x80, 0x5a, 2},
    {0x30, 0xa0, 0x6e, 4}, {0x4a, 0x6a, 0x46, 2}, {0, 0, 0, 1},
};
s32 data_020d37a0;

void *func_0201cfa4(u8 *a0) {
    s32 v3;
    s32 v5;
    struct Unk0201cfa4Z *v6;
    s32 v4;
    struct Unk020d3328 *v1;
    struct Unk020a7358 *v2;

    v1 = func_020197fc();
    if (func_020197fc()->mUnk_16 == 1) {
        v2 = v1->mUnk_24;
        v3 = v2->mUnk_14;
        if (v3 == 5) {
            return v2;
        }
        v4 = data_020a9db4[v3].mUnk_0c << 1;
    } else {
        v4 = 4;
    }
    data_020d37a0 = 1;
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
    return (struct Unk0201cfa4Z *) &data_020d37a0;
}

void func_0201ccd8(void) {
    struct Unk0201ccd8Y *v1;
    s32 v2;
    struct Unk021139dc *v3;
    u16 v4;
    struct Unk021139dc *v5;
    u16 v6;
    struct Unk021139dc *v7;
    struct Unk021139dc *v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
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
            v4 = data_020a9db4[v1->mUnk_24].mUnk_04;
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            if (v4 == 0) {
                v6 = v5->mUnk_00 >> 0x10;
            } else {
                v6 = (u32) ((v5->mUnk_00 >> 0x10) * v4) >> 0x10;
            }
            v9 = data_020a9db4[v1->mUnk_24].mUnk_00;
            v1->mUnk_30->mUnk_06 = v9 + v6;
            v7 = func_0206eab8();
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v1->mUnk_30->mUnk_08 =
                data_020a9db4[v1->mUnk_24].mUnk_08 - (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x14) >> 0x10);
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
        case 0x63:
            func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_30));
            v1->mUnk_10 = 1;
            break;
    }
}

void func_0201c9bc(void) {
    struct Unk0201ccd8Y *v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    struct Unk021139dc *v11;

    v1 = func_0202f368();
    if (data_020d37a0 == 0) {
        v1->mUnk_20 = 0x63;
    }
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_30 = func_0202b024(1, v1->mUnk_2c, 0, -1, 1);
            v1->mUnk_30->mUnk_0a = 0x28;
            v3 = func_0206eab8();
            v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
            v1->mUnk_28 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x168) >> 0x10);
            v1->mUnk_30->mUnk_1a = 0;
            v1->mUnk_20 = -2;
            break;
        case -2:
            v1->mUnk_1c++;
            if (v1->mUnk_1c > v1->mUnk_28) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = -1;
            }
            break;
        case -1:
            v1->mUnk_30->mUnk_0c = 0;
            v1->mUnk_30->mUnk_0e = 0;
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            v1->mUnk_30->mUnk_06 = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x60) >> 0x10) + 0x50;
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            v1->mUnk_30->mUnk_08 = (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0x60) >> 0x10) + 0x30;
            v1->mUnk_30->mUnk_1a = 0x1f;
            v1->mUnk_30->mUnk_1a = 0x10;
            v1->mUnk_20 = 1;
            v1->mUnk_1c = 0;
            break;
        case 1:
            v1->mUnk_1c++;
            v6 = v1->mUnk_1c;
            if (v6 < 0x5a) {
                v7 = v6 * 0x1800;
                v1->mUnk_30->mUnk_0e = v7 / 0x5a;
                v8 = v1->mUnk_30;
                v8->mUnk_0c = v8->mUnk_0e;
                v9 = v1->mUnk_1c;
                v1->mUnk_30->mUnk_1a = 0x10 - (v9 << 4) / 0x5a;
                return;
            }
            v1->mUnk_30->mUnk_0e = 0;
            v10 = v1->mUnk_30;
            v10->mUnk_0c = v10->mUnk_0e;
            v11 = func_0206eab8();
            v11->mUnk_00 = v11->mUnk_04 * v11->mUnk_00 + v11->mUnk_08;
            v1->mUnk_28 = (u16) ((u32) ((v11->mUnk_00 >> 0x10) * 0x10e) >> 0x10);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 9;
            break;
        case 9:
            v1->mUnk_1c++;
            if (v1->mUnk_1c > v1->mUnk_28) {
                v1->mUnk_20 = -1;
            }
            break;
        case 0x63:
            func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_30));
            v1->mUnk_10 = 1;
            break;
    }
}

struct Unk0201cfa4Z *func_0201c9a8(void) {
    data_020d37a0 = 0;
    return (struct Unk0201cfa4Z *) &data_020d37a0;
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
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0201c7a4(void) {
    struct Unk02019338 b0[3] = {
        {{3, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    func_0202e4c4(&b0[0], 0);
    func_0202e4c4(&b0[1], 0);
    func_0202e4c4(&b0[2], 0);
}

void func_0201c740(void) {
    struct Unk0201c740Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = -v1->mUnk_1c;
    reg_G2S_DB_BG3OFS = 0x1ff & (v2 / 4);
    v3 = v1->mUnk_1c;
    reg_G2_BG3OFS = 0x1ff & (v3 / 4);
}

void func_0201c690(void) {
    s32 v5;
    struct Unk020226d0 b4[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D00_oj01.NCBR", "data/is/menu/obj/info_D00_oj01.NCER", 0,
          "data/is/menu/obj/info_D00_oj01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U00_oj00.NCGR", 0, "data/is/menu/obj/info_U00_oj00.NCER",
          "data/is/menu/obj/info_U00_oj00.NANR", "data/is/menu/obj/info_U00_oj00.NCLR"}},
        {{2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (v5 = 0; v5 < 7; v5++) {
        func_0202e0b8(&b4[v5], &(&data_020d34c4)[v5]);
    }
    func_0202e404(1, 2, 5, 3, data_020a9838);
    func_0202e404(1, 2, 3, 1, data_020a9858);
    func_0202e38c(3);
}
