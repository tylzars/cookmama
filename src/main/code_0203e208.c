#include "main/code_0203e208.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203d760.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b77b0 data_020b77b0[9] = {{2, 10, 0}, {2, 10, 0}, {1, 11, 0}, {1, 12, 0}, {2, 10, 0},
                                       {1, 13, 0}, {1, 14, 1}, {1, 15, 1}, {2, 16, 0}};
struct Unk0203e42cV data_0210db54[2];
struct Unk0210db6c data_0210db6c;
struct Unk020d34c4 data_0210dba8[5];

void func_0203edf4(void) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;

    func_0202f368();
    for (v1 = 0; v1 < 0xa; v1++) {
        v2 = v1 + 0xb;
        if (func_0202bdf4(data_0210ddc4.mUnk_00[v2]) != 0) {
            v3 = func_0206eab8();
            v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
            if ((u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x1e) >> 0x10) == 0) {
                func_0202bfe4(data_0210ddc4.mUnk_00[v2], 6);
                v4 = func_0206eab8();
                v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
                data_0210ddc4.mUnk_00[v2]->mUnk_06 = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x26;
            }
        }
    }
}

s32 func_0203ed34(s32 a0, s32 a1) {
    s32 v1;
    s32 x;
    s32 y;
    s32 v2;

    v1 = a0 - data_0210ddc4.mUnk_28->mUnk_06;
    x = ((s16 *) data_0207c53c)[(FX_Atan2Idx((a1 - data_0210ddc4.mUnk_28->mUnk_08) << 1, v1) >> 4) * 2 + 1] * 0x30 /
        0x1000;
    v2 = a1 - data_0210ddc4.mUnk_28->mUnk_08;
    y = ((s16 *) data_0207c53c)[(FX_Atan2Idx(v2, v1) >> 4) * 2] * 0x18 / 0x1000;
    return v1 * v1 + v2 * v2 < x * x + y * y;
}

void func_0203ec70(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 9) {
        v2 = 8;
    }
    data_0210db50 = v2;
    if (v2 == 0 || v2 == 4) {
        data_0210db50 = 8;
    }
    func_0203eb8c();
    func_0203eaa0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203e9b4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203ec34;
    func_0202c1a0(1);
}

void func_0203ec34(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0xf; v1++) {
        data_0210db6c.mUnk_00[v1] = 0;
    }
    func_0203ea6c();
}

s32 func_0203eb8c(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg00_a01b.NCGR", 0, "data/com/bg/MG_bg00_a01b.NSCR"}, 0, 1, 4},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_0202e404(0, 1, 5, 8, "data/com/bg/MG_bg00_a01b.NCLR");
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

void func_0203eaa0(void) {
    struct Unk020226d0 b0[5] = {
        {{0, 0, "data/tonaki/obj/MG009_sp00.NCBR", "data/tonaki/obj/MG009_sp00.NCER", "data/tonaki/obj/MG009_sp00.NANR",
          "data/tonaki/obj/MG009_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG009_sp10.NCBR", "data/tonaki/obj/MG009_sp10.NCER", "data/tonaki/obj/MG009_sp10.NANR",
          "data/tonaki/obj/MG009_sp10.NCLR"}},
        {{2, "data/tonaki/obj/MG009_sp10.NCGR", 0, "data/tonaki/obj/MG009_sp10.NCER", "data/tonaki/obj/MG009_sp10.NANR",
          "data/tonaki/obj/MG009_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_020b77b0[data_0210db50].mUnk_02);
    func_020379c8(&b0[0], 0x18, data_020b77b0[data_0210db50].mUnk_04);
    func_0202e0b8(&b0[0], &data_0210dba8[0]);
    func_0202e0b8(&b0[1], &data_0210dba8[1]);
    func_0202e0b8(&b0[3], &data_0210dba8[3]);
    func_0202e0b8(&b0[4], &data_0210dba8[4]);
    func_0202e0b8(&b0[2], &data_0210dba8[2]);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203ea6c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210dba8[0];
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0203e9b4(void) {
    struct Unk0203e9b4Z *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_2c = data_020b77b0[data_0210db50].mUnk_00 << 2;
    v1->mUnk_2e = 0;
    func_0203e904();
    func_0203e768();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    if (data_020b77b0[data_0210db50].mUnk_00 == 1) {
        func_02038394(0x384);
    } else {
        func_02038394(0x5dc);
    }
    func_0206d550(9, v1->mUnk_2c);
    v1->mUnk_00 = (s32(*)()) func_0203e984;
}

void func_0203e984(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0203e42c;
}

void func_0203e904(void) {
    s32 v1;

    func_02019b4c(&data_0210dba8[4]);
    for (v1 = 0; v1 < 8; v1++) {
        ((s32 *) &data_0210db6c)[v1] = (s32) func_0202b024(4, &data_0210dba8[2], 4, -1, 0);
        func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210db6c)[v1], -0x32, -0x50, 0);
    }
}

void func_0203e768(void) {
    struct Unk0210bc6c *v6;
    struct Unk0203e42cV *v9;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v1;
    s32 v3;
    s32 v7;
    s32 v8;
    s32 v2;

    v1 = func_0202b024(1, &data_0210dba8[0], 0, -1, 0);
    data_0210db6c.mUnk_38 = v1;
    func_0202b014(v1, 0x80, 0x60, 0xa);
    for (v2 = 0; v2 < 6; v2++) {
        v3 = v2 + 8;
        data_0210db6c.mUnk_00[v3] = func_0202b024(1, &data_0210dba8[0], -1, 0, 0);
        func_0202b014(data_0210db6c.mUnk_00[v3], -0x32, 0x60, 4);
    }
    v4 = func_0202b024(1, &data_0210dba8[1], 4, -1, 0);
    v5 = data_020b77b0[data_0210db50].mUnk_00;
    data_0210db54[0].mUnk_00 = v4;
    if (v5 == 2) {
        func_0202b014(v4, 0x80, 0x42, 5);
        v6 = func_0202b024(1, &data_0210dba8[1], 0x24, -1, 0);
        data_0210db54[1].mUnk_00 = v6;
        func_0202b014(v6, 0x80, 0x7e, 5);
    } else {
        func_0202b014(v4, 0x80, 0x60, 5);
    }
    v7 = data_020b77b0[data_0210db50].mUnk_00;
    v8 = 0;
    if (v7 <= 0) {
        return;
    }
    v9 = data_0210db54;
    do {
        v9->mUnk_08 = 0;
        v8++;
        v9->mUnk_04 = 0;
        v9++;
    } while (v8 < v7);
}

void func_0203e42c(void) {
    struct Unk0203e42cY *v1;
    struct Unk0211399c *v2;
    s32 v4;
    s16 v5;
    s16 n;
    struct Unk0210bc6c *v3;
    s32 v6;
    s16 v7;
    struct Unk0203e42cU *v21;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_24 == v1->mUnk_2c || func_02038374() == 2) {
        if (v1->mUnk_2e != 0) {
            return;
        }
        if (v1->mUnk_24 == v1->mUnk_2c) {
            v4 = 0;
        } else if (v1->mUnk_24 > 1) {
            v4 = 1;
        } else {
            v4 = 2;
        }
        func_0203773c(v4);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0203e040;
        return;
    }
    for (v5 = 0; v5 < data_020b77b0[data_0210db50].mUnk_00; v5++) {
        if (func_0202acbc(data_0210db54[v5].mUnk_00, 0) != 0 && (v1->mUnk_1c & 4) == 0 &&
            data_0210db54[v5].mUnk_08 == 0) {
            v1->mUnk_20 = 0;
            v1->mUnk_2a = v2->mUnk_00;
            v1->mUnk_1c |= 4;
            v1->mUnk_28 = v5;
        }
    }
    if ((v1->mUnk_1c & 4) == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_1c &= 0xfffb;
        return;
    }
    if ((s16) data_0210db54[v1->mUnk_28].mUnk_08 != 0) {
        return;
    }
    if (v2->mUnk_00 > v1->mUnk_2a - 5 || data_0210db54[v1->mUnk_28].mUnk_00->mUnk_06 < 0x80) {
        if (v1->mUnk_2a + 5 > v2->mUnk_00) {
            return;
        }
        if (data_0210db54[v1->mUnk_28].mUnk_00->mUnk_06 > 0x80) {
            return;
        }
    }
    v1->mUnk_1c &= 0xfffb;
    data_0210db54[v1->mUnk_28].mUnk_06 = v2->mUnk_00 <= v1->mUnk_2a - 5 ? 1 : 0;
    n = (s16) v1->mUnk_28;
    v6 = n == 0 ? 0 : 8;
    v3 = data_0210db54[n].mUnk_00;
    if (v3->mUnk_06 <= 0x76) {
        v7 = v6 + (data_0210db54[n].mUnk_04 + 4);
    } else if (v3->mUnk_06 <= 0x8a) {
        if (v2->mUnk_00 <= v1->mUnk_2a - 5) {
            v7 = v6 + (data_0210db54[n].mUnk_04 + 4);
        } else {
            v7 = v6 + data_0210db54[n].mUnk_04;
        }
    } else {
        v7 = v6 + data_0210db54[n].mUnk_04;
    }
    func_0202bfe4(v3, v7);
    data_0210db54[v1->mUnk_28].mUnk_08 = 1;
    func_0202ec14(0x34);
    v1->mUnk_2e++;
    v21 = (struct Unk0203e42cU *) func_0202f564((s32(*)()) func_0203e208, 0x15);
    v21->mUnk_24 = v1->mUnk_28;
    v21->mUnk_1c = 0;
    v21->mUnk_20 = &v1->mUnk_24;
    v21->mUnk_26 = v1->mUnk_2c;
    v21->mUnk_2c = &v1->mUnk_2e;
}

static inline u16 Unk0203e208Rand(struct Unk021139dc *ctx, u32 max) {
    ctx->mUnk_00 = ctx->mUnk_04 * ctx->mUnk_00 + ctx->mUnk_08;
    return (u16) (((ctx->mUnk_00 >> 0x10) * max) >> 0x10);
}

void func_0203e208(void) {
    struct Unk0203e208X *v1;
    s32 v2;
    s32 v13;
    s32 v15;
    u16 v17;
    s32 *v20;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    v1->mUnk_1c++;
    data_0210db54[v2].mUnk_00->mUnk_06 += (s16) data_0210db54[v2].mUnk_06 == 1 ? -1 : 1;
    if (v1->mUnk_1c <= 0x1e) {
        return;
    }
    v1->mUnk_1c = 0;
    data_0210db54[v2].mUnk_04++;
    (*v1->mUnk_2c)--;
    if (data_0210db54[v2].mUnk_04 < 4) {
        for (v13 = v2 * 6 / 2; v13 < (v2 + 1) * 6 / 2; v13++) {
            v15 = v13 + 8;
            func_0202bfe4(data_0210db6c.mUnk_00[v15], 0);
            v17 = Unk0203e208Rand(func_0206eab8(), 0x20);
            func_0202b014(data_0210db6c.mUnk_00[v15], (s16) (data_0210db54[v2].mUnk_00->mUnk_06 - 0x10 + v17),
                          (s16) (data_0210db54[v2].mUnk_00->mUnk_08 - 0x10 + Unk0203e208Rand(func_0206eab8(), 0x20)),
                          2);
        }
        data_0210db54[v2].mUnk_08 = 0;
        v1->mUnk_10 = 1;
        return;
    }
    if (*v1->mUnk_20 < v1->mUnk_26) {
        if (func_02038374() != 2) {
            func_0206ce88();
        }
        v20 = v1->mUnk_20;
        *v20 = *v20 + 1;
    }
    v1->mUnk_28 = *v1->mUnk_20;
    data_0210db54[v2].mUnk_00->mUnk_0a = 0;
    v1->mUnk_00 = (s32(*)()) func_0203e074;
}
