#include "main/code_020590d4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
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
#include "main/code_02037b8c.h"
#include "main/code_0204ff68.h"
#include "main/code_020552c0.h"
#include "main/code_0205849c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020bc0d0[32] = "data/com/bg/MG_bg01_b00b.NCLR";
s32 (*data_02111ab8)();
struct Unk020d34c4 data_02111abc;
struct Unk020d34c4 data_02111b24;
u8 data_02111b8c[104];

void func_02059b8c(void) {
    struct Unk02059b8cZ *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    if (v1->mUnk_54 == 0) {
        v2 = v1->mUnk_5c;
        v3 = v1->mUnk_50;
        if (v3 == v2 && v1->mUnk_60 == 1) {
            func_02019818(0);
        } else if (v3 == v2) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_54 = v1->mUnk_54 + 1;
    if (v1->mUnk_54 == 8) {
        func_0202c03c(v1->mUnk_4c, 0x1f);
    }
    if (func_02019808() == 3) {
        data_02111bf4 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02059ae4(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02111ab8 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 3;
    }
    func_020599c8();
    func_02059918();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02059850, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02059aa8;
    v1->mUnk_14 = (s32(*)()) func_02059a8c;
    func_0202c1a0(1);
}

void func_02059aa8(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111ab8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111ab8 = 0;
    }
}

void func_02059a8c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_020598e4();
}

s32 func_020599c8(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_0202e404(0, 1, 5, 5, (void *) ((s32) data_020bc0d0));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02059918(void) {
    struct Unk020226d0 b0[2] = {
        {{0, 0, "data/yama/sp/MG015_sp00.NCBR", "data/yama/sp/MG015_sp00.NCER", "data/yama/sp/MG015_sp00.NANR",
          "data/yama/sp/MG015_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG015_sp10.NCBR", "data/yama/sp/MG015_sp10.NCER", "data/yama/sp/MG015_sp10.NANR",
          "data/yama/sp/MG015_sp10.NCLR"}},
    };
    struct Unk020d3328 *v1;
    s32 v2;
    s8 v3;

    v1 = func_020197fc();
    v2 = v1->mUnk_14;
    if (v1->mUnk_16 == 4) {
        v2 = 0;
    } else if (v2 >= 2) {
        v2 = 0;
    }
    v3 = v2 + 0x30;
    ((s8 *) b0[1].mUnk_00.mUnk_08)[0x16] = v3;
    ((s8 *) b0[1].mUnk_00.mUnk_0c)[0x16] = v3;
    ((s8 *) b0[1].mUnk_00.mUnk_14)[0x16] = v3;
    func_0202e0b8(&b0[0], &data_02111abc);
    func_0202e0b8(&b0[1], &data_02111b24);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) data_02111b8c);
}

void func_020598e4(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111abc;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02059850(void) {
    s32 (**v1)();
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    func_02019b4c(data_02111b8c);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (v2->mUnk_16 == 4) {
        func_02038394((s16) ((0xf - v2->mUnk_30.mUnk_00 * 5) * 0x3c));
    } else {
        func_02038394(0x384);
    }
    func_0206d550(0xf, 0xc);
    func_020597ac();
    *v1 = (s32(*)()) func_02059768;
}

void func_020597ac(void) {
    struct Unk020597acX *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02111b24, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x78;
    v1->mUnk_1c->mUnk_0a = 0x20;
    for (v2 = 0; v2 < 0xc; v2++) {
        v1->mUnk_20[v2] = (struct Unk020597acY *) func_0202f564((s32(*)()) func_02059408, 0x10);
        v1->mUnk_20[v2]->mUnk_20 = 0x80;
        v1->mUnk_20[v2]->mUnk_22 = 0x78;
        v1->mUnk_20[v2]->mUnk_24 = v2;
    }
}

void func_02059768(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0xa0, 0x58, 3, -1);
    *v1 = (s32(*)()) func_020595a8;
}

void func_020595a8(void) {
    struct Unk020595a8Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    struct Unk020595a8Z *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v3 = func_0206e770();
    v4 = 0xb - v1->mUnk_50;
    v2 = v1->mUnk_60;
    if (v2 == 0) {
        if (func_0202ac30(v1->mUnk_20[v4]->mUnk_1c, 0) != 0) {
            func_0206dc78(2);
            v1->mUnk_60 = v3->mUnk_00;
        }
    } else if (v3->mUnk_04 == 1) {
        v5 = v1->mUnk_20[v4];
        if ((v5->mUnk_24 & 1) != 0) {
            v6 = v3->mUnk_00;
            if (v2 < v6) {
                v5->mUnk_28 = v5->mUnk_28 + (v6 - v2);
            }
        } else {
            v7 = v3->mUnk_00;
            if (v2 > v7) {
                v5->mUnk_28 = v5->mUnk_28 + (v2 - v7);
            }
        }
        v8 = v1->mUnk_20[v4]->mUnk_28;
        if (v8 >= 0x20) {
            if (v8 < 0x28) {
                func_0202ec14(0x5b);
                v1->mUnk_54 = v1->mUnk_54 + 1;
                func_0206ce88();
            } else {
                func_0202ec14(0x5c);
                if (func_020197fc()->mUnk_16 == 4) {
                    v1->mUnk_5c = v1->mUnk_5c + 1;
                }
            }
            v1->mUnk_50 = v1->mUnk_50 + 1;
            v9 = v1->mUnk_50;
            if (v9 < 0xc) {
                if ((v9 & 1) != 0) {
                    func_0206de68(0x60, 0x58, -2, -1);
                } else {
                    func_0206de68(0xa0, 0x58, -3, -1);
                }
            }
            v1->mUnk_60 = 0;
        } else {
            v1->mUnk_60 = v3->mUnk_00;
        }
    } else {
        func_0206dc78(-1);
        v1->mUnk_60 = 0;
    }
    if (func_02038374() != 2 && v1->mUnk_50 != 0xc && v1->mUnk_5c == 0) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020594cc;
}

void func_020594cc(void) {
    struct Unk020594ccZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_58 == 0x3c) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_54 == 0xc) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_54;
            if (v3 == 0xc) {
                func_02019818(0);
            } else if (v3 >= 9) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if (func_02019808() == 3) {
        data_02111ab8 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02059408(void) {
    struct Unk02059408Y *v1;
    s32 v2;
    s32 v3;
    struct Unk02059408Z *v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    v1->mUnk_1c = func_0202b024(1, &data_02111b24, v2 % 2 + (v2 / 4 << 1) + 1, -1, 0x83);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_20;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_22;
    v1->mUnk_1c->mUnk_0a = 0x16 - v1->mUnk_24;
    v3 = v1->mUnk_24;
    if (v3 % 4 < 2) {
        v1->mUnk_1c->mUnk_0e = 0xeaa;
        v4 = v1->mUnk_1c;
        v4->mUnk_0c = v4->mUnk_0e;
    }
    v1->mUnk_00 = (s32(*)()) func_02059208;
}

void func_02059208(void) {
    struct Unk02059208Y *v1;
    s32 v2;
    s32 v3;
    struct Unk02059208X *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk02059208X *v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    if (v2 == 0) {
        return;
    }
    if (v2 > 0x20) {
        v2 = 0x20;
    }
    if ((v1->mUnk_24 & 1) != 0) {
        v1->mUnk_1c->mUnk_10 = v2 * 0x1fff / 0x20;
    } else {
        v1->mUnk_1c->mUnk_10 = 0xffff - v2 * 0x1fff / 0x20;
    }
    v3 = v1->mUnk_28;
    if (v3 < 0x20) {
        return;
    }
    if (v3 >= 0x28) {
        v2 = (v1->mUnk_24 & 1) != 0 ? 3 : 2;
        v4 = func_0202b024(1, &data_02111abc, 0, v2, 0x40);
        v5 = v1->mUnk_24;
        if ((v5 & 1) != 0) {
            v4->mUnk_06 = v1->mUnk_1c->mUnk_06 + 0x40 - ((0xb - v5) / 2 << 3);
        } else {
            v4->mUnk_06 = v1->mUnk_1c->mUnk_06 - 0x40 + ((0xb - v5) / 2 << 3);
        }
        v4->mUnk_08 = v1->mUnk_1c->mUnk_08 - 0x18 - (v1->mUnk_24 / 2 << 3);
        v6 = v1->mUnk_1c;
        func_0202bfe4(v6, v6->mUnk_18 - 1);
        v1->mUnk_30 = 1;
    } else {
        v2 = (v1->mUnk_24 & 1) == 0;
        v7 = func_0202b024(1, &data_02111abc, 0, v2, 0x40);
        v8 = v1->mUnk_24;
        if ((v8 & 1) != 0) {
            v7->mUnk_06 = v1->mUnk_1c->mUnk_06 + 0x10 - ((0xb - v8) / 2 << 3);
        } else {
            v7->mUnk_06 = v1->mUnk_1c->mUnk_06 - 0x10 + ((0xb - v8) / 2 << 3);
        }
        v7->mUnk_08 = v1->mUnk_1c->mUnk_08 - 0x18 - (v1->mUnk_24 / 2 << 3);
    }
    v1->mUnk_00 = (s32(*)()) func_020591b0;
    v1->mUnk_28 = 0;
}

void func_020591b0(void) {
    struct Unk0205094cZ *v1;

    v1 = func_0202f368();
    v1->mUnk_2c = v1->mUnk_2c + 1;
    if (v1->mUnk_2c != 8) {
        return;
    }
    v1->mUnk_2c = 0;
    if (v1->mUnk_30 == 1) {
        v1->mUnk_00 = (s32(*)()) func_02059084;
    } else {
        v1->mUnk_00 = (s32(*)()) func_020590d4;
    }
}

void func_020590d4(void) {
    struct Unk020590d4Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    if (v2 == 0x20) {
        return;
    }
    v1->mUnk_2c = v2 + 1;
    if ((v1->mUnk_24 & 1) != 0) {
        v3 = v1->mUnk_2c << 0xe;
        v4 = ((struct Unk020590d4X *) data_0207c53c)[v3 / 32 >> 4].mUnk_00 << 6;
        v1->mUnk_1c->mUnk_06 = v4 / 0x1000 + 0x80;
    } else {
        v5 = v1->mUnk_2c << 0xe;
        v6 = ((struct Unk020590d4X *) data_0207c53c)[v5 / 32 >> 4].mUnk_00 << 6;
        v1->mUnk_1c->mUnk_06 = 0x80 - v6 / 0x1000;
    }
    v7 = v1->mUnk_2c * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v7 / 0x20;
}
