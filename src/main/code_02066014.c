#include "main/code_02066014.h"
#include "code_020015b0.h"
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
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205d8ec.h"
#include "main/code_020654ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*data_020bd970[9])(void) = {func_020667c8, func_020666f8, func_02066550, func_020663b4, func_02066218,
                                  func_02066014, func_02065e78, func_02065d74, func_02065d68};
struct Unk020d34c4 data_02112c78;
struct Unk020d34c4 data_02112ce0;

s32 func_02066c6c(void) {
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
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02066c00(void) {
    struct Unk020226d0 v1[2] = {
        {{0, 0, "data/yama/sp/MG047_sp00.NCBR", "data/yama/sp/MG047_sp00.NCER", "data/yama/sp/MG047_sp00.NANR",
          "data/yama/sp/MG047_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    func_0202e0b8(&v1[0], &data_02112c10);
    func_0202e0b8(&v1[1], &data_02112c78);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, &data_02112ce0);
}

void func_02066bcc(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112c10;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02066b78(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_02019b4c(&data_02112ce0);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x834);
    func_0206d550(0x2f, 5);
    func_02066a10();
    *v1 = (s32(*)()) func_020669e0;
}

void func_02066a10(void) {
    struct Unk02066a10X *v1;
    struct Unk020552c0Z *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk020552c0Z *v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_02112c10, 1, -1, 0);
    v3 = 0;
    v4 = 0x40;
    v2->mUnk_06 = v4;
    v2->mUnk_08 = 0x30;
    v2->mUnk_0a = 0x1e;
    v5 = -1;
    do {
        v6 = func_0202b024(1, &data_02112c78, 2, v5, 0);
        v6->mUnk_06 = v4;
        v6->mUnk_08 = 0x30;
        v3++;
        v6->mUnk_0a = 0x28;
        v4 += 0x80;
    } while (v3 < 2);
    v1->mUnk_30 = func_0202b024(1, &data_02112c10, 0, -1, 0);
    v1->mUnk_30->mUnk_06 = 0x88;
    v1->mUnk_30->mUnk_08 = 0x88;
    v1->mUnk_30->mUnk_0a = 0x16;
    v1->mUnk_30->mUnk_1a = 0;
    v1->mUnk_34 = func_0202b024(1, &data_02112c10, 4, -1, 0);
    v1->mUnk_34->mUnk_06 = 0x88;
    v1->mUnk_34->mUnk_08 = 0x88;
    v7 = 0;
    v1->mUnk_34->mUnk_0a = 0x14;
    v1->mUnk_34->mUnk_1a = v7;
    do {
        v1->mUnk_1c[v7] = func_0202f564((s32(*)()) func_02066880, 0x10);
        v1->mUnk_1c[v7]->mUnk_20 = (struct Unk0206c5e8W *) v7;
        v7++;
    } while (v7 < 5);
}

void func_020669e0(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02066974;
}

void func_02066974(void) {
    struct Unk02066974Z *v1;

    v1 = func_0202f368();
    data_020bd970[v1->mUnk_3c]();
    if (v1->mUnk_3c == 7) {
        return;
    }
    if (v1->mUnk_40 == 2) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_38 != 5) {
        return;
    }
    v1->mUnk_46 = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020668f4;
}

void func_020668f4(void) {
    struct Unk020668f4Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_46 == 0) {
        v2 = v1->mUnk_38;
        if (v2 == 5) {
            func_02019818(0);
        } else if (v2 >= 4) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_46 = v1->mUnk_46 + 1;
    if (func_02019808() == 3) {
        data_02112c0c = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02066880(void) {
    struct Unk0205df24Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112c10, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = (v1->mUnk_20 << 1) + 0xc0;
    v1->mUnk_1c->mUnk_08 = 0x30;
    v1->mUnk_1c->mUnk_0a = v1->mUnk_20 + 0x1e;
    v1->mUnk_00 = func_02066854;
}

void func_02066854(void) {
    struct Unk0205df24Y *v1;

    v1 = func_0202f368();
    if (v1->mUnk_24 == 1) {
        v1->mUnk_1c->mUnk_1a = 0;
        v1->mUnk_24 = 0;
    }
}

void func_020667c8(void) {
    struct Unk020667c8X *v1;

    v1 = func_0202f368();
    if (v1->mUnk_46 == 0) {
        func_0206dd6c(0xc0, 0x30);
        v1->mUnk_46 = 1;
    }
    if (func_0202ac30(v1->mUnk_1c[v1->mUnk_38]->mUnk_1c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_46 = 0;
    v1->mUnk_1c[v1->mUnk_38]->mUnk_24 = 1;
    v1->mUnk_30->mUnk_1a = 0x1f;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_020666f8(void) {
    struct Unk020666f8Y *v1;
    struct Unk021139ac *v2;
    s32 v3;
    struct Unk0202add4 b0;
    struct Unk020666f8W b8;

    v1 = func_0202f368();
    v2 = func_0206e764();
    if (v1->mUnk_46 == 0) {
        func_0206dd6c(0x40, 0x30);
        v1->mUnk_46 = 1;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    b0.mUnk_04 = v2->mUnk_00;
    b0.mUnk_00 = b0.mUnk_04;
    b0.mUnk_06 = v2->mUnk_02;
    v3 = b0.mUnk_06;
    b8.mUnk_00 = 0x18;
    b8.mUnk_04 = 0x68;
    b0.mUnk_02 = v3;
    b8.mUnk_02 = 8;
    b8.mUnk_06 = 0x58;
    if (func_0202add4(&b0, (struct Unk0202add4 *) (&b8)) != 1) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_46 = 0;
    v1->mUnk_34->mUnk_1a = 0x1f;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_02066550(void) {
    struct Unk02066550Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_46 == 0) {
        func_0206de68(0xa0, 0x88, 2, -1);
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_40;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0xb0) {
            return;
        }
        if (v4 > 0xc0) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        func_0206dc78(2);
        v1->mUnk_40 = 1;
        v1->mUnk_42 = v2->mUnk_00;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v6 = v2->mUnk_00;
        if (v6 > v1->mUnk_42) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v7 = v2->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x88) {
                func_0202bfe4(v1->mUnk_30, 0);
                func_0202bfe4(v1->mUnk_34, 1);
                func_0202ec14(0x21);
                v1->mUnk_40 = 2;
            }
            v1->mUnk_42 = v2->mUnk_00;
            return;
        }
        v1->mUnk_40 = 0;
        func_0206dc78(1);
        return;
    }
    if (func_0202bdf4(v1->mUnk_30) == 0) {
        return;
    }
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_020663b4(void) {
    struct Unk02066218Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_46 == 0) {
        func_0206de68(0x84, 0x70, 1, -1);
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_40;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0x6c) {
            return;
        }
        if (v4 > 0x9c) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 > 0x60) {
            return;
        }
        if (v5 < 0x50) {
            return;
        }
        func_0206dc78(2);
        v1->mUnk_40 = 1;
        v1->mUnk_44 = v2->mUnk_02;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v6 = v2->mUnk_02;
        if (v6 < v1->mUnk_44) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v7 = v2->mUnk_00;
        if (v7 >= 0x6c && v7 <= 0x9c) {
            if (v6 >= 0x88) {
                func_0202bfe4(v1->mUnk_30, 2);
                func_0202ec14(0x21);
                v1->mUnk_40 = 2;
            }
            v1->mUnk_44 = v2->mUnk_02;
            return;
        }
        v1->mUnk_40 = 0;
        func_0206dc78(1);
        return;
    }
    if (func_0202bdf4(v1->mUnk_30) == 0) {
        return;
    }
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_02066218(void) {
    struct Unk02066218Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_46 == 0) {
        func_0206de68(0x84, 0xa0, 0, -1);
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_40;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0x6c) {
            return;
        }
        if (v4 > 0x9c) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 < 0xb0) {
            return;
        }
        if (v5 > 0xc0) {
            return;
        }
        func_0206dc78(2);
        v1->mUnk_40 = 1;
        v1->mUnk_44 = v2->mUnk_02;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v6 = v2->mUnk_02;
        if (v6 > v1->mUnk_44) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v7 = v2->mUnk_00;
        if (v7 >= 0x6c && v7 <= 0x9c) {
            if (v6 <= 0x88) {
                func_0202bfe4(v1->mUnk_30, 3);
                func_0202ec14(0x21);
                v1->mUnk_40 = 2;
            }
            v1->mUnk_44 = v2->mUnk_02;
            return;
        }
        v1->mUnk_40 = 0;
        func_0206dc78(1);
        return;
    }
    if (func_0202bdf4(v1->mUnk_30) == 0) {
        return;
    }
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_02066014(void) {
    struct Unk02066014Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    struct Unk02066014X *v6;
    u32 v7;
    u32 v8;
    s32 v9;
    struct Unk02066014X *v10;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_46 == 0) {
        func_0206de68(0x70, 0x88, 1, -1);
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_40;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0x58) {
            return;
        }
        if (v4 > 0x88) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 < 0x68) {
            return;
        }
        if (v5 > 0x78) {
            return;
        }
        func_0202ec14(0x1c);
        v6 = (struct Unk02066014X *) func_0202f564((s32(*)()) func_02065cfc, 0x10);
        v6->mUnk_28 = 0x70;
        v6->mUnk_2a = v2->mUnk_02 + 8;
        func_0206dc78(2);
        v1->mUnk_40 = 1;
        v1->mUnk_44 = v2->mUnk_02;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
        } else {
            v7 = v2->mUnk_02;
            if (v7 < v1->mUnk_44) {
                v1->mUnk_40 = 0;
                func_0206dc78(1);
            } else {
                v8 = v2->mUnk_00;
                if (v8 >= 0x58 && v8 <= 0x88) {
                    if (v7 >= 0xa0) {
                        v1->mUnk_40 = 2;
                    }
                    if (v2->mUnk_02 - v1->mUnk_44 >= 1) {
                        for (v9 = 0;; v9 += 2) {
                            if (v2->mUnk_02 - v9 <= v1->mUnk_44) {
                                break;
                            }
                            v10 = (struct Unk02066014X *) func_0202f564((s32(*)()) func_02065cfc, 0x10);
                            v10->mUnk_28 = 0x70;
                            v10->mUnk_2a = v2->mUnk_02 - v9 + 8;
                            if (v10->mUnk_2a > 0xa0) {
                                v10->mUnk_2a = 0xa0;
                            }
                        }
                    }
                    v1->mUnk_44 = v2->mUnk_02;
                } else {
                    v1->mUnk_40 = 0;
                    func_0206dc78(1);
                }
            }
        }
        if (v1->mUnk_40 == 1) {
            return;
        }
        func_0202ebc4(0x1c);
        return;
    }
    v1->mUnk_46 = v1->mUnk_46 + 1;
    if (v1->mUnk_46 <= 0x20) {
        return;
    }
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}
