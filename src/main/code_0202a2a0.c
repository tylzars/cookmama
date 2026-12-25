#include "main/code_0202a2a0.h"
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
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028a64.h"
#include "main/code_020296cc.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020af9fc[36] = "data/is/menu/obj/info_U_eye.NCLR";
char data_020afa20[36] = "data/is/menu/bg/info_D04_bg00.NCLR";
u8 data_020d5158[104];

s32 func_0202add4(struct Unk0202add4 *a0, struct Unk0202add4 *a1) {
    if (a0->mUnk_00 <= a1->mUnk_04 && a0->mUnk_04 >= a1->mUnk_00 && a0->mUnk_02 <= a1->mUnk_06 &&
        a0->mUnk_06 >= a1->mUnk_02) {
        return 1;
    }
    return 0;
}

void func_0202adb8(s32 *a0, s32 a1, s32 a2) {
    if (*a0 < a1) {
        *a0 = a1;
    }
    if (*a0 > a2) {
        *a0 = a2;
    }
}

void func_0202ad9c(s16 *a0, s32 a1, s32 a2) {
    if (*a0 < a1) {
        *a0 = a1;
    }
    if (*a0 > a2) {
        *a0 = a2;
    }
}

void func_0202ad80(u16 *a0, u32 a1, u32 a2) {
    if (*a0 < a1) {
        *a0 = a1;
    }
    if (*a0 > a2) {
        *a0 = a2;
    }
}

void func_0202ad64(s8 *a0, s32 a1, s32 a2) {
    if (*a0 < a1) {
        *a0 = a1;
    }
    if (*a0 > a2) {
        *a0 = a2;
    }
}

void func_0202ad48(u8 *a0, u32 a1, u32 a2) {
    if (*a0 < a1) {
        *a0 = a1;
    }
    if (*a0 > a2) {
        *a0 = a2;
    }
}

s32 func_0202acbc(void *a0, s32 a1) {
    struct Unk0211399c *v1;
    struct Unk0202add4 b0;
    struct Unk0202add4 b8;

    v1 = func_0206e770();
    if (a1 != 0) {
        return 0;
    }
    if (v1->mUnk_04 == 1 && func_0202cab4() == 0) {
        func_0202ae20(a0, &b8);
        b0.mUnk_04 = v1->mUnk_00;
        b0.mUnk_00 = b0.mUnk_04;
        b0.mUnk_06 = v1->mUnk_02;
        b0.mUnk_02 = b0.mUnk_06;
        return func_0202add4(&b0, &b8);
    }
    return 0;
}

s32 func_0202ac30(void *a0, s32 a1) {
    struct Unk021139ac *v1;
    struct Unk0202add4 b0;
    struct Unk0202add4 b8;

    v1 = func_0206e764();
    if (a1 != 0) {
        return 0;
    }
    if (v1->mUnk_04 == 1 && func_0202cab4() == 0) {
        func_0202ae20(a0, &b8);
        b0.mUnk_04 = v1->mUnk_00;
        b0.mUnk_00 = b0.mUnk_04;
        b0.mUnk_06 = v1->mUnk_02;
        b0.mUnk_02 = b0.mUnk_06;
        return func_0202add4(&b0, &b8);
    }
    return 0;
}

void func_0202ac14(void) {
    data_020d4ef4 = 0;
    func_0202ab04();
}

void func_0202abf8(void) {
    data_020d4ef4 = 1;
    func_0202ab04();
}

void func_0202ab04(void) {
    struct Unk02008cf8B *v1;

    func_0201955c(0);
    func_0202f7e0();
    v1 = func_0202f368();
    func_020197fc();
    data_020d4ee8 = 0;
    data_020d4ef8 = 0;
    data_020d4f04 = 0;
    data_020d4f0c = 0;
    data_020d4efc = 0;
    func_02027e18();
    func_0202aa1c();
    func_0202a970();
    func_0202a888();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0202a458, 0x10);
    func_0202f564((s32(*)()) func_0202a824, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0202aad0;
    v1->mUnk_14 = (s32(*)()) func_0202aa90;
    func_0202c1a0(1);
    func_0202edb0(1);
}

void func_0202aad0(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d4ee8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0202aa90(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d4fb8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

s32 func_0202aa1c(void) {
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

void func_0202a970(void) {
    struct Unk02019338 b4[5] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/menu/bg/info_D03_bg03.NCGR", "data/is/menu/bg/info_D03_bg03.NCLR",
          "data/is/menu/bg/info_D03_bg03.NSCR"},
         0,
         0,
         1},
        {{2, "data/is/menu/bg/info_D04_bg00.NCGR", 0, "data/is/menu/bg/info_D04_bg00.NSCR"}, 0, 2, 3},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    if (data_020d4ef4 == 1) {
        func_0202e4c4(&b4[0], 0);
    } else {
        func_0202e4c4(&b4[1], 0);
    }
    func_0202e4c4(&b4[2], 0);
    func_0202e4c4(&b4[3], 0);
    func_0202e4c4(&b4[4], 0);
    func_0202e404(0, 1, 1, 1, data_020afa20);
}

void func_0202a888(void) {
    s32 v7;
    struct Unk020226d0 b4[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U_eye.NCGR", 0, "data/is/menu/obj/info_U_eye.NCER",
          "data/is/menu/obj/info_U_eye.NANR"}},
        {{2, "data/is/menu/obj/level_icon.NCGR", 0, "data/is/menu/obj/level_icon.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };
    struct Unk020226d0 b284[2] = {
        {{0, 0, "data/is/menu/obj/info_D05_oj00*.NCBR", "data/is/menu/obj/info_D05_oj000.NCER",
          "data/is/menu/obj/info_D05_oj000.NANR", "data/is/menu/obj/info_D05_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
    };

    if (data_020d4ef4 == 0) {
        func_020537dc(&b4[1], &b284[0], 0x28);
    } else {
        func_020537dc(&b4[1], &b284[1], 0x28);
    }
    for (v7 = 0; v7 < 7; v7++) {
        func_0202e0b8(&b4[v7], &(&data_020d4fb8)[v7]);
    }
    func_0202e404(1, 2, 5, 3, data_020af9fc);
    func_0202e38c(3);
}

void func_0202a824(void) {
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

void func_0202a458(void) {
    struct Unk0202a2a0Z *v1;
    struct Unk020d3328 *v2;
    s32 v4;

    func_0206e764();
    v1 = func_0202f368();
    v2 = func_020197fc();
    switch (v1->mUnk_20) {
        case 0:
            v2->mUnk_1a = 0;
            data_020d4efc = 1;
            func_0202a2a0(v1);
            func_0202f564((s32(*)()) func_02028a64, 0x10);
            func_0202f564((s32(*)()) func_02027fac, 0x10)->mUnk_24 = 3;
            func_0202f564((s32(*)()) func_02027fac, 0x10)->mUnk_24 = 2;
            func_0202f564((s32(*)()) func_02027fac, 0x10)->mUnk_24 = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (func_0202cab4() != 0) {
                return;
            }
            func_0202bea8(v1->mUnk_44, 0x1000);
            func_0202bea8(v1->mUnk_4c, 0x1000);
            func_0202bea8(v1->mUnk_28, 0x2000);
            func_0202bea8(v1->mUnk_2c, 0x2000);
            func_0202ec14(5);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c == 1) {
                func_020296cc(data_020d4f08);
            }
            if (func_0202bdf4(v1->mUnk_28) != 1) {
                return;
            }
            func_0202ec14(0x15);
            v4 = data_020d4ef4;
            data_020d4efc = 0;
            if (v4 == 0 && data_020d4ef8 == 0) {
                func_0202a244();
            }
            v1->mUnk_20 = 0xa;
            break;
        case 0xa:
            if (data_020d4f0c != 1) {
                return;
            }
            data_020d4efc = 3;
            func_0202be24(3, v1->mUnk_28);
            func_0202be24(3, v1->mUnk_2c);
            func_0202bea8(v1->mUnk_28, 0x2000);
            func_0202bea8(v1->mUnk_2c, 0x2000);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x4d;
            func_0202ec14(0x16);
            break;
        case 0x4d:
            if (func_0202bdcc(v1->mUnk_28) == 6 && v1->mUnk_1c == 0) {
                func_0202ec14(6);
                v1->mUnk_1c = 1;
            }
            if (data_020d4efc == 6) {
                return;
            }
            if (func_0202bdf4(v1->mUnk_28) != 1) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 8) {
                switch (data_020d4ef8) {
                    case 0:
                    case 2:
                    case 3:
                        func_0202ec14(5);
                        func_0202be24(1, v1->mUnk_28);
                        func_0202be24(1, v1->mUnk_2c);
                        data_020d4f0c = 0;
                        if (data_020d4ef8 == 3) {
                            func_0202f564((s32(*)()) func_02029d08, 0x10);
                        } else if (data_020d4ef8 == 2) {
                            func_0202f564((s32(*)()) func_02029b50, 0x10);
                        } else {
                            func_020296cc(data_020d4f08);
                        }
                        data_020d4efc = 5;
                        v1->mUnk_20 = 2;
                        break;
                    case 1:
                        func_0202f564((s32(*)()) func_02029790, 0x10);
                        func_0202ed64();
                        v1->mUnk_20 = 0x58;
                        break;
                }
                break;
            }
            data_020d4efc = 4;
            break;
        case 0x58:
            if (func_0203047c() == 1) {
                return;
            }
            func_0202ec14(5);
            func_0202be24(1, v1->mUnk_28);
            func_0202be24(1, v1->mUnk_2c);
            data_020d4f0c = 0;
            data_020d4efc = 5;
            v1->mUnk_20 = 2;
            break;
    }
}

void func_0202a2a0(struct Unk0202a2a0Z *a0) {
    a0->mUnk_24 = func_0202b024(1, &data_020d4fb8, 4, -1, 0);
    func_0202b014(a0->mUnk_24, 0x80, 0x60, 0x1d);
    a0->mUnk_28 = func_0202b024(1, &data_020d4fb8, -1, 0, 0);
    func_0202b014(a0->mUnk_28, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_28, 0);
    a0->mUnk_2c = func_0202b024(1, &data_020d4fb8, -1, 1, 0);
    func_0202b014(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_2c, 0);
    if (data_020d4ef4 == 0) {
        a0->mUnk_44 = func_0202b024(4, data_020d50f0, -1, 3, 0);
    } else {
        a0->mUnk_44 = func_0202b024(4, data_020d50f0, -1, 4, 0);
    }
    func_0202b014(a0->mUnk_44, 0x80, 0x60, 2);
    a0->mUnk_48 = func_0202b024(4, data_020d5158, -1, 0, 0x800);
    func_0202b014(a0->mUnk_48, 0x80, 0x60, 0);
    a0->mUnk_4c = func_0202b024(4, data_020d50f0, -1, 0, 0);
    func_0202b014(a0->mUnk_4c, 0x80, 0x60, 3);
    func_0202bea8(a0->mUnk_44, 0);
    func_0202bea8(a0->mUnk_4c, 0);
}
