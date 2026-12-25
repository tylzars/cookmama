#include "main/code_02020884.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201fbd4.h"
#include "main/code_02020080.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020d41c0[104];
u8 data_020d4290[104];
u8 data_020d42f8[104];

void func_02020c50(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d4154;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_02020c10(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = data_020d4158;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

s32 func_02020bb4(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02020b74(void) {
    struct Unk02019338 b0 = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    func_0202e4c4(&b0, 0);
    func_02038554();
}

void func_02020a80(void) {
    s32 v1;
    char *v2;
    s32 v3;
    s32 v4;
    struct Unk020226d0 b0[5] = {
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", "data/com/obj/MG_c_ksp00.NANR",
          "data/com/obj/MG_c_ksp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG034_sp00.NCBR", "data/is/game/obj/MG034_sp00.NCER",
          "data/is/game/obj/MG034_sp00.NANR", "data/is/game/obj/MG034_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG034_sp10.NCBR", "data/is/game/obj/MG034_sp10.NCER",
          "data/is/game/obj/MG034_sp10.NANR", "data/is/game/obj/MG034_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER", "data/com/obj/MG_yaji00.NANR",
          "data/com/obj/MG_yaji00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020383bc(0);
    v1 = func_020197fc()->mUnk_14;
    if (v1 < 0 || v1 > 3) {
        v1 = 0;
    }
    v2 = (char *) b0[2].mUnk_00.mUnk_08;
    v3 = func_020537a0(v2) - 6;
    v2[v3] = v1 + 0x30;
    v2 = (char *) b0[2].mUnk_00.mUnk_0c;
    v3 = func_020537a0(v2) - 6;
    v2[v3] = v1 + 0x30;
    v2 = (char *) b0[2].mUnk_00.mUnk_10;
    v3 = func_020537a0(v2) - 6;
    v2[v3] = v1 + 0x30;
    v2 = (char *) b0[2].mUnk_00.mUnk_14;
    v3 = func_020537a0(v2) - 6;
    v2[v3] = v1 + 0x30;
    for (v4 = 0; v4 < 5; v4++) {
        func_0202e0b8(&b0[v4], &data_020d4158[v4]);
    }
    func_0202e38c(3);
}

void func_02020960(void) {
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
            func_020208a8(v1);
            func_02019b4c(data_020d42f8);
            func_02020884();
            func_0202f564((s32(*)()) func_02038288, 0x15);
            func_02038394(0x384);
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
            if (data_020d414c == 0) {
                v1->mUnk_20 = v2 + 1;
            }
            break;
        case 3:
            func_02038384(0);
            v3 = 0;
            v4 = data_020d4150;
            if (v4 < 2) {
                v3 = 2;
            } else if (v4 < 5) {
                v3 = 1;
            }
            func_02019818(v3);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            if (func_02019808() == 3) {
                data_020d4154 = (s32(*)()) func_02019c34;
                v1->mUnk_20 = 0x63;
            }
            break;
    }
}

void func_020208a8(struct Unk0201fbf8Z *a0) {
    a0->mUnk_24 = func_0202b024(1, data_020d4158, 2, -1, 0);
    func_0202b014(a0->mUnk_24, 0x80, 0x60, 0x1e);
    a0->mUnk_28 = func_0202b024(1, data_020d41c0, 0, -1, 0);
    func_0202b014(a0->mUnk_28, 0x80, 0x60, 0x14);
    a0->mUnk_2c = func_0202b024(1, data_020d4290, -1, 2, 0);
    func_0202b014(a0->mUnk_2c, 0xe0, 0x54, 0xa);
}

void func_02020884(void) {
    func_020197fc();
    func_0202f564((s32(*)()) func_02020080, 0x10);
}
