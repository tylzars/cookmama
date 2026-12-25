#include "main/code_020546d8.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_02053a78.h"
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_02111214;
struct Unk020d34c4 data_021112e4;
void (*data_02111484)();

u8 data_020bb7a0[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct Unk0210bc6c *data_0211109c[4];
struct Unk0210bc6c *data_021110ac[3];
struct Unk020d34c4 data_021111ac;
struct Unk020d34c4 data_0211127c;
struct Unk020d34c4 data_0211134c;
struct Unk020d34c4 data_021113b4;
struct Unk020d34c4 data_0211141c;

void func_020552b4(void) {
    func_0202f368();
}

void func_02055278(void) {
    void (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206dd6c(0x80, 0x60);
    *v1 = func_02055238;
}

void func_02055238(void) {
    struct Unk020550dcZ *v1;

    v1 = func_0202f368();
    func_020550dc();
    if (func_02038374() != 2 && v1->mUnk_5c != 0x30) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = func_020551b8;
}

void func_020551b8(void) {
    struct Unk020550dcZ *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_60 == 0) {
        v2 = v1->mUnk_5c;
        if (v2 >= 0x30) {
            func_02019818(0);
        } else if (v2 >= 0x26) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    if (func_02019808() == 3) {
        data_02111484 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_020550dc(void) {
    struct Unk020550dcZ *v1;
    s32 j;
    s32 i;

    v1 = func_0202f368();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x10; j++) {
            if (i == v1->mUnk_1c[j]->mUnk_28 && func_0202ac30(v1->mUnk_1c[j]->mUnk_1c, 0) != 0) {
                func_0206dc78(4);
                func_0202ec14(0x4b);
                v1->mUnk_1c[j]->mUnk_28++;
                v1->mUnk_5c++;
                func_0202c03c(v1->mUnk_1c[j]->mUnk_1c, v1->mUnk_1c[j]->mUnk_24 + v1->mUnk_1c[j]->mUnk_28);
                v1->mUnk_1c[j]->mUnk_1c->mUnk_0a += 0xa;
                if (v1->mUnk_1c[j]->mUnk_28 == 3) {
                    v1->mUnk_1c[j]->mUnk_20->mUnk_1a = 0x1f;
                }
                return;
            }
        }
    }
}

void func_02055010(void) {
    struct Unk0202f834Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 0xd) {
        v2 = 0xc;
    }
    data_02110ff0 = v2;
    func_02054f18();
    func_02054e34();
    func_0202f564(func_0202caf0, 0xff01);
    func_0202f564(func_0206e77c, 5);
    func_0202f564(func_0206e494, 5);
    func_0202f224(1);
    func_0206d550(2, data_020bb704[data_02110ff0].mUnk_02);
    func_020380f0(0);
    func_0202f564(func_02054cf0, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_02054fd4;
    func_0202c1a0(1);
}

void func_02054fd4(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x30; v1++) {
        data_02110ffc.mUnk_00[v1] = 0;
    }
    func_02054e00();
}

s32 func_02054f18(void) {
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
    *(volatile s32 *) 0x4000018 = 0x1b5;
    func_0202e404(0, 1, 5, 8, data_020bb7a0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02054e34(void) {
    struct Unk020226d0 b0[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp10.NCBR", "data/tonaki/obj/MG002_sp10.NCER", "data/tonaki/obj/MG002_sp10.NANR",
          "data/tonaki/obj/MG002_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp00.NCBR", "data/tonaki/obj/MG002_sp00.NCER", "data/tonaki/obj/MG002_sp00.NANR",
          "data/tonaki/obj/MG002_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp01.NCBR", "data/tonaki/obj/MG002_sp01.NCER", 0,
          "data/tonaki/obj/MG002_sp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_020bb704[data_02110ff0].mUnk_00);
    func_0202e0b8(&b0[0], &data_021111ac);
    func_0202e0b8(&b0[1], &data_02111214);
    func_0202e0b8(&b0[2], &data_0211127c);
    func_0202e0b8(&b0[3], &data_021112e4);
    func_0202e0b8(&b0[4], &data_0211134c);
    func_0202e0b8(&b0[5], &data_021113b4);
    func_0202e0b8(&b0[6], &data_0211141c);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02054e00(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_021111ac;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

void func_02054cf0(void) {
    struct Unk02054cf0Z *v2;
    s32 v3;
    struct Unk021110bc *v1;
    s16 v4;
    struct Unk021139dc *v5;

    v2 = func_0202f368();
    v1 = data_021110bc;
    v3 = 0;
    do {
        v1->mUnk_08 = 0;
        v1->mUnk_04 = 0;
        if (data_020bb704[data_02110ff0].mUnk_04 != 1) {
            v4 = 0;
        } else {
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            v4 = (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 2) >> 0x10);
        }
        v1->mUnk_0c = v4;
        v1->mUnk_10 = 0;
        v1->mUnk_14 = 0;
        v3++;
        v1->mUnk_0e = -1;
        v1++;
    } while (v3 < 0xa);
    v2->mUnk_3c = 0;
    v2->mUnk_38 = 0;
    v2->mUnk_24 = -1;
    v2->mUnk_28 = 0;
    v2->mUnk_2a = data_020bb704[data_02110ff0].mUnk_02;
    v2->mUnk_2c = 0;
    v2->mUnk_2e = 0;
    v2->mUnk_32 = 0;
    v2->mUnk_34 = 0;
    func_02054cac();
    func_020546d8();
    v2->mUnk_00 = func_02054cc0;
}

void func_02054cc0(void) {
    void (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x47);
    *v1 = func_02053a78;
}

s32 func_02054cac(void) {
    return func_02019b4c(&data_0211141c);
}

void func_020546d8(void) {
    struct Unk02054cf0Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s16 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    u16 v22;
    s32 v17;
    s32 v18;
    struct Unk021110bc *v19;
    s32 v20;
    struct Unk021139dc *v21;
    s16 v16;
    struct Unk021139dc *v23;
    struct Unk0210bc6c *v24;
    struct Unk0210bc6c *v25;
    struct Unk0210bc6c *v26;
    struct Unk0210bc6c *v27;
    struct Unk0210bc6c *v28;
    struct Unk0210bc6c *v29;
    struct Unk0210bc6c *v30;
    struct Unk0210bc6c *v31;
    struct Unk020546d8V *v32;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021111ac, 4, -1, 0);
    data_02110ffc.mUnk_28 = v2;
    func_0202b014(v2, 0xcd, 0x3c, 3);
    v3 = func_0202b024(1, &data_021111ac, 3, -1, 0);
    data_02110ffc.mUnk_8c = v3;
    func_0202b014(v3, 0xcd, 0x3c, 0x19);
    v4 = func_0202b024(1, &data_021112e4, 1, -1, 0);
    data_02110ffc.mUnk_b8 = v4;
    func_0202b014(v4, 0xcd, 0x3c, (s16) (data_02110ffc.mUnk_8c->mUnk_0a - 1));
    v5 = 0;
    v6 = 3;
    v7 = 0x23;
    v8 = 2;
    v9 = 0x46;
    v10 = 0;
    v11 = 0x21;
    do {
        v12 = v5 + 0x2c;
        data_02110ffc.mUnk_00[v12] = func_0202b024(1, &data_0211127c, v6, -1, 0);
        func_0202b014(data_02110ffc.mUnk_00[v12], 0x32, (s16) v9, v7);
        v13 = v5 + 0x28;
        data_02110ffc.mUnk_00[v13] = func_0202b024(1, &data_0211127c, v8, -1, v10);
        func_0202b014(data_02110ffc.mUnk_00[v13], 0x32, (s16) (s32) v9, v11);
        v9 += 0x32;
        v5++;
    } while (v5 < 2);
    if (data_02110ff0 == 0xc) {
        func_0202b1a0(data_021110ac);
        func_0202b1a0(data_0211109c);
        v14 = func_0202b024(1, &data_0211134c, 0, -1, 0);
        data_02110ffc.mUnk_b0 = v14;
        func_0202b014(v14, 0x32, 0x3c, 0x19);
        v15 = func_0202b024(1, &data_0211134c, 4, -1, 0);
        data_02110ffc.mUnk_bc = v15;
        func_0202b014(v15, 0x32, 0x3c, 0x18);
    }
    v16 = 0;
    if (v1->mUnk_2a > 0) {
        v17 = 4;
        v18 = 0x3c;
        v19 = data_021110bc;
        v20 = 0xb;
        do {
            v19->mUnk_00 = func_0202b024(1, &data_02111214, (s16) v19->mUnk_0c * 9 + 1, -1, 0);
            v21 = func_0206eab8();
            v21->mUnk_00 = v21->mUnk_04 * v21->mUnk_00 + v21->mUnk_08;
            v22 = (u32) ((v21->mUnk_00 >> 0x10) * 0x14) >> 0x10;
            v23 = func_0206eab8();
            v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
            func_0202b014(v19->mUnk_00, (s16) (v22 + 0x28),
                          (s16) ((u16) ((u32) ((v23->mUnk_00 >> 0x10) * 0x14) >> 0x10) + 0x3c), (s16) (v16 + 0xc));
            if (data_02110ff0 == 0xc) {
                v19->mUnk_00->mUnk_06 = -0x32;
            }
            data_02110ffc.mUnk_00[v16] = func_0202b024(1, &data_02111214, -1, 4, 0);
            func_0202b014(data_02110ffc.mUnk_00[v16], -0x32, 0x3c, v20);
            v16++;
            v19++;
        } while (v16 < v1->mUnk_2a);
    }
    v24 = func_0202b024(1, &data_02111214, -1, 0x12, 0);
    data_02110ffc.mUnk_90 = v24;
    func_0202b014(v24, 0xad, 0x1e, (s16) (data_02110ffc.mUnk_8c->mUnk_0a - 2));
    v25 = func_0202b024(1, &data_02111214, -1, 0x13, 0);
    data_02110ffc.mUnk_94 = v25;
    func_0202b014(v25, 0xed, 0x1e, (s16) (data_02110ffc.mUnk_8c->mUnk_0a - 2));
    v26 = func_0202b024(1, &data_02111214, -1, 0x14, 0);
    data_02110ffc.mUnk_98 = v26;
    func_0202b014(v26, 0xcd, 0x19, (s16) (data_02110ffc.mUnk_8c->mUnk_0a - 2));
    v27 = func_0202b024(1, &data_021111ac, -1, 8, 0x10);
    data_02110ffc.mUnk_2c = v27;
    func_0202b014(v27, 0xbf, 0x77, 2);
    v28 = func_0202b024(1, &data_021111ac, -1, 8, 0);
    data_02110ffc.mUnk_30 = v28;
    func_0202b014(v28, 0xd9, 0x77, 2);
    v29 = func_0202b024(1, &data_021111ac, -1, 0xb, 0x10);
    data_02110ffc.mUnk_34 = v29;
    func_0202b014(v29, 0xab, 0x63, 0xc);
    v30 = func_0202b024(1, &data_021111ac, -1, 0xb, 0);
    data_02110ffc.mUnk_38 = v30;
    func_0202b014(v30, 0xed, 0x63, 0xc);
    v31 = func_0202b024(1, &data_021112e4, -1, 0, 0);
    data_02110ffc.mUnk_9c = v31;
    func_0202b014(v31, -0x32, 0, 1);
    v32 = data_02110ffc.mUnk_b4;
    data_02110ff4.mUnk_00 = v32->mUnk_06 - v32->mUnk_14 / 3;
    data_02110ff4.mUnk_04 = v32->mUnk_06 + v32->mUnk_14 / 3;
    data_02110ff4.mUnk_02 = v32->mUnk_08 - ((u32) v32->mUnk_16 >> 1);
    data_02110ff4.mUnk_06 = v32->mUnk_08 + ((u32) v32->mUnk_16 >> 1);
}
