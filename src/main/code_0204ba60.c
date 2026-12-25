#include "main/code_0204ba60.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"
#include "main/code_0204b3a0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b9878 data_020b9878[2] = {
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {2, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {0, 0xc8, 0x2000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}},
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {4, 0xc8, 0x1000}, {1, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {2, 0xc8, 0x1000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}}};
u8 data_020b9968[32] = "data/com/bg/MG_bg02_b00b.NCLR";
s32 data_0210fec4;
struct Unk0204bf10U data_0210fec8;
u8 data_0210feec[60];

void func_0204c70c(void) {
    struct Unk0204c70cZ *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    func_0204c548();
    func_0204c3d0();
    v1->mUnk_00 = (s32(*)()) func_0204c6dc;
}

void func_0204c6dc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0204c54c;
}

void func_0204c54c(void) {
    struct Unk02039d00Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk020b9ba8 *v9;
    struct Unk0210bc6c *v10;
    u32 v11;

    v1 = func_0202f368();
    func_0206e764();
    func_02038384(1);
    v2 = 0;
    if (data_0210fec0->mUnk_00 > 0) {
        v3 = 1;
        v4 = 0;
        v5 = 0;
        v6 = 0;
        v7 = -1;
        do {
            func_0202dcb0(3, data_0210fec4);
            v8 = v2 + 7;
            data_0210fed0[v8] = func_0202b024(v3, &data_0210ff28, v7, v4, 8);
            v9 = data_0210fec0;
            func_0202bfe4(data_0210fed0[v8], v9->mUnk_04[v2 % v9->mUnk_00]);
            v10 = data_0210fed0[v1->mUnk_34];
            func_0202b014(data_0210fed0[v8], (s16) (v10->mUnk_06 + data_0210fec0->mUnk_2c[v2].mUnk_00),
                          (s16) (v10->mUnk_08 + data_0210fec0->mUnk_2c[v2].mUnk_02), v5);
            v2++;
            data_0210fed0[v8]->mUnk_1a = v6;
        } while (v2 < data_0210fec0->mUnk_00);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    v11 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = v11 | 0x2000;
    v11 = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = v11 | 0x20;
    func_0204bc10(data_0210fec0->mUnk_04[0]);
    v1->mUnk_2c = 0;
    v1->mUnk_00 = (s32(*)()) func_0204bf10;
}

s32 func_0204c548(s32 a0) {
    return a0;
}

void func_0204c3d0(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    s32 v3;
    u32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_30 == 0 ? 0 : 0x10;
    for (v3 = 0; v3 < v1->mUnk_30 + 1; v3++) {
        data_0210fed0[v3 + 0x11] = func_0202b024(3, &data_0210ff90, 5, -1, 0);
        func_0202b014(data_0210fed0[v3 + 0x11], 0x82 - v2 + v3 * v2 * 2, 0x50, 1);
        func_0202bd2c(data_0210fed0[v3 + 0x11]);
        data_0210fed0[v3] = func_0202b024(3, &data_0210ff90, 4, -1, 0);
        func_0202b014(data_0210fed0[v3], 0x82 - v2 + v3 * v2 * 2, 0x50, 2);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    v4 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = v4 | 0x2000;
    v4 = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = v4 | 0x20;
}

void func_0204bf10(void) {
    struct Unk02039550Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0202f35c *v11;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = v1->mUnk_28 % data_0210fec0->mUnk_00 + 7;
    if (func_02038374() == 2) {
        func_0204bd18();
        return;
    }
    v1->mUnk_2c++;
    if (v3->mUnk_04 == 1) {
        v1->mUnk_36 = v3->mUnk_00;
        v1->mUnk_38 = v3->mUnk_02;
    }
    v6 = data_0210fec0->mUnk_04[v1->mUnk_28 % data_0210fec0->mUnk_00];
    if (v6 == 0) {
        if (v2->mUnk_04 == 1 && data_0210fec8.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210fec8.mUnk_04) {
            if (v2->mUnk_02 < data_0210fec8.mUnk_02 + 0xa) {
                v1->mUnk_24 |= 4;
            }
            if (v2->mUnk_02 > data_0210fec8.mUnk_06 - 0xa) {
                v1->mUnk_24 |= 8;
            }
        } else {
            if ((v1->mUnk_24 & 4) != 0) {
                v1->mUnk_24 &= 0xfffb;
            }
            if ((v1->mUnk_24 & 8) != 0) {
                v1->mUnk_24 &= 0xfff7;
            }
        }
    } else if (v6 == 1) {
        if (v2->mUnk_04 == 1 && data_0210fec8.mUnk_02 <= v2->mUnk_02 && v2->mUnk_02 <= data_0210fec8.mUnk_06) {
            if (v2->mUnk_00 < data_0210fec8.mUnk_00 + 0xa) {
                v1->mUnk_24 |= 4;
            }
            if (v2->mUnk_00 > data_0210fec8.mUnk_04 - 0xa) {
                v1->mUnk_24 |= 8;
            }
        } else {
            if ((v1->mUnk_24 & 4) != 0) {
                v1->mUnk_24 &= 0xfffb;
            }
            if ((v1->mUnk_24 & 8) != 0) {
                v1->mUnk_24 &= 0xfff7;
            }
        }
    } else {
        if (v2->mUnk_04 == 1 && data_0210fec8.mUnk_02 <= v2->mUnk_02 && v2->mUnk_02 <= data_0210fec8.mUnk_06 &&
            data_0210fec8.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210fec8.mUnk_04) {
            if (v2->mUnk_00 == v1->mUnk_36 && v2->mUnk_02 == v1->mUnk_38) {
                v4 = 1;
            } else {
                v9 = (u16) (v6 == 2 ? 0 : 1);
                v7 = v2->mUnk_00 - v1->mUnk_36;
                v8 = v2->mUnk_02 - v1->mUnk_38;
                v10 = FX_Atan2Idx((s16) v7, (s16) v8);
                if (v9 * 0xffff / 4 <= v10 && v10 <= (v9 + 1) * 0xffff / 4) {
                    v4 = 1;
                } else {
                    v6 = data_0210fec0->mUnk_04[v1->mUnk_28 % data_0210fec0->mUnk_00] == 2 ? 2 : 3;
                    if (v6 * 0xffff / 4 <= v10 && v10 <= (v6 + 1) * 0xffff / 4) {
                        v4 = 1;
                    }
                }
            }
            v1->mUnk_36 = v2->mUnk_00;
            v1->mUnk_38 = v2->mUnk_02;
        }
        if (v4 == 0) {
            if ((v1->mUnk_24 & 4) != 0) {
                v1->mUnk_24 &= 0xfffb;
            }
            if ((v1->mUnk_24 & 8) != 0) {
                v1->mUnk_24 &= 0xfff7;
            }
        } else {
            if (v2->mUnk_02 < data_0210fec8.mUnk_02 + 0xa) {
                v1->mUnk_24 |= 4;
            }
            if (v2->mUnk_02 > data_0210fec8.mUnk_06 - 0xa) {
                v1->mUnk_24 |= 8;
            }
        }
    }
    if ((v1->mUnk_24 & 4) == 0 || (v1->mUnk_24 & 8) == 0) {
        return;
    }
    func_0202ec14(0x57);
    (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v5]->mUnk_1a = 0x1f;
    func_0202bfe4((*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v5],
                  data_0210fec0->mUnk_04[v1->mUnk_28 % data_0210fec0->mUnk_00] + 5);
    v1->mUnk_28++;
    v1->mUnk_24 &= 0xfffb;
    v1->mUnk_24 &= 0xfff7;
    v1->mUnk_2c = 0;
    if (v1->mUnk_28 % data_0210fec0->mUnk_00 == 0) {
        v1->mUnk_24 |= 0x80;
        v1->mUnk_00 = (s32(*)()) func_0204bd80;
        return;
    }
    v11 = func_0202f564((s32(*)()) func_0204be00, 0x15);
    v11->mUnk_1c = &v1->mUnk_24;
    v11->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_28;
    v11->mUnk_24 = 0;
    func_0204bc10(data_0210fec0->mUnk_04[v1->mUnk_28 % data_0210fec0->mUnk_00]);
}

void func_0204be00(void) {
    struct Unk02039430Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    struct Unk020b9ba8 *v7;

    v1 = func_0202f368();
    func_0206e764();
    v2 = (v1->mUnk_20 - 1) % data_0210fec0->mUnk_00 + 7;
    if ((*v1->mUnk_1c & 0x80) != 0) {
        v1->mUnk_10 = 1;
        return;
    }
    v3 = v1->mUnk_24;
    if (v3 < 0x14) {
        v1->mUnk_24 = v3 + 1;
        if (v1->mUnk_24 != 0x14) {
            return;
        }
        v4 = data_0210fed0[v2];
        v5 = v4->mUnk_06;
        v6 = v4->mUnk_08;
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210fed0[v2]));
        data_0210fed0[v2] = func_0202b024(3, &data_0210ff90, 0, -1, 0);
        v7 = data_0210fec0;
        func_0202c03c(data_0210fed0[v2], v7->mUnk_04[(v1->mUnk_20 - 1) % v7->mUnk_00]);
        func_0202b014(data_0210fed0[v2], v5, v6, 1);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_0204bd80(void) {
    s32 (**v1)();
    struct Unk0210bc6c *v2;

    v1 = func_0202f368();
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    func_0202b1a0((struct Unk0206dd7c **) data_0210feec);
    func_0202b1a0((struct Unk0206dd7c **) data_0210fed0);
    v2 = func_0202b024(3, &data_0210ff90, -1, 0, 0);
    data_0210fed0[4] = v2;
    func_0202b014(v2, 0x82, 0x50, 1);
    *v1 = (s32(*)()) func_0204bd18;
}

void func_0204bd50(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204bd18(void) {
    struct Unk02034c84Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = (v1->mUnk_24 & 0x80) != 0 ? 0 : 2;
    func_0203773c(v2);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0204bd50;
}

void func_0204bc10(s32 a0) {
    s32 v1;
    struct Unk02038e60Z *v3;
    struct Unk0210bc6c *v2;

    v3 = func_0202f368();
    v1 = v3->mUnk_28 % data_0210fec0->mUnk_00 + 7;
    if (a0 == 1) {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 8;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 8;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 0x20;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 0x20;
    } else if (a0 == 0) {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 0x20;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 0x20;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 8;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 8;
    } else {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 0x28;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 0x28;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 0x20;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 0x20;
    }
    v2->mUnk_1a = 0x1f;
}

void func_0204bb48(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 2) {
        v2 = 1;
    }
    data_0210faa0 = v2;
    data_0210faa4 = &data_020b9878[(s16) v2];
    func_0204ba60();
    func_0204b978();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df2c();
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0204b8b4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204bb08;
    func_0202c1a0(1);
}

void func_0204bb08(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x44; v1++) {
        data_0210fad8.mUnk_00[v1] = 0;
    }
    func_02034174();
    func_0204b944();
}

s32 func_0204ba60(void) {
    s32 v1;
    struct Unk02019338 b0[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b0[0], 0);
    func_0202e4c4(&b0[1], 0);
    func_0202e404(0, 1, 5, 8, data_020b9968);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}
