#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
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
#include "main/code_0203058c.h"
#include "main/code_0203089c.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020b05e4[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct Unk020d34c4 data_0210b2d8;
struct Unk020d34c4 data_0210b478;
u8 data_0210b4e0[104];

void func_02031ac0(void) {
    struct Unk02031ac0Y *v1;
    s32 v3;
    s32 v4;
    s32 v10;

    v1 = func_0202f368();
    v4 = v1->mUnk_30 + 0x32;
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v3 = v1->mUnk_28;
    if (v3 <= 8) {
        return;
    }
    if (data_020b0618[data_0210b54c].mUnk_04 == 1) {
        if (v3 < 0xd) {
            data_0210b584.mUnk_e0->mUnk_0c += 0x64;
            data_0210b584.mUnk_e0->mUnk_0e += 0x64;
            for (v10 = 0; v10 < 0x1a; v10++) {
                data_0210b584.mUnk_00[v10]->mUnk_0c += 0x190;
                data_0210b584.mUnk_00[v10]->mUnk_0e += 0x190;
            }
        } else if (v3 < 0x11) {
            data_0210b584.mUnk_e0->mUnk_0c -= 0x64;
            data_0210b584.mUnk_e0->mUnk_0e -= 0x64;
            for (v10 = 0; v10 < 0x1a; v10++) {
                data_0210b584.mUnk_00[v10]->mUnk_0c -= 0x190;
                data_0210b584.mUnk_00[v10]->mUnk_0e -= 0x190;
            }
        }
    }
    if (v1->mUnk_28 < 0x11) {
        return;
    }
    if (data_0210b584.mUnk_00[v1->mUnk_32]->mUnk_1a == 0) {
        *v1->mUnk_2c += 0x19;
    } else {
        *v1->mUnk_2c += 1;
    }
    data_0210b584.mUnk_00[v1->mUnk_32]->mUnk_1a = 0x14;
    data_0210b550[v1->mUnk_32] = 0x10;
    for (v10 = 0; v10 < 0x1a; v10++) {
        if (data_0210b550[v10] > 0) {
            data_0210b550[v10]--;
            if (data_0210b550[v10] == 0) {
                data_0210b584.mUnk_00[v10]->mUnk_1a = 0;
            }
        }
    }
    if (*v1->mUnk_2c > v1->mUnk_38) {
        *v1->mUnk_2c = v1->mUnk_38;
    }
    func_0202b1a0((struct Unk0206dd7c **) &data_0210b584.mUnk_00[v4]);
    *v1->mUnk_34 -= 1;
    v1->mUnk_10 = 1;
}

void func_02031a8c(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02031a00(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02031918();
    func_02031878();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020317b8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_020319c0;
    func_0202c1a0(1);
}

void func_020319c0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x43; v1++) {
        data_0210b1cc.mUnk_00[v1] = 0;
    }
    func_02034174();
    func_02031844();
}

s32 func_02031918(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_0202e404(0, 1, 5, 8, data_020b05e4);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02031878(void) {
    struct Unk020226d0 b0[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG023_sp10.NCBR", "data/tonaki/obj/MG023_sp10.NCER", "data/tonaki/obj/MG023_sp10.NANR",
          "data/tonaki/obj/MG023_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_0202e0b8(&b0[0], &data_0210b2d8);
    func_0202e0b8(&b0[1], (struct Unk020d34c4 *) data_0210b340);
    func_0202e0b8(&b0[2], (struct Unk020d34c4 *) data_0210b3a8);
    func_0202e0b8(&b0[4], &data_0210b478);
    func_0202e0b8(&b0[5], (struct Unk020d34c4 *) data_0210b4e0);
    func_0202e0b8(&b0[3], (struct Unk020d34c4 *) data_0210b410);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02031844(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210b2d8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_020317b8(void) {
    struct Unk020317b8Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    func_02031694();
    func_020312f0();
    func_02034394(&data_0210b2d8, data_0210b4e0);
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = 2;
    v1->mUnk_32 = v1->mUnk_30;
    v1->mUnk_34 = v2;
    v1->mUnk_36 = 7;
    v1->mUnk_38 = v2;
    v1->mUnk_3a = 1;
    for (v3 = 0; v3 < 0x14; v3++) {
        data_0210b1a4[v3] = 0;
    }
    v1->mUnk_00 = (s32(*)()) func_02031788;
}

void func_02031788(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x35);
    *v1 = (s32(*)()) func_0203089c;
}

void func_02031694(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210b4e0);
    v2 = func_0202b024(4, data_0210b410, 0, -1, 0);
    data_0210b1cc.mUnk_00[0x2c] = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210b410, 1, -1, 0);
    data_0210b1cc.mUnk_00[0x2d] = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210b410, -1, 0, 0);
    data_0210b1cc.mUnk_00[3] = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    data_0210b1cc.mUnk_00[2] = v5;
    func_0202b014(v5, 0x14, 0xa8, 0);
}

void func_020312f0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    v1 = func_0202b024(1, data_0210b340, 1, -1, 1);
    data_0210b1cc.mUnk_00[0] = v1;
    func_0202b014(v1, 0x80, -0x32, 3);
    data_0210b1cc.mUnk_00[0]->mUnk_0c = 0x800;
    v2 = func_0202b024(1, data_0210b3a8, 6, -1, 0);
    data_0210b1cc.mUnk_00[0x34] = v2;
    func_0202b014(v2, 0x81, 0x47, 0xa);
    v3 = func_0202b024(1, data_0210b3a8, 7, -1, 0);
    data_0210b1cc.mUnk_00[1] = v3;
    func_0202b014(v3, 0x81, 0x47, 9);
    for (v4 = 0; v4 < 6; v4++) {
        v5 = v4 + 0x2e;
        data_0210b1cc.mUnk_00[v5] = func_0202b024(1, &data_0210b2d8, -1, 6, 0);
        func_0202b014(data_0210b1cc.mUnk_00[v5], -0x32, 0x47, 1);
    }
    v6 = func_0202b024(1, data_0210b3a8, 3, -1, 0);
    v7 = data_0210b1cc.mUnk_00[0];
    data_0210b1cc.mUnk_00[0x40] = v6;
    func_0202b014(v6, 0x80, -0x32, (s16) (v7->mUnk_0a - 1));
    v8 = func_0202b024(1, &data_0210b2d8, 1, -1, 0);
    data_0210b1cc.mUnk_00[0x3e] = v8;
    func_0202b014(v8, 0xb4, 0xb3, 3);
    v9 = func_0202b024(1, &data_0210b2d8, 0, -1, 0);
    data_0210b1cc.mUnk_00[0x3f] = v9;
    func_0202b014(v9, 0x98, 0xb4, 2);
    v10 = func_0202b024(1, &data_0210b2d8, 9, -1, 0);
    data_0210b1cc.mUnk_00[0x42] = v10;
    func_0202b014(v10, -0x32, 0x9f, 1);
    v11 = func_0202b024(1, &data_0210b2d8, -1, 8, 0x10);
    data_0210b1cc.mUnk_00[0x35] = v11;
    func_0202b014(v11, 0x74, 0x77, 2);
    v12 = func_0202b024(1, &data_0210b2d8, -1, 8, 0);
    data_0210b1cc.mUnk_00[0x36] = v12;
    func_0202b014(v12, 0x8e, 0x77, 2);
    v13 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0x10);
    data_0210b1cc.mUnk_00[0x37] = v13;
    func_0202b014(v13, 0x60, 0x63, 0xc);
    v14 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0);
    data_0210b1cc.mUnk_00[0x38] = v14;
    func_0202b014(v14, 0xa2, 0x63, 0xc);
    v15 = func_0202b024(1, &data_0210b2d8, -1, 8, 0x10);
    data_0210b1cc.mUnk_00[0x39] = v15;
    func_0202b014(v15, 0x74, 0x54, 0xc);
    v16 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0);
    data_0210b1cc.mUnk_00[0x3a] = v16;
    func_0202b014(v16, 0x8e, 0x54, 0xc);
    v17 = func_0202b024(1, &data_0210b2d8, -1, 0xd, 0x10);
    data_0210b1cc.mUnk_00[0x3b] = v17;
    func_0202b014(v17, 0x74, 0x6c, 0xc);
    v18 = func_0202b024(1, &data_0210b2d8, -1, 0xd, 0);
    data_0210b1cc.mUnk_00[0x3c] = v18;
    func_0202b014(v18, 0x8e, 0x6c, 0xc);
}
