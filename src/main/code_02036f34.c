#include "main/code_02036f34.h"
#include "cell_data_unpack.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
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
#include "main/code_02031cc4.h"
#include "main/code_020365a4.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b5914 data_020b5914[3] = {{0, 0}, {0, 1}, {4, 0}};
s32 data_0210c0ac;
struct Unk020d34c4 data_0210c1a4[4];

void func_020379c8(struct Unk020226d0 *a0, s32 a1, s32 a2) {
    s32 v1;
    char *v2;
    char *v3;
    char *v4;
    char *v5;
    char *v6;

    v1 = a1;
    if (a2 < 0) {
        return;
    }
    v2 = a0->mUnk_00.mUnk_08;
    if (a2 < 0xa) {
        v1++;
    }
    if (v2 != 0) {
        if (!func_02053788(v2, "*")) {
            OS_SPrintf(a0->mUnk_00.mUnk_08 + v1, "%d.NCBR", a2);
        } else {
            OS_SPrintf(a0->mUnk_00.mUnk_08 + v1, "%d*.NCBR", a2);
        }
    }
    v3 = a0->mUnk_00.mUnk_04;
    if (v3 != 0) {
        if (!func_02053788(v3, "*")) {
            OS_SPrintf(a0->mUnk_00.mUnk_04 + v1, "%d.NCGR", a2);
        } else {
            OS_SPrintf(a0->mUnk_00.mUnk_04 + v1, "%d*.NCGR", a2);
        }
    }
    v4 = a0->mUnk_00.mUnk_0c;
    if (v4 != 0) {
        if (!func_02053788(v4, "*")) {
            OS_SPrintf(a0->mUnk_00.mUnk_0c + v1, "%d.NCER", a2);
        } else {
            OS_SPrintf(a0->mUnk_00.mUnk_0c + v1, "%d*.NCER", a2);
        }
    }
    v5 = a0->mUnk_00.mUnk_10;
    if (v5 != 0) {
        if (!func_02053788(v5, "*")) {
            OS_SPrintf(a0->mUnk_00.mUnk_10 + v1, "%d.NANR", a2);
        } else {
            OS_SPrintf(a0->mUnk_00.mUnk_10 + v1, "%d*.NANR", a2);
        }
    }
    v6 = a0->mUnk_00.mUnk_14;
    if (v6 == 0) {
        return;
    }
    if (!func_02053788(v6, "*")) {
        OS_SPrintf(a0->mUnk_00.mUnk_14 + v1, "%d.NCLR", a2);
        return;
    }
    OS_SPrintf(a0->mUnk_00.mUnk_14 + v1, "%d*.NCLR", a2);
}

s32 func_020378e0(struct Unk0210bc6c *a0, s32 a1, s32 a2) {
    struct Unk0211399c *v1;
    s16 v2;
    s16 v3;
    struct Unk0202bf38 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0206e770();
    if ((a0->mUnk_04 & 0x80) != 0) {
        v4 = &((struct Unk02076e58 *) NNS_G2dGetCellDataByIdx(a0->mUnk_20->mUnk_20, a0->mUnk_18))->mUnk_08;
        v5 = v4->mUnk_00 - v4->mUnk_04;
        if (v5 < 0) {
            v5 = -v5;
        }
        v6 = v4->mUnk_02 - v4->mUnk_06;
        v7 = a0->mUnk_06 + v4->mUnk_04;
        v2 = v7 + v5;
        if (v6 < 0) {
            v6 = -v6;
        }
        v8 = a0->mUnk_08 + v4->mUnk_06;
        v3 = v8 + v6;
    } else {
        v2 = a0->mUnk_06;
        v3 = a0->mUnk_08;
    }
    if (v2 - a1 <= v1->mUnk_00 && v1->mUnk_00 <= v2 + a1 && v3 - a2 <= v1->mUnk_02 && v1->mUnk_02 <= v3 + a2 &&
        v1->mUnk_04 == 1) {
        return 1;
    }
    return 0;
}

s32 func_0203781c(struct Unk0210bc6c *a0, s32 a1, s32 a2) {
    struct Unk021139ac *v1;
    s16 v2;
    s16 v3;
    struct Unk0202bf38 *v4;

    v1 = func_0206e764();
    if ((a0->mUnk_04 & 0x80) != 0) {
        v4 = &((struct Unk02076e58 *) NNS_G2dGetCellDataByIdx(a0->mUnk_20->mUnk_20, a0->mUnk_18))->mUnk_08;
        v2 = a0->mUnk_06 + v4->mUnk_00;
        v3 = a0->mUnk_08 + v4->mUnk_02;
    } else {
        v2 = a0->mUnk_06;
        v3 = a0->mUnk_08;
    }
    if (v2 - a1 <= v1->mUnk_00 && v1->mUnk_00 <= v2 + a1 && v3 - a2 <= v1->mUnk_02 && v1->mUnk_02 <= v3 + a2 &&
        v1->mUnk_04 == 1) {
        return 1;
    }
    return 0;
}

void func_02037748(struct Unk0210bc6c **a0, s32 a1, s32 a2, s32 a3) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 b0[50];

    for (v1 = 0; v1 < a1; v1++) {
        b0[v1] = v1;
    }
    for (v1 = 0; v1 < a1 - 1; v1++) {
        for (v2 = v1 + 1; v2 < a1; v2++) {
            if (a0[a2 + b0[v1]]->mUnk_08 < a0[a2 + b0[v2]]->mUnk_08) {
                v3 = b0[v1];
                b0[v1] = b0[v2];
                b0[v2] = v3;
            }
        }
    }
    for (v1 = 0; v1 < a1; v1++) {
        a0[a2 + b0[v1]]->mUnk_0a = a3++;
    }
}

void func_0203773c(s32 a0) {
    func_02019818(a0);
}

void func_02037694(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 3) {
        v2 = 2;
    }
    data_0210c0ac = v2;
    func_02037578();
    func_020374ac();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02037400, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02037620;
    func_0202c1a0(1);
}

void func_02037620(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 3; v1++) {
        (&data_0210c0b0.mUnk_00)[v1] = 0;
    }
    for (v1 = 0; v1 < 0x168; v1++) {
        data_0210c344[v1] = 0;
    }
    for (v1 = 0; v1 < 0x12; v1++) {
        data_0210c0bc[v1] = 0;
    }
    func_02037478();
}

s32 func_02037578(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
    };

    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_02038554();
    func_0202e404(0, 1, 5, 8, "data/com/bg/MG_bg02_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_020374ac(void) {
    struct Unk020226d0 b0[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG018_sp00.NCBR", "data/tonaki/obj/MG018_sp00.NCER", "data/tonaki/obj/MG018_sp00.NANR",
          "data/tonaki/obj/MG018_sp00.NCLR", 0, 97280}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020379c8(&b0[0], 0x15, data_020b5914[data_0210c0ac].mUnk_00);
    func_020379c8(&b0[1], 0x18, data_020b5914[data_0210c0ac].mUnk_02);
    func_0202e0b8(&b0[0], &data_0210c1a4[0]);
    func_0202e0b8(&b0[1], &data_0210c1a4[1]);
    func_0202e0b8(&b0[2], &data_0210c1a4[2]);
    func_0202e0b8(&b0[3], &data_0210c1a4[3]);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02037478(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210c1a4[0];
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02037400(void) {
    struct Unk02036f34Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_38 = 0;
    for (v2 = 0; v2 < 0x50; v2++) {
        data_0210c104[v2] = 0;
    }
    func_020373ac();
    func_020372f8();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x12c);
    v1->mUnk_00 = (s32(*)()) func_020373c0;
}

void func_020373c0(void) {
    struct Unk02036f34Z *v1;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202ec14(0x35);
    func_0202ec14(0x27);
    v1->mUnk_00 = (s32(*)()) func_02036f34;
}

s32 func_020373ac(void) {
    return func_02019b4c(&data_0210c1a4[3]);
}

void func_020372f8(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202b024(1, &data_0210c1a4[1], 2, -1, 1);
    data_0210c0b0.mUnk_00 = v1;
    func_0202b014(v1, 0x80, 0x60, 2);
    v2 = func_0202b024(1, &data_0210c1a4[0], 2, -1, 0);
    data_0210c0b0.mUnk_04 = v2;
    func_0202b014(v2, 0x80, 0x58, 0xa);
    v3 = func_0202b024(1, &data_0210c1a4[1], -1, 2, 0);
    data_0210c0b0.mUnk_08 = v3;
    func_0202b014(v3, 0x80, 0x60, 3);
}

void func_02036f34(void) {
    struct Unk02036f34Z *v1;
    struct Unk0211399c *v2;
    s32 v10;
    s32 v4;
    s32 v3;
    s32 v5;
    s32 v13;
    s32 v15;
    s32 v16;
    s32 v14;
    s32 v11;
    s32 v12;
    s16 v6;
    s16 v7;
    s16 v8;
    s16 v9;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = 0;
    if (func_0202acbc(data_0210c0b0.mUnk_00, 0) != 0 && (v1->mUnk_24 & 1) == 0) {
        v1->mUnk_2c = v2->mUnk_00;
        v1->mUnk_2e = v2->mUnk_02;
        v1->mUnk_24 |= 1;
    }
    if (v2->mUnk_04 != 1 && (v1->mUnk_24 & 1) != 0) {
        v1->mUnk_24 &= 0xfffe;
    }
    if (func_02038374() == 2) {
        for (v4 = 0; v4 < 0x50; v4++) {
            if (data_0210c104[v4] == 1) {
                v3++;
            }
        }
        if (v3 >= 0x4f) {
            func_0203773c(0);
        } else if (v3 >= 0x28) {
            func_0203773c(1);
        } else {
            func_0203773c(2);
        }
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02036eb8;
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v8 = v2->mUnk_00 - 0x80;
    v9 = v2->mUnk_02 - 0x58;
    if (v8 * v8 + v9 * v9 < 0xe10) {
        v6 = v2->mUnk_00;
        v7 = v2->mUnk_02;
    } else {
        v5 = FX_Atan2Idx(v9, v8);
        v6 = data_0207c53c->mUnk_00[(v5 >> 4) * 2 + 1] * 0x3c / 0x1000 + 0x80;
        v7 = data_0207c53c->mUnk_00[(v5 >> 4) * 2] * 0x3c / 0x1000 + 0x58;
    }
    data_0210c0b0.mUnk_00->mUnk_06 = v6;
    data_0210c0b0.mUnk_00->mUnk_08 = v7;
    data_0210c0b0.mUnk_08->mUnk_06 = v6;
    data_0210c0b0.mUnk_08->mUnk_08 = v7;
    if (v1->mUnk_2e < data_0210c0b0.mUnk_00->mUnk_08 + 6 && v1->mUnk_2e > data_0210c0b0.mUnk_00->mUnk_08 - 6 &&
        v1->mUnk_2c < data_0210c0b0.mUnk_00->mUnk_06 + 6 && v1->mUnk_2c > data_0210c0b0.mUnk_00->mUnk_06 - 6) {
        return;
    }
    v8 = data_0210c0b0.mUnk_00->mUnk_06 - v1->mUnk_2c;
    v9 = data_0210c0b0.mUnk_00->mUnk_08 - v1->mUnk_2e;
    v10 = v8 * v8 + v9 * v9;
    v5 = FX_Atan2Idx(v9, v8);
    v11 = v1->mUnk_2c;
    v12 = v1->mUnk_2e;
    v4 = 1;
    if (v10 > 1) {
        v13 = data_0207c53c->mUnk_00[(v5 >> 4) * 2 + 1];
        v14 = data_0207c53c->mUnk_00[(v5 >> 4) * 2];
        if (v4 * v4 < v10) {
            v15 = v13 * 6;
            v16 = v14 * 6;
            do {
                v1->mUnk_2c = v11 + v13 / 0x1000;
                v1->mUnk_2e = v12 + v14 / 0x1000;
                func_02036b74();
                v4 += 6;
                v13 += v15;
                v14 += v16;
            } while (v4 * v4 < v10);
        }
    }
    data_0210c0b0.mUnk_00->mUnk_0e = 0x1000 - (v1->mUnk_30 << 0xc) / 0x168;
    data_0210c0b0.mUnk_00->mUnk_0c = data_0210c0b0.mUnk_00->mUnk_0e;
    if (v1->mUnk_30 >= 0x168) {
        for (v4 = 0; v4 < 0x50; v4++) {
            if (data_0210c104[v4] == 1) {
                v3++;
            }
        }
        if (v3 >= 0x4f) {
            func_0203773c(0);
        } else if (v3 >= 0x28) {
            func_0203773c(1);
        } else {
            func_0203773c(2);
        }
        v1->mUnk_24 |= 2;
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02036eb8;
    }
    v1->mUnk_2c = data_0210c0b0.mUnk_00->mUnk_06;
    v1->mUnk_2e = data_0210c0b0.mUnk_00->mUnk_08;
}
