#include "main/code_02055e74.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_02111630[104];

void func_02056afc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0xc0, 0x60, 2, -1);
    *v1 = (s32(*)()) func_02056568;
}

void func_02056568(void) {
    struct Unk02056568Z *v1;
    struct Unk0211399c *v3;
    s32 v2;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v3 = func_0206e770();
    v2 = v1->mUnk_30;
    v4 = 0;
    if (v2 == 0) {
        if ((v1->mUnk_2c & 1) == 1) {
            if (func_0202acbc(v1->mUnk_1c, 0) != 0) {
                func_0206dc78(2);
                v1->mUnk_30++;
                v1->mUnk_3c = v3->mUnk_00;
            }
        } else {
            if (func_0202acbc(v1->mUnk_20, 0) != 0) {
                func_0206dc78(2);
                v1->mUnk_30++;
                v1->mUnk_3c = v3->mUnk_00;
            }
        }
    } else if (v2 == 1) {
        if (v3->mUnk_04 == 0) {
            func_0206dc78(-1);
            v1->mUnk_30 = 0;
        } else if ((v1->mUnk_2c & 1) == 1) {
            if (v3->mUnk_00 > v1->mUnk_3c) {
                v1->mUnk_30 = v2 + 1;
            }
        } else {
            if (v3->mUnk_00 < v1->mUnk_3c) {
                v1->mUnk_30 = v2 + 1;
            }
        }
    } else if (v2 == 2) {
        if ((v1->mUnk_2c & 1) == 1) {
            func_0202bfe4(v1->mUnk_1c, 0);
            func_0202bfe4(v1->mUnk_20, 3);
        } else {
            func_0202bfe4(v1->mUnk_1c, 1);
            func_0202bfe4(v1->mUnk_20, 2);
        }
        v1->mUnk_30++;
    } else if (v2 == 3) {
        v1->mUnk_34++;
        if (v1->mUnk_34 == 5) {
            v5 = v1->mUnk_2c < 9 ? v1->mUnk_2c : 9;
            if ((v1->mUnk_2c & 1) == 1) {
                func_0202c03c(v1->mUnk_24, v5 / 3 * 3 + 1);
            } else {
                func_0202c03c(v1->mUnk_24, v5 / 3 * 3 + 2);
            }
            v1->mUnk_24->mUnk_06 = 0x80;
            v1->mUnk_34 = 0;
            v1->mUnk_30++;
        }
    } else if (v2 == 4) {
        v1->mUnk_34++;
        if (v1->mUnk_34 == 2) {
            v5 = v1->mUnk_2c < 9 ? v1->mUnk_2c : 9;
            func_0202c03c(v1->mUnk_24, v5 / 3 * 3);
            v1->mUnk_24->mUnk_06 = (v1->mUnk_2c & 1) == 1 ? 0xe0 : 0x20;
            v1->mUnk_34 = 0;
            func_0202ec14(0x4f);
            v1->mUnk_2c++;
            if (v1->mUnk_2c == 0xd) {
                v1->mUnk_2c = 0;
                v1->mUnk_30++;
            } else {
                if ((v1->mUnk_2c & 1) == 1) {
                    func_0206de68(0x40, 0x60, -3, -1);
                } else {
                    func_0206de68(0xc0, 0x60, -2, -1);
                }
                v1->mUnk_30 = 0;
            }
        }
    } else if (v2 == 5) {
        if (v1->mUnk_34 == 0) {
            if (func_020197fc()->mUnk_16 == 4) {
                func_0202bfe4(v1->mUnk_20, 4);
                v1->mUnk_2c = 1;
            } else if (v1->mUnk_38 < 4) {
                func_0202bfe4(v1->mUnk_20, 4);
                v1->mUnk_2c = 1;
            }
        }
        v1->mUnk_34++;
        if (v1->mUnk_34 <= 0x18 && v1->mUnk_2c != 0) {
            v1->mUnk_20->mUnk_06 = 0xc8 - data_0207c53c[(v1->mUnk_34 << 0xf) / 0x18 >> 4].mUnk_00[0] * 0x30 / 0x1000;
        }
        v1->mUnk_1c->mUnk_06 = 0x38 - data_0207c53c[(v1->mUnk_34 << 0xf) / 0x1e >> 4].mUnk_00[0] * 0x40 / 0x1000;
        if (v1->mUnk_34 <= 0x10) {
            if (v1->mUnk_34 == 0x10) {
                func_0202bfe4(v1->mUnk_1c, 0);
                v1->mUnk_38++;
                func_0206ce88();
            }
            v1->mUnk_24->mUnk_06 = 0x20 - data_0207c53c[(v1->mUnk_34 << 0xf) / 0x1e >> 4].mUnk_00[0] * 0x40 / 0x1000;
        } else if (v1->mUnk_34 == 0x19) {
            func_0202c03c(v1->mUnk_24, 0);
            v1->mUnk_24->mUnk_06 = 0xe0;
        } else if (v1->mUnk_34 == 0x1e) {
            v1->mUnk_2c = 0;
            v1->mUnk_34 = 0;
            v1->mUnk_30 = 0;
            func_0206de68(0xc0, 0x60, -2, -1);
        }
    }
    if (func_020197fc()->mUnk_16 == 4) {
        if (func_02038374() == 2 && v1->mUnk_30 < 2) {
            v4 = 1;
        }
    } else if ((func_02038374() == 2 && v1->mUnk_30 < 2) || v1->mUnk_38 == 5) {
        v4 = 1;
    }
    if (v4 != 1) {
        return;
    }
    v1->mUnk_34 = 0;
    if (func_0202bdf4(v1->mUnk_1c) == 0) {
        v1->mUnk_1c->mUnk_28->mUnk_08 = 0;
    }
    if (func_0202bdf4(v1->mUnk_20) == 0) {
        v1->mUnk_20->mUnk_28->mUnk_08 = 0;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020564bc;
}

void func_020564bc(void) {
    struct Unk020564bcZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_38;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_38;
            if (v3 == 5) {
                func_02019818(0);
            } else if (v3 >= 4) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_02111698 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

static inline u16 func_0205632c_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_0205632c(void) {
    struct Unk0205632cY *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02111704, 0xd, -1, 0);
    v1->mUnk_20 = func_0202b024(1, &data_02111704, 0xe, -1, 0);
    v2 = (u16) ((v1->mUnk_28 << 0x10) / 5);
    v3 = func_0205632c_inline(8) + 0x10;
    v1->mUnk_1c->mUnk_06 = v3 * ((s16 *) data_0207c53c)[(v2 >> 4) * 2] / 0x1000 + 0x80;
    v3 = func_0205632c_inline(8) + 8;
    v1->mUnk_1c->mUnk_08 = v3 * ((s16 *) data_0207c53c)[(v2 >> 4) * 2 + 1] / 0x1000 + 0x60;
    v1->mUnk_1c->mUnk_0a = 0x1e;
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x28;
    v1->mUnk_00 = (s32(*)()) func_020562d8;
}

void func_020562d8(void) {
    struct Unk020562d8Y *v1;

    v1 = func_0202f368();
    if (func_020197fc()->mUnk_16 == 4) {
        return;
    }
    if (v1->mUnk_24->mUnk_38 != v1->mUnk_28) {
        return;
    }
    func_0202ec14(0xb);
    func_0202b1a0((struct Unk0206dd7c **) v1->mUnk_1c);
    func_0202b1a0((struct Unk0206dd7c **) v1->mUnk_20);
    v1->mUnk_10 = 1;
}

void func_02056210(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_021115c4 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 3;
        data_021115c0 = 1;
    } else {
        data_021115c0 = v2->mUnk_14;
    }
    func_02056130();
    func_020560c4();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205602c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_020561d4;
    v1->mUnk_14 = (s32(*)()) func_020561b8;
    func_0202c1a0(1);
}

void func_020561d4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = func_0202f368();
    v2 = data_021115c4;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = func_0202f834;
        data_021115c4 = 0;
    }
}

void func_020561b8(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02056090();
}

s32 func_02056130(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_((vu16 *) 0x4000050, 0, 9, 0, 0);
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

void func_020560c4(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0 = {{0,
                              0,
                              "data/yama/sp/MG008_sp00.NCBR",
                              "data/yama/sp/MG008_sp00.NCER",
                              "data/yama/sp/MG008_sp00.NANR",
                              "data/yama/sp/MG008_sp00.NCLR",
                              {0},
                              97280}};

    v1 = &b0;
    func_0202e0b8(v1, &data_021115c8);
    func_020383bc(0);
    func_0206df2c();
    func_0206df04(1);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02111630);
}

void func_02056090(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_021115c8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 2);
}

void func_0205602c(void) {
    struct Unk0206c5e8W *v1;

    v1 = func_0202f368();
    func_02019b4c(data_02111630);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    v1->mUnk_40 = 0x800;
    func_02038394(0x708);
    func_02055e74();
    func_0202f564((s32(*)()) func_0205580c, 0x16)->mUnk_20 = v1;
    v1->mUnk_00 = (s32(*)()) func_02055e20;
}

void func_02055e74(void) {
    struct Unk02055e74X *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(2, &data_021115c8, 0, -1, 0);
    v1->mUnk_1c->mUnk_0a = 0x18;
    if (data_021115c0 == 1) {
        v1->mUnk_1c->mUnk_06 = 0x60;
        v1->mUnk_1c->mUnk_08 = 0x22;
        func_0202b464(v1->mUnk_1c, 0, 0, 0x40, 0x60);
        v1->mUnk_1c->mUnk_24->mUnk_18 = 2;
    } else {
        v1->mUnk_1c->mUnk_06 = 0x6c;
        v1->mUnk_1c->mUnk_08 = 0x52;
        func_0202b464(v1->mUnk_1c, 0x40, 0, 0x28, 0x30);
        v1->mUnk_1c->mUnk_24->mUnk_18 = 4;
    }
    v1->mUnk_20 = func_0202b024(1, &data_021115c8, 0, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = 0xa0;
    v1->mUnk_20->mUnk_0a = 0x1e;
    v1->mUnk_24 = func_0202b024(1, &data_021115c8, 1, -1, 0);
    v1->mUnk_24->mUnk_06 = 0x80;
    v1->mUnk_24->mUnk_08 = 0x60;
    v2 = 0x16;
    v1->mUnk_24->mUnk_0a = v2;
    v2 = data_021115c0 == 1 ? 2 : 0xb;
    v1->mUnk_28 = func_0202b024(1, &data_021115c8, v2, -1, 0);
    v1->mUnk_28->mUnk_06 = 0x80;
    v1->mUnk_28->mUnk_08 = 0xd8;
    v1->mUnk_28->mUnk_0a = 0x18;
}
