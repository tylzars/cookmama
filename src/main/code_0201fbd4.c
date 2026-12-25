#include "main/code_0201fbd4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201f504.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 (*data_020d3f08)();
u8 data_020d3fa4[104];
u8 data_020d4074[104];
u8 data_020d40dc[104];

void func_0201ffb8(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d3f04 = 1;
    data_020d3f08 = 0;
    data_020d3f0c = 0x2710;
    data_020d3f10 = 0;
    func_0201fee8();
    func_0201fea8();
    func_0201fe1c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0201fcb0, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0201ff84;
    v1->mUnk_14 = (s32(*)()) func_0201ff44;
    func_0202c1a0(1);
}

void func_0201ff84(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d3f08;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0201ff44(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = data_020d3f3c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

s32 func_0201fee8(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0201fea8(void) {
    struct Unk02019338 b0 = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    func_0202e4c4(&b0, 0);
    func_02038554();
}

void func_0201fe1c(void) {
    s32 v1;
    struct Unk020226d0 b0[5] = {
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", "data/com/obj/MG_c_ksp00.NANR",
          "data/com/obj/MG_c_ksp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp00.NCBR", "data/is/game/obj/MG028_sp00.NCER",
          "data/is/game/obj/MG028_sp00.NANR", "data/is/game/obj/MG028_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp10.NCBR", "data/is/game/obj/MG028_sp10.NCER",
          "data/is/game/obj/MG028_sp10.NANR", "data/is/game/obj/MG028_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER", "data/com/obj/MG_yaji00.NANR",
          "data/com/obj/MG_yaji00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020383bc(0);
    func_0206ce78(&data_020d3f10, 0x2710);
    for (v1 = 0; v1 < 5; v1++) {
        func_0202e0b8(&b0[v1], &data_020d3f3c[v1]);
    }
    func_0202e38c(3);
}

void func_0201fcb0(void) {
    struct Unk0201fbf8Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    func_0206e764();
    v1 = func_0202f368();
    func_020197fc();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            func_020537c4(data_020d3f14, 0, 0x28);
            func_0201fbf8(v1);
            func_02019b4c(data_020d40dc);
            func_0201fbd4();
            func_0202f564((s32(*)()) func_02038288, 0x15);
            func_02038394(0x474);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (func_0201e140() != 0) {
                return;
            }
            func_02038384(1);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (data_020d3f04 == 0) {
                v1->mUnk_20 = v2 + 1;
            }
            break;
        case 3:
            func_02038384(0);
            v3 = 0;
            v4 = data_020d3f10;
            if (v4 < 7500.0) {
                v3 = 2;
            } else if (v4 < 9500.0) {
                v3 = 1;
            }
            func_02019818(v3);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            if (func_02019808() == 3) {
                data_020d3f08 = (s32(*)()) func_02019c34;
                v1->mUnk_20 = 0x63;
            }
            break;
    }
}

void func_0201fbf8(struct Unk0201fbf8Z *a0) {
    a0->mUnk_24 = func_0202b024(1, data_020d3f3c, 2, -1, 0);
    func_0202b014(a0->mUnk_24, 0x80, 0x60, 0x1e);
    a0->mUnk_28 = func_0202b024(1, data_020d3fa4, 0, -1, 0);
    func_0202b014(a0->mUnk_28, 0x80, 0x60, 0x14);
    a0->mUnk_2c = func_0202b024(1, data_020d4074, -1, 2, 0);
    func_0202b014(a0->mUnk_2c, 0xe0, 0x54, 0xa);
}

void func_0201fbd4(void) {
    func_020197fc();
    func_0202f564((s32(*)()) func_0201f504, 0x10);
}
