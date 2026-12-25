#include "main/code_0201d884.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d068.h"
#include "main/code_020222d8.h"
#include "main/code_02025e9c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020a9e14[40] = "data/is/menu/obj/info_U01_oj000.NCLR";
s32 (*data_020d379c)();
u8 data_020d3874[104];
u8 data_020d38dc[208];
s32 data_020d3ae4;

void func_0201e490(void) {
    struct Unk020d3328 *v1;
    s32 (**v2)();

    v1 = func_020197fc();
    v2 = func_0202f368();
    if (v1->mUnk_1c != 0) {
        return;
    }
    func_0201e130(1);
    *v2 = (s32(*)()) func_0201e150;
}

void func_0201e150(void) {
    struct Unk020d3328 *v1;
    struct Unk0201e150X *v2;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    struct Unk021139dc *v18;

    func_0206e764();
    v1 = func_020197fc();
    v2 = func_0202f368();
    switch (v2->mUnk_20) {
        case 0:
            func_0202ed64();
            func_0202bab0(4, 1);
            func_0202bab0(1, 1);
            func_0202f318(1);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            v2->mUnk_24 = 0;
            break;
        case 1:
            if (func_0202cab4() != 0) {
                return;
            }
            v2->mUnk_28 = func_0202b024(1, func_020383a4(), v2->mUnk_24, -1, 1);
            func_0202b014(v2->mUnk_28, 0x80, 0x60, 0);
            v2->mUnk_28->mUnk_0e = 0;
            v4 = v2->mUnk_28;
            v4->mUnk_0c = v4->mUnk_0e;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v5 = v2->mUnk_1c;
            if (v5 <= 9) {
                v6 = v2->mUnk_28;
                v6->mUnk_0c = v6->mUnk_0c + 0x200;
                v7 = v2->mUnk_28;
                v7->mUnk_0e = v7->mUnk_0c;
                return;
            }
            if (v5 <= 0xb) {
                v8 = v2->mUnk_28;
                v8->mUnk_0c = v8->mUnk_0c - 0x100;
                v9 = v2->mUnk_28;
                v9->mUnk_0e = v9->mUnk_0c;
                return;
            }
            v2->mUnk_28->mUnk_0e = 0x1000;
            v10 = v2->mUnk_28;
            v10->mUnk_0c = v10->mUnk_0e;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            func_0202ec14(0xd);
            break;
        case 3:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c < 9) {
                return;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 4:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v11 = v2->mUnk_1c;
            if (v11 <= 4) {
                v12 = v2->mUnk_28;
                v12->mUnk_0c = v12->mUnk_0c + 0x100;
                v13 = v2->mUnk_28;
                v13->mUnk_0e = v13->mUnk_0c;
                return;
            }
            if (v11 <= 0xb) {
                v14 = v2->mUnk_28;
                v14->mUnk_0c = v14->mUnk_0c - 0x200;
                v15 = v2->mUnk_28;
                v15->mUnk_0e = v15->mUnk_0c;
                return;
            }
            v2->mUnk_28->mUnk_0e = 0;
            v16 = v2->mUnk_28;
            v16->mUnk_0c = v16->mUnk_0e;
            v2->mUnk_1c = 0;
            v2->mUnk_24 = v2->mUnk_24 + 1;
            v17 = v2->mUnk_24;
            if (v17 > 2) {
                v2->mUnk_20 = v2->mUnk_20 + 1;
            } else {
                v2->mUnk_28->mUnk_18 = v17;
                v2->mUnk_20 = 2;
            }
            break;
        case 5:
            func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_28));
            func_0202bab0(4, 0);
            func_0202bab0(1, 0);
            func_0202f318(0);
            if (v1->mUnk_16 == 4) {
                func_0202edb0(2);
            } else {
                v18 = func_0206eab8();
                v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
                func_0202edb0((u16) ((u16) ((u32) ((v18->mUnk_00 >> 0x10) * 4) >> 0x10) + 3));
            }
            v2->mUnk_10 = 1;
            v2->mUnk_20 = 0x63;
            func_0201e130(0);
            break;
        case 0x63:
            break;
    }
}

s32 func_0201e140(void) {
    return data_020d3ae4;
}

void func_0201e130(s32 a0) {
    data_020d3ae4 = a0;
}

void func_0201e07c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d379c = 0;
    func_0201df2c();
    func_0201de94();
    func_0201de04();
    if (func_020197fc()->mUnk_16 == 3) {
        func_0201dd98();
    }
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0201d884, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0201e03c;
    v1->mUnk_14 = (s32(*)()) func_0201dfd0;
    func_0202c1a0(1);
    func_0202edb0(7);
}

void func_0201e03c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    if (data_020d379c == 0) {
        return;
    }
    func_0202ed64();
    v1->mUnk_1c = data_020d379c;
    v1->mUnk_00 = (s32(*)()) func_0202f834;
}

void func_0201dfd0(void) {
    s32 v4;
    struct Unk020d34c4 *v3;
    s32 (*v2)();
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    v2 = v1->mUnk_17c;
    if (v2 != 0) {
        v2();
        v1->mUnk_17c = 0;
    }
    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v3 = &data_020d380c;
    v4 = 0;
    do {
        func_0202e5e0(v3);
        v4++;
        v3++;
    } while (v4 < 7);
    func_0202e5e0((struct Unk020d34c4 *) data_020d37a4);
}

s32 func_0201df2c(void) {
    s32 v1;

    if (func_020197fc()->mUnk_17c == 0) {
        func_0202c490();
        func_0202c3c4();
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1800;
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 7, 0xc);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0201de94(void) {
    struct Unk02019338 b0[3] = {
        {{3, "data/is/food/bg/menu_000a.NCGR", "data/is/food/bg/menu_000a.NCLR", "data/is/food/bg/menu_000a.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/food/bg/menu_000b.NCGR", "data/is/food/bg/menu_000b.NCLR", "data/is/food/bg/menu_000b.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/menu/bg/info_U02_bg00*.NCGR", "data/is/menu/bg/info_U02_bg000.NCLR",
          "data/is/menu/bg/info_U02_bg000.NSCR"},
         0,
         0,
         1},
    };

    if (func_020197fc()->mUnk_16 == 1) {
        func_02019338(&b0[0]);
        func_0202e4c4(&b0[0], 0);
    } else {
        func_0202274c((struct Unk0202274c *) &b0[1], func_020197fc()->mUnk_04);
        func_0202e4c4(&b0[1], 0);
    }
    *(vu16 *) HW_BG_PLTT = 0x7fdc;
    func_0202e4c4(&b0[2], 0);
}

void func_0201de04(void) {
    s32 v5;
    struct Unk020226d0 b4[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D02_oj00*.NCBR", "data/is/menu/obj/info_D02_oj000.NCER",
          "data/is/menu/obj/info_D02_oj000.NANR", "data/is/menu/obj/info_D02_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/MG_steam.NCBR", "data/is/menu/obj/MG_steam.NCER", "data/is/menu/obj/MG_steam.NANR",
          "data/is/menu/obj/MG_steam.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR", "data/is/menu/obj/info_U02_oj00.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj000.NCER",
          "data/is/menu/obj/info_U01_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (v5 = 0; v5 < 7; v5++) {
        func_0202e0b8(&b4[v5], &(&data_020d380c)[v5]);
    }
    func_0202e404(1, 2, 0, 3, data_020a9e14);
    func_0202e38c(3);
}

void func_0201dd98(void) {
    struct Unk020226d0 b0[2] = {
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
    };

    if (func_020226d0(&b0[0], func_020197fc()->mUnk_00) != 0) {
        func_0202e0b8(&b0[0], (struct Unk020d34c4 *) data_020d37a4);
        return;
    }
    func_0202e0b8(&b0[1], (struct Unk020d34c4 *) data_020d37a4);
}

void func_0201d884(void) {
    struct Unk021139ac *v1;
    struct Unk020d3328 *v3;
    s32 v9;
    struct Unk0201d700Z *v2;
    s32 v14;
    s32 v18;
    s32 v19;

    v1 = func_0206e764();
    v2 = func_0202f368();
    v3 = func_020197fc();
    switch (v2->mUnk_20) {
        case 0:
            if (v3->mUnk_17c != 0 &&
                (func_020195ac(v3->mUnk_10)->mUnk_04 == 0x38 || func_020195ac(v3->mUnk_10)->mUnk_04 == 0x43)) {
                func_0202afa0(0x2000, 0, 0x10);
            }
            func_0201d700(v2);
            if (v3->mUnk_24->mUnk_14 != 5) {
                func_0201cfa4(data_020d38dc);
            }
            func_0201d674();
            v2->mUnk_24 = func_02019290();
            v2->mUnk_20 = v2->mUnk_20 - 1;
            break;
        case -1:
            if (func_0202cab4() != 0) {
                return;
            }
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 0x1e) {
                return;
            }
            v2->mUnk_1c = 0;
            for (v9 = 0; v9 < 6; v9++) {
                v2->mUnk_2c[v9 + 5] = func_0202b024(1, data_020d3874, -1, v9, 0);
                func_0202b014(v2->mUnk_2c[v9 + 5], 0x80, 0x60, 0);
            }
            v2->mUnk_20 = v2->mUnk_20 - 1;
            break;
        case -2:
            if (func_0202bdf4(v2->mUnk_50) != 1) {
                return;
            }
            func_0202bea8(v2->mUnk_30, 0x2000);
            func_0202bea8(v2->mUnk_34, 0x2000);
            func_0202ec14(5);
            v2->mUnk_20 = 1;
            break;
        case 1:
            if (func_0202bdf4(v2->mUnk_30) != 1) {
                return;
            }
            if (v2->mUnk_1c == 0) {
                func_0202ec14(8);
                for (v14 = 0; v14 < 6; v14++) {
                    func_0202be24(3, v2->mUnk_2c[v14 + 5]);
                }
            }
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 0xc) {
                return;
            }
            func_0201d61c(v2->mUnk_24);
            if (v2->mUnk_24 > 0x63) {
                v2->mUnk_54 = func_0202b024(4, data_020d39ac, -1, 1, 0);
                func_0202b014(v2->mUnk_54, 0x80, 0x78, 0x1e);
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 2:
            if (func_0202bdf4(v2->mUnk_54) != 1) {
                return;
            }
            v18 = v2->mUnk_24;
            if (v18 > 9) {
                v19 = 0;
                if (v18 < 0x64) {
                    v19 = v18 / 0xa;
                }
                v2->mUnk_58 = func_0202b024(4, data_020d39ac, -1, v19, 0);
                func_0202b014(v2->mUnk_58, 0x9c, 0x78, 0x1e);
            }
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 3:
            if (func_0202bdf4(v2->mUnk_58) != 1) {
                return;
            }
            v2->mUnk_5c = func_0202b024(4, data_020d39ac, -1, v2->mUnk_24 % 0xa, 0);
            func_0202b014(v2->mUnk_5c, 0xb8, 0x78, 0x1e);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 4:
            if (func_0202bdf4(v2->mUnk_5c) != 1) {
                return;
            }
            func_0202f564((s32(*)()) func_0201d068, 0x10);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 5:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c >= 0x474) {
                func_0202ec14(2);
                v2->mUnk_28 = (s32(*)()) func_02026298;
                v2->mUnk_20 = 0x63;
            }
            if (v1->mUnk_04 != 1) {
                return;
            }
            func_0202ec14(2);
            v2->mUnk_28 = (s32(*)()) func_02026298;
            v2->mUnk_20 = 0x63;
            break;
        case 0x63:
            func_0202be24(3, v2->mUnk_30);
            func_0202be24(3, v2->mUnk_34);
            func_0202bea8(v2->mUnk_30, 0x2000);
            func_0202bea8(v2->mUnk_34, 0x2000);
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 0x64:
            if (func_0202bdcc(v2->mUnk_30) == 6 && v2->mUnk_1c == 0) {
                func_0202ec14(6);
                v2->mUnk_1c = 1;
            }
            if (func_0202bdf4(v2->mUnk_30) != 1) {
                return;
            }
            data_020d379c = v2->mUnk_28;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
    }
}
