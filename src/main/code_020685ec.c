#include "main/code_020685ec.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_02066cf4.h"
#include "main/code_02067940.h"
#include "main/code_020692b4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020be37c data_020be37c[12] = {
    {0,
     0,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {1, 1, {{0, 2}, {1, 1}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83J\x83\x8c\x81[\x82\xb1"},
    {2, 9, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {2, 3, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {4, 4, {{0, 2}, {0, 0}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {6,
     6,
     {{1, 1}, {0, 1}},
     "\x83G\x83r\x83`\x83\x8a\x82\xcc\x82\xbd\x82\xea",
     "\x82\xa9\x82\xbd\x82\xad\x82\xe8\x82\xb1"},
    {7, 7, {{0, 3}, {1, 1}}, "\x83\x8f\x83\x43\x83\x93", "\x83g\x83}\x83g\x83s\x83\x85\x81[\x83\x8c"},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {0,
     2,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {0,
     8,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
};

u8 data_020be64c[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct Unk020d34c4 data_02113030[1];
struct Unk020d34c4 data_02113098[1];

void func_02069114(void) {
    struct Unk020693dcZ *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_58 == 0) {
        func_0206de68(0x40, 0x68, 1, -1);
        v1->mUnk_58 = 1;
    }
    v3 = v1->mUnk_38;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0x28) {
            return;
        }
        if (v4 > 0x58) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 > 0x58) {
            return;
        }
        if (v5 < 0x48) {
            return;
        }
        func_0206dc78(2);
        v1->mUnk_38 = 1;
        v1->mUnk_36 = v2->mUnk_02;
        return;
    }
    if (v3 != 1) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_38 = 0;
        func_0206dc78(1);
        return;
    }
    v6 = v2->mUnk_02;
    if (v6 < v1->mUnk_36) {
        v1->mUnk_38 = 0;
        func_0206dc78(1);
        return;
    }
    v7 = v2->mUnk_00;
    if (v7 >= 0x28 && v7 <= 0x58) {
        if (v6 >= 0x80) {
            func_0202ec14(0x22);
            if (v1->mUnk_40 >= 0xf) {
                func_0202c03c(v1->mUnk_24, 0x16);
            } else {
                func_0202c03c(v1->mUnk_20, 0x14);
                v1->mUnk_24->mUnk_1a = 0;
            }
            v1->mUnk_58 = 0;
            v1->mUnk_38 = 0;
            v1->mUnk_48 = 2;
        }
        v1->mUnk_36 = v2->mUnk_02;
        return;
    }
    v1->mUnk_38 = 0;
    func_0206dc78(1);
}

void func_020690b8(void) {
    struct Unk020693dcZ *v1;
    struct Unk0210bc6c *v2;

    v1 = func_0202f368();
    if (func_0202ac30(v1->mUnk_20, 0) == 0) {
        return;
    }
    func_0202ec14(0x1a);
    func_0202bfe4(v1->mUnk_20, 1);
    v2 = v1->mUnk_24;
    func_0202bfe4(v2, v2->mUnk_18 - 0xd);
    v1->mUnk_2c->mUnk_1a = 0;
    v1->mUnk_48 = 5;
}

void func_02068f84(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = v1->mUnk_38;
    if (v2 == 0) {
        if (func_0202bdf4(v1->mUnk_20) == 0) {
            return;
        }
        v1->mUnk_2c->mUnk_06 = 0x40;
        v1->mUnk_2c->mUnk_08 = 0x40;
        v1->mUnk_2c->mUnk_1a = 0x1f;
        v1->mUnk_38 = 1;
        return;
    }
    if (v2 == 1) {
        if (func_0202ac30(v1->mUnk_28, 0) == 0) {
            return;
        }
        func_0202ec14(0x19);
        v1->mUnk_2c->mUnk_1a = 0;
        v1->mUnk_38 = 2;
        return;
    }
    if (v2 != 2) {
        return;
    }
    v1->mUnk_54 = v1->mUnk_54 + 1;
    v3 = v1->mUnk_54 << 0xe;
    v4 = ((s16 *) data_0207c53c)[(v3 / 16 >> 4 << 1) + 1] << 4;
    v1->mUnk_30->mUnk_08 = 0x78 - v4 / 0x1000;
    v5 = v1->mUnk_54 * 0x1f;
    v1->mUnk_30->mUnk_1a = v5 / 0x10;
    if (v1->mUnk_54 != 0x10) {
        return;
    }
    v1->mUnk_38 = 0;
    v1->mUnk_54 = v1->mUnk_38;
    v1->mUnk_48 = 2;
}

void func_02068ddc(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v1->mUnk_54 = v1->mUnk_54 + 1;
    v2 = v1->mUnk_54;
    if (v2 < 0x3c) {
        return;
    }
    v3 = v2 - 0x3c;
    if (v3 <= 0x3c) {
        if (v3 == 0x1e) {
            func_0206ce88();
            v4 = data_02113104;
            if (v4 == 1) {
                func_0202c03c(v1->mUnk_20, 1);
            } else if (v4 == 2) {
                func_0202bda4(v1->mUnk_20);
                func_0202bda4(v1->mUnk_24);
                func_0202c03c(v1->mUnk_20, 1);
                v1->mUnk_30->mUnk_1a = 0;
            }
            v1->mUnk_24->mUnk_1a = 0;
            if (v1->mUnk_4c == 4) {
                v1->mUnk_20->mUnk_1a = 0;
            }
        }
        v5 = (v1->mUnk_1c->mUnk_14 + 8) * data_0207c53c[(v3 << 0xf) / 0x3c >> 4].mUnk_00[0];
        v1->mUnk_24->mUnk_06 = 0x40 - v5 / 0x1000;
        v1->mUnk_20->mUnk_06 = v1->mUnk_24->mUnk_06;
        v1->mUnk_1c->mUnk_06 = v1->mUnk_20->mUnk_06;
        if (data_02113104 == 2) {
            v1->mUnk_30->mUnk_06 = v1->mUnk_1c->mUnk_06;
        }
        return;
    }
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v6 = v1->mUnk_40;
    if (v6 >= 0xa && v6 < 0xf) {
        v1->mUnk_50 = v1->mUnk_50 + 2;
    } else if (v6 >= 5) {
        v1->mUnk_50 = v1->mUnk_50 + 1;
    }
    v1->mUnk_40 = 0;
    v1->mUnk_54 = 0;
    v1->mUnk_48 = 0;
}

void func_02068d80(void) {
    struct Unk020693dcZ *v1;
    struct Unk0210bc6c *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_02113170, 0, -1, 0x1000);
    v2->mUnk_06 = v1->mUnk_34;
    v2->mUnk_08 = v1->mUnk_36;
    v2->mUnk_0a = 0xa;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_02068be8(void) {
    struct Unk02068ae4X *v1;
    struct Unk021139dc *v2;
    u16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v3 = ((v2->mUnk_00 >> 0x10) * 6) >> 0x10;
    v1->mUnk_1c = func_0202b024(1, &data_02113170, v3 + 3, -1, 0);
    v1->mUnk_20 = func_0202b024(1, &data_02113170, v3 + 9, -1, 0);
    v4 = v1->mUnk_28;
    if (v4 >= 0x28) {
        v4 -= 0x28;
        v5 = 0x14;
        v6 = 0x28;
    } else if (v4 >= 0x18) {
        v4 -= 0x18;
        v5 = 0x10;
        v6 = 0x20;
    } else if (v4 >= 0xc) {
        v4 -= 0xc;
        v5 = 0xc;
        v6 = 0x18;
    } else if (v4 >= 4) {
        v5 = 8;
        v6 = 0x10;
        v4 -= 4;
    } else {
        v5 = 4;
        v6 = 8;
    }
    v7 = v6 * ((s16 *) data_0207c53c)[(u16) ((v4 << 0x10) / v5) >> 4 << 1];
    v1->mUnk_1c->mUnk_06 = v7 / 0x1000 + 0xb8;
    v8 = v6 * ((s16 *) data_0207c53c)[((u16) ((v4 << 0x10) / v5) >> 4 << 1) + 1];
    v1->mUnk_1c->mUnk_08 = v8 / 0x1000 + 0x60;
    v1->mUnk_1c->mUnk_0a = 0x14;
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x1e;
    v1->mUnk_00 = func_02068ae4;
}

void func_02068ae4(void) {
    struct Unk02068ae4X *v1;
    struct Unk0211399c *v2;
    struct Unk020693dcZ *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v1->mUnk_24;
    if (v3->mUnk_48 != 0) {
        return;
    }
    if (v3->mUnk_38 == 0) {
        v1->mUnk_34 = 0;
        v1->mUnk_2c = 0;
        return;
    }
    v4 = v1->mUnk_1c;
    v6 = v4->mUnk_06 - v2->mUnk_00;
    v5 = v4->mUnk_08 - v2->mUnk_02;
    if (v6 * v6 + v5 * v5 > 0x10) {
        v7 = FX_Atan2Idx(v5, v6);
        if (v1->mUnk_34 == 0) {
            v1->mUnk_34 = 1;
        } else {
            v8 = v7 - v1->mUnk_30;
            if (v8 > 0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v8 - 0x10000);
            } else if (v8 < -0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v8 + 0x10000);
            } else {
                v1->mUnk_2c = v1->mUnk_2c + v8;
            }
        }
        v9 = v1->mUnk_2c;
        if (v9 < 0) {
            v9 = -v9;
        }
        if (v9 > 0xe000) {
            v1->mUnk_24->mUnk_5c = 1;
            v1->mUnk_00 = func_02068a54;
        }
        v1->mUnk_30 = v7;
        return;
    }
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
}

void func_02068a54(void) {
    struct Unk02068ae4X *v1;
    struct Unk020693dcZ *v2;
    struct Unk020693dcZ *v3;
    struct Unk020693dcZ *v4;

    v1 = func_0202f368();
    if (func_02038374() == 0) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2->mUnk_38 != 0) {
        return;
    }
    if (v2->mUnk_5c == 1) {
        func_0202ec14(0x1b);
        v1->mUnk_24->mUnk_5c = 0;
    }
    v3 = v1->mUnk_24;
    v3->mUnk_40 = v3->mUnk_40 + 1;
    v4 = v1->mUnk_24;
    v4->mUnk_44 = v4->mUnk_44 + 1;
    v1->mUnk_1c->mUnk_0a = 0xf;
    v1->mUnk_20->mUnk_0a = 0x10;
    v1->mUnk_00 = func_020689d0;
}

void func_020689d0(void) {
    struct Unk02068ae4X *v1;
    struct Unk0210bc6c *v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_38 = v1->mUnk_38 + 1;
    v2 = v1->mUnk_1c;
    v2->mUnk_08 = v2->mUnk_08 - 4;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v3 = v1->mUnk_38 * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x10;
    v1->mUnk_20->mUnk_1a = 0;
    if (v1->mUnk_38 == 0x10) {
        v1->mUnk_00 = func_020689c4;
    }
}

void func_020689c4(void) {
    func_0202f368();
}

void func_020688c4(void) {
    struct Unk0202f834Z *v1;
    s32 v2;

    v1 = func_0202f368();
    data_02112eec = 0;
    v2 = func_020197fc()->mUnk_14;
    data_02112ef0 = v2;
    if (v2 >= 0xc) {
        data_02112ef0 = 0;
    }
    if (data_020be37c[data_02112ef0].mUnk_00 == -1) {
        data_02112ef0 = 0;
    }
    data_02112ef4 = &data_020be37c[data_02112ef0];
    func_020687c0();
    func_02068688();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_020685ec, 0x10);
    v1->mUnk_00 = func_02068888;
    v1->mUnk_14 = func_02068868;
    func_0202c1a0(1);
}

void func_02068888(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = func_0202f368();
    v2 = data_02112eec;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = func_0202f834;
        data_02112eec = 0;
    }
}

void func_02068868(void) {
    func_02034174();
    func_0202dd48();
    func_0202b0f0();
    func_02068654();
}

s32 func_020687c0(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 2, 4},
    };

    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_02038554();
    func_0202e404(0, 1, 5, 4, data_020be64c);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02068688(void) {
    struct Unk020226d0 b0[3] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG049_sp00.NCBR", "data/yama/sp/MG049_sp00.NCER", "data/yama/sp/MG049_sp00.NANR",
          "data/yama/sp/MG049_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG049_sp10.NCBR",
          "data/yama/sp/MG049_sp10.NCER",
          "data/yama/sp/MG049_sp10.NANR",
          "data/yama/sp/MG049_sp10.NCLR",
          {0},
          0x17c00}},
    };

    b0[1].mUnk_00.mUnk_08[0x16] = data_02112ef4->mUnk_00 + 0x30;
    b0[1].mUnk_00.mUnk_0c[0x16] = data_02112ef4->mUnk_00 + 0x30;
    b0[1].mUnk_00.mUnk_10[0x16] = data_02112ef4->mUnk_00 + 0x30;
    b0[1].mUnk_00.mUnk_14[0x16] = data_02112ef4->mUnk_00 + 0x30;
    b0[2].mUnk_00.mUnk_08[0x16] = data_02112ef4->mUnk_02 + 0x30;
    b0[2].mUnk_00.mUnk_0c[0x16] = data_02112ef4->mUnk_02 + 0x30;
    b0[2].mUnk_00.mUnk_10[0x16] = data_02112ef4->mUnk_02 + 0x30;
    b0[2].mUnk_00.mUnk_14[0x16] = data_02112ef4->mUnk_02 + 0x30;
    func_0202e0b8(&b0[0], &data_02112ef8);
    func_0202e0b8(&b0[1], data_02112f60);
    func_0202e0b8(&b0[2], data_02112fc8);
    func_020383bc(0);
    func_0206ea34(2, data_02113030);
    func_0206ea34(1, data_02113098);
}

void func_02068654(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112ef8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_020685ec(void) {
    void (**v1)();

    v1 = func_0202f368();
    func_02019b4c(data_02113030);
    func_02034394(&data_02112ef8, data_02113098);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x708);
    func_0206df1c(data_02112f60);
    func_02068368();
    *v1 = func_020682a8;
}
