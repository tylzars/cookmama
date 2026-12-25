#include "main/code_0202f8e4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201662c.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_02018074.h"
#include "main/code_02018088.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d068.h"
#include "main/code_02027b44.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

const MBGameRegistry data_02081b18 = {
    "data/is/dl/Child_0.srl",
    L"Cooking Mama",
    L"Cooking Mama Demo Recipe",
    (const u8 *) "data/is/dl/game_icon.nbfc",
    (const u8 *) "data/is/dl/game_icon.nbfp",
    0x218,
    5,
};
u8 data_020b0130[36] = "data/is/menu/obj/info_U01_oj02.NCLR";
u8 data_020b0154[36] = "data/is/menu/obj/info_U02_oj00.NCLR";
s32 data_0210aeb8;
s32 (*data_0210aebc)();
struct Unk020d34c4 data_0210aec0;
u8 data_0210af28[208];
u8 data_0210aff8[104];
u8 data_0210b060[104];
u8 data_0210b0c8[208];
s16 data_0210b198;
s32 data_0210b19c;

s16 *func_02030578(void) {
    data_0210b198 = 0;
    return &data_0210b198;
}

void func_020304b8(void) {
    s32 v1;
    s32 v2;

    v1 = func_020166bc();
    switch (v1) {
        case 0:
            if (func_020184b4(1) == 1) {
                return;
            }
            data_0210b198 = 1;
            data_0210b19c = 0;
            break;
        case 1:
            if (func_02016734((u8 *) &data_02081b18) != 0) {
                return;
            }
            func_02018230();
            break;
        case 9:
            data_0210b198 = 2;
            v2 = func_02018074(4);
            if (v2 == 0) {
                return;
            }
            func_020180a0(func_020185bc(v2), 0);
            break;
    }
}

void func_0203048c(void) {
    data_0210b198 = 3;
    func_0201678c(0);
    func_02018088();
}

s32 func_0203047c(void) {
    return data_0210b198;
}

void func_02030368(void) {
    struct Unk02030368Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            if (data_0210b198 == 0) {
                return;
            }
            v1->mUnk_30 = func_0202b024(4, func_02027e0c(), 0, -1, 0);
            func_0202b014(v1->mUnk_30, 0xf6, 0xb6, 0);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if ((u16) func_020166bc() != 0) {
                func_0202bc4c(v1->mUnk_30, 0x1f);
                if (func_02016684() < 4u) {
                    func_0202c03c(v1->mUnk_30, func_02016684());
                }
            } else {
                func_0202bc4c(v1->mUnk_30, 0);
            }
            if (data_0210b198 == 3) {
                v1->mUnk_20 = v1->mUnk_20 + 1;
            }
            break;
        case 2:
            func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_30));
            v1->mUnk_10 = 1;
            break;
    }
}

void func_020302a0(void) {
    struct Unk02008cf8B *v1;

    func_0201955c(0);
    func_0202f7e0();
    v1 = func_0202f368();
    func_020197fc();
    func_0202ed64();
    data_0210aebc = 0;
    data_0210aeb8 = 0;
    func_020301b4();
    func_0203014c();
    func_0203009c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0202fd50, 0x10);
    func_0202f564((s32(*)()) func_02030054, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0203026c;
    v1->mUnk_14 = (s32(*)()) func_0203022c;
    func_0202c1a0(1);
}

void func_0203026c(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_0210aebc;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0203022c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_0210aec0;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

s32 func_020301b4(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 9, 0x28, 0xc, 7);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

s32 func_0203014c(void) {
    struct Unk02019338 b0[2] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
    };

    func_0202e4c4(&b0[0], 0);
    func_0202e4c4(&b0[1], 0);
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    return 0x5000000;
}

void func_0203009c(void) {
    s32 v5;
    struct Unk020226d0 b4[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/title/obj/cld_D00_oj00*.NCBR", "data/is/title/obj/cld_D00_oj000.NCER", 0,
          "data/is/title/obj/cld_D00_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj02.NCGR", 0, "data/is/menu/obj/info_U01_oj02.NCER",
          "data/is/menu/obj/info_U01_oj02.NANR"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (v5 = 0; v5 < 7; v5++) {
        func_0202e0b8(&b4[v5], &(&data_0210aec0)[v5]);
    }
    func_0202e404(1, 2, 6, 3, data_020b0130);
    func_0202e404(1, 2, 4, 1, data_020b0154);
    func_0202e38c(3);
}

void func_02030054(void) {
    struct Unk0201c740Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = -v1->mUnk_1c;
    *(volatile s32 *) 0x400101c = 0x1ff & (v2 / 4);
}

void func_0202fd50(void) {
    struct Unk021139ac *v1;
    struct Unk0202fb94Z *v2;
    s32 v5;

    v1 = func_0206e764();
    v2 = func_0202f368();
    func_020197fc();
    switch (v2->mUnk_20) {
        case 0:
            func_0202edb0(0);
            func_0202ed98(0xe0);
            func_0202fb94(v2);
            func_0202fb50(0);
            v2->mUnk_20 = -1;
            break;
        case -1:
            if (func_0202cab4() != 0) {
                return;
            }
            func_0202bea8(v2->mUnk_48, 0x1000);
            func_0202bea8(v2->mUnk_50, 0x1000);
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 1;
            break;
        case 1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c >= 0x3c) {
                func_0202bea8(v2->mUnk_2c, 0x1000);
                func_0202bea8(v2->mUnk_30, 0x1000);
                func_0202ec14(5);
                v2->mUnk_20 = v2->mUnk_20 + 1;
            }
        case 2:
            if (func_0202bdf4(v2->mUnk_2c) == 1) {
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 0xa;
            }
            break;
        case 0xa:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c >= 0x78) {
                data_0210aeb8 = 1;
            }
            if (v1->mUnk_04 == 1) {
                func_0202ec14(2);
                v2->mUnk_24 = 0x3e7;
                data_0210aeb8 = 1;
            }
            if (data_0210aeb8 != 1) {
                return;
            }
            func_0202be24(3, v2->mUnk_2c);
            func_0202be24(3, v2->mUnk_30);
            func_0202bea8(v2->mUnk_2c, 0x1000);
            func_0202bea8(v2->mUnk_30, 0x1000);
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 0x4d;
            break;
        case 0x4d:
            if (func_0202bdcc(v2->mUnk_2c) != 6) {
                return;
            }
            func_0202ec14(6);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            if (v2->mUnk_24 <= 0x15) {
                return;
            }
            func_0202ed30(0x3c);
            break;
        case 0x4e:
            if (func_0202bdf4(v2->mUnk_2c) != 1) {
                return;
            }
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v5 = v2->mUnk_1c;
            if (v5 <= 0x1e) {
                return;
            }
            if (v2->mUnk_24 < 0x15) {
                func_0202ec14(5);
                v2->mUnk_24 = v2->mUnk_24 + 1;
                v2->mUnk_34->mUnk_18 = v2->mUnk_24;
                func_0202be24(1, v2->mUnk_2c);
                func_0202be24(1, v2->mUnk_30);
                data_0210aeb8 = 0;
                v2->mUnk_20 = 2;
                return;
            }
            if (v5 > 0x3c) {
                v2->mUnk_20 = 0x63;
                data_0210aebc = (s32(*)()) func_0202abf8;
            }
            break;
    }
}

void func_0202fb94(struct Unk0202fb94Z *a0) {
    a0->mUnk_28 = func_0202b024(1, &data_0210aec0, 4, -1, 0);
    func_0202b014(a0->mUnk_28, 0x80, 0x60, 0x1d);
    a0->mUnk_2c = func_0202b024(1, &data_0210aec0, -1, 0, 0);
    func_0202b014(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_2c, 0);
    a0->mUnk_30 = func_0202b024(1, &data_0210aec0, -1, 1, 0);
    func_0202b014(a0->mUnk_30, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_30, 0);
    a0->mUnk_24 = 0;
    a0->mUnk_34 = func_0202b024(1, data_0210af28, a0->mUnk_24, -1, 0);
    func_0202b014(a0->mUnk_34, 0x80, 0x60, 0x28);
    a0->mUnk_48 = func_0202b024(4, data_0210aff8, -1, 5, 0);
    func_0202b014(a0->mUnk_48, 0x80, 0x60, 2);
    a0->mUnk_4c = func_0202b024(4, data_0210b060, -1, 1, 0);
    func_0202b014(a0->mUnk_4c, 0x40, 0x60, 0);
    a0->mUnk_50 = func_0202b024(4, data_0210aff8, -1, 0, 0);
    func_0202b014(a0->mUnk_50, 0x80, 0x60, 3);
    func_0202bea8(a0->mUnk_48, 0);
    func_0202bea8(a0->mUnk_50, 0);
}

void func_0202fb50(void) {
    s32 v1;
    struct Unk0202f35c *v2;

    v1 = 0;
    do {
        v2 = func_0202f564((s32(*)()) func_0202f934, 0x10);
        v2->mUnk_24 = v1;
        v1++;
        v2->mUnk_28 = 0xa;
    } while (v1 < 0xa);
}

void func_0202f934(void) {
    struct Unk0201d3b0 *v1;
    s32 v2;
    u16 v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v3 = v1->mUnk_28 * 0x1e;
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            if (v3 == 0) {
                v5 = v4->mUnk_00 >> 0x10;
            } else {
                v5 = (u32) ((v4->mUnk_00 >> 0x10) * v3) >> 0x10;
            }
            v1->mUnk_2c = v5;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0xf0) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            v1->mUnk_34[v1->mUnk_24] = func_0202b024(4, data_0210b0c8, -1, 0xb, 0);
            func_0202b014(v1->mUnk_34[v1->mUnk_24], (s16) func_0202f8e4(v1), 0x60, 1);
            func_0202beb4(v1->mUnk_34[v1->mUnk_24]);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (func_0202bdf4(v1->mUnk_34[v1->mUnk_24]) != 1) {
                return;
            }
            v7 = func_0206eab8();
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0xf0) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 3:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            func_0202bfe4(v1->mUnk_34[v1->mUnk_24], 0xb);
            v1->mUnk_20 = v1->mUnk_20 - 1;
            break;
    }
}

s32 func_0202f8e4(struct Unk0201d3b0 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_28;
    v2 = 0x100 / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mUnk_24 * v2;
}
