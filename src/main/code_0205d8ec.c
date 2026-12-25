#include "main/code_0205d8ec.h"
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
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205b34c.h"
#include "main/code_0205cc84.h"
#include "main/code_0205e5cc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*data_020bc9d0[10])() = {func_0205dd04, func_0205dc10, func_0205da78, func_0205d8ec, func_0205d760,
                               func_0205d5d4, func_0205d448, func_0205d2a4, func_0205d184, func_0205d178};
void (*data_02111f68)();
struct Unk020d34c4 data_02111f6c;
struct Unk020d34c4 data_0211203c;
struct Unk020d34c4 data_021120a4;

void func_0205e4d8(void) {
    struct Unk0205e4d8Y *v1;
    s32 v2;
    struct Unk0207c53c *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    if (v1->mUnk_5c == 0) {
        func_0202c03c(v1->mUnk_1c, 0);
    }
    v1->mUnk_5c = v1->mUnk_5c + 1;
    v2 = v1->mUnk_5c;
    if (v2 > 0x1e) {
        v1->mUnk_5c = 0;
        v1->mUnk_00 = func_0205e6f4;
        return;
    }
    v3 = data_0207c53c;
    v4 = v3->mUnk_00[((v2 << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
    v1->mUnk_1c->mUnk_06 = v4 / 0x1000 + 0x80;
    v5 = v1->mUnk_5c;
    v6 = -v3[(v5 << 0xf) / 0x1e >> 4].mUnk_00[0] << 6;
    v1->mUnk_1c->mUnk_08 = v6 / 0x1000 + 0x60;
}

void func_0205e40c(void) {
    struct Unk0205e4d8Y *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_5c == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_58;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_60;
            v4 = v1->mUnk_58;
            if (v4 == v3) {
                func_02019818(0);
            } else {
                v5 = v3 << 3;
                if (v4 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_5c = v1->mUnk_5c + 1;
    if (func_02019808() == 3) {
        data_02112110 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0205e364(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02111f68 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 8;
    }
    func_0205e284();
    func_0205e204();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205e160, 0x10);
    v1->mUnk_00 = func_0205e328;
    v1->mUnk_14 = func_0205e30c;
    func_0202c1a0(1);
}

void func_0205e328(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = func_0202f368();
    v2 = data_02111f68;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = func_0202f834;
        data_02111f68 = 0;
    }
}

void func_0205e30c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205e1d0();
}

s32 func_0205e284(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4, 0);
    func_02038554();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0205e204(void) {
    struct Unk020226d0 b0[3] = {
        {{0,
          0,
          "data/yama/sp/MG025_sp10.NCBR",
          "data/yama/sp/MG025_sp10.NCER",
          "data/yama/sp/MG025_sp10.NANR",
          "data/yama/sp/MG025_sp10.NCLR",
          {0},
          97280}},
        {{0, 0, "data/yama/sp/MG025_sp00.NCBR", "data/yama/sp/MG025_sp00.NCER", "data/yama/sp/MG025_sp00.NANR",
          "data/yama/sp/MG025_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    func_0202e0b8(&b0[0], &data_02111f6c);
    func_0202e0b8(&b0[1], &data_02111fd4);
    func_0202e0b8(&b0[2], &data_0211203c);
    func_020383bc(0);
    func_0206ea34(2, &data_021120a4);
}

void func_0205e1d0(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111f6c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0205e160(void) {
    void (**v1)();

    v1 = func_0202f368();
    func_02019b4c(&data_021120a4);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x834);
    }
    func_0206d550(0x19, 5);
    func_0205dfc4();
    *v1 = func_0205def4;
}

void func_0205dfc4(void) {
    struct Unk0205da78Y *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_02111f6c, 1, -1, 0);
    v3 = 0;
    v4 = 0x40;
    v2->mUnk_06 = v4;
    v2->mUnk_08 = 0x30;
    v2->mUnk_0a = 0x14;
    v5 = -1;
    do {
        v6 = func_0202b024(1, &data_0211203c, 2, v5, 0);
        v6->mUnk_06 = v4;
        v6->mUnk_08 = 0x30;
        v3++;
        v6->mUnk_0a = 0x1e;
        v4 += 0x80;
    } while (v3 < 2);
    v1->mUnk_34 = func_0202b024(1, &data_02111f6c, 0, -1, 0);
    v1->mUnk_34->mUnk_06 = 0x88;
    v1->mUnk_34->mUnk_08 = 0x88;
    v1->mUnk_34->mUnk_0a = 0xc;
    v1->mUnk_34->mUnk_1a = 0;
    v1->mUnk_38 = func_0202b024(1, &data_02111f6c, 4, -1, 0);
    v1->mUnk_38->mUnk_06 = 0x88;
    v1->mUnk_38->mUnk_08 = 0x88;
    v1->mUnk_38->mUnk_0a = 0xa;
    v1->mUnk_38->mUnk_1a = 0;
    v1->mUnk_3c = func_0202b024(1, &data_02111fd4, 0, 0, 0);
    v1->mUnk_3c->mUnk_0a = 2;
    v7 = 0;
    v1->mUnk_3c->mUnk_1a = v7;
    do {
        v1->mUnk_1c[v7] = (struct Unk0205df24Y *) func_0202f564((s32(*)()) func_0205df50, 0x10);
        v1->mUnk_1c[v7]->mUnk_20 = v7;
        v7++;
    } while (v7 < 5);
}

void func_0205df50(void) {
    struct Unk0205df24Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02111f6c, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = (v1->mUnk_20 << 1) + 0xc0;
    v1->mUnk_1c->mUnk_08 = 0x30;
    v1->mUnk_1c->mUnk_0a = v1->mUnk_20 + 0x14;
    v1->mUnk_00 = func_0205df24;
}

void func_0205df24(void) {
    struct Unk0205df24Y *v1;

    v1 = func_0202f368();
    if (v1->mUnk_24 == 1) {
        v1->mUnk_1c->mUnk_1a = 0;
        v1->mUnk_24 = 0;
    }
}

void func_0205def4(void) {
    void (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_0205de58;
}

void func_0205de58(void) {
    struct Unk0205da78Y *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = 0;
    data_020bc9d0[v1->mUnk_44]();
    if (v1->mUnk_44 == 8) {
        return;
    }
    if (v1->mUnk_48 == 2) {
        return;
    }
    if (func_02038374() == 2) {
        v2 = 1;
    }
    if (func_020197fc()->mUnk_16 != 4 && v1->mUnk_40 == 5) {
        v2 = 1;
    }
    if (v2 != 1) {
        return;
    }
    v1->mUnk_4e = 0;
    func_02038384(0);
    v1->mUnk_00 = func_0205ddac;
}

void func_0205ddac(void) {
    struct Unk0205da78Y *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_4e == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_40;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_40;
            if (v3 == 5) {
                func_02019818(0);
            } else if (v3 >= 4) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (func_02019808() == 3) {
        data_02111f68 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0205dd04(void) {
    struct Unk0205da78Y *v1;

    v1 = func_0202f368();
    if (v1->mUnk_4e == 0) {
        v1->mUnk_3c->mUnk_06 = 0xc0;
        v1->mUnk_3c->mUnk_08 = 0x30;
        v1->mUnk_3c->mUnk_1a = 0x1f;
        v1->mUnk_4e = 1;
    }
    if (func_0202ac30(v1->mUnk_1c[0]->mUnk_1c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_4e = 0;
    if (func_020197fc()->mUnk_16 != 4) {
        v1->mUnk_1c[v1->mUnk_40]->mUnk_24 = 1;
    }
    v1->mUnk_34->mUnk_1a = 0x1f;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205dc10(void) {
    struct Unk0205da78Y *v1;
    struct Unk021139ac *v2;
    struct Unk0202add4 b0;
    struct Unk0202add4 b8;

    v1 = func_0202f368();
    v2 = func_0206e764();
    if (v1->mUnk_4e == 0) {
        v1->mUnk_3c->mUnk_06 = 0x40;
        v1->mUnk_3c->mUnk_08 = 0x30;
        v1->mUnk_4e = 1;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    b0.mUnk_04 = v2->mUnk_00;
    b0.mUnk_00 = b0.mUnk_04;
    b0.mUnk_06 = v2->mUnk_02;
    b0.mUnk_02 = b0.mUnk_06;
    b8.mUnk_00 = 0x18;
    b8.mUnk_04 = 0x68;
    b8.mUnk_02 = 8;
    b8.mUnk_06 = 0x58;
    if (func_0202add4(&b0, &b8) != 1) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_4e = 0;
    v1->mUnk_3c->mUnk_1a = 0;
    v1->mUnk_38->mUnk_1a = 0x1f;
    v1->mUnk_30 = (struct Unk0205ba0cY *) func_0202f564((s32(*)()) func_0205d0fc, 0x10);
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205da78(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0xb0) {
            return;
        }
        if (v4 > 0xc0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 > v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x88) {
                func_0202bfe4(v1->mUnk_34, 0);
                func_0202bfe4(v1->mUnk_38, 1);
                func_0202ec14(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mUnk_00;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 5;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d8ec(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x70) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 > 0x60) {
            return;
        }
        if (v5 < 0x50) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 < v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 >= 0x88) {
                func_0202bfe4(v1->mUnk_34, 2);
                func_0202ec14(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 6;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}
