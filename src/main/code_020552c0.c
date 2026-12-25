#include "main/code_020552c0.h"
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
#include "main/code_020546d8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02055e20(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206dd7c(0x80, 0x70, 0, 7, 0);
    *v1 = (s32(*)()) func_02055ddc;
}

void func_02055ddc(void) {
    struct Unk02055ddcZ *v1;

    v1 = func_0202f368();
    func_02055a6c();
    if (v1->mUnk_2c < v1->mUnk_40 && func_02038374() != 2) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205596c;
}

// non-matching: regs, order: 25 words differ (first +0x14)
void func_02055a6c(void) {
    struct Unk02055a6cX *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk0211399c *v4;
    s32 v5;
    s32 v6;
    struct Unk0210c0bc *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk021139dc *v16;
    struct Unk02055a6cT *v17;
    s32 v18;
    s32 v19;
    s32 v20;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = v1->mUnk_30;
    v4 = func_0206e770();
    if (v3 == 0) {
        if (func_0202acbc(v1->mUnk_1c, 0) == 0) {
            return;
        }
        func_0206dbb0(2, 0);
        v1->mUnk_30 = v4->mUnk_00 - v1->mUnk_1c->mUnk_06;
        v1->mUnk_3c = 0;
        return;
    }
    if (v4->mUnk_04 == 1) {
        v5 = v4->mUnk_00 - v3;
        v6 = data_021115c0 == 1 ? 0x80 : 0x98;
        if (v5 < 0x40) {
            v5 = 0x40;
        } else if (v5 > v6) {
            v5 = v6;
        }
        v7 = v1->mUnk_1c;
        v8 = v7->mUnk_06;
        v7->mUnk_06 = v5;
        v9 = v5 - v8;
        if (v1->mUnk_38 != 0x200) {
            if (v2->mUnk_16 == 4) {
                v10 = v2->mUnk_30.mUnk_00;
                v11 = (v9 < 0 ? -v9 : v9) / (v10 + 4);
                v1->mUnk_38 = v11 * (v10 + 1) + v1->mUnk_38;
            } else {
                v12 = v9 < 0 ? -v9 : v9;
                v13 = v12 + ((u32) (v12 >> 1) >> 0x1e);
                v11 = v13 >> 2;
                v1->mUnk_38 = v1->mUnk_38 + (v13 >> 2);
            }
            if (v1->mUnk_38 >= 0x200) {
                func_0206dc88(0x80, 0x90, 1, 1);
                v1->mUnk_38 = 0x200;
            }
        } else {
            v11 = (v9 < 0 ? -v9 : v9) / 0x10;
        }
        v1->mUnk_2c = v1->mUnk_2c + v11;
        v14 = v1->mUnk_40;
        if (v1->mUnk_2c > v14) {
            v1->mUnk_2c = v14;
        }
        if (v11 != 0) {
            if (v9 > 0 && v1->mUnk_3c != 1) {
                func_0202ec14(0x4c);
                v1->mUnk_3c = 1;
            } else if (v9 < 0 && v1->mUnk_3c != 2) {
                func_0202ec14(0x4d);
                v1->mUnk_3c = 2;
            }
        }
        for (v15 = 0; v15 < v11; v15++) {
            v16 = func_0206eab8();
            v16->mUnk_00 = v16->mUnk_04 * v16->mUnk_00 + v16->mUnk_08;
            if ((u16) ((u32) ((v16->mUnk_00 >> 0x10) * 3) >> 0x10) == 0) {
                v17 = (struct Unk02055a6cT *) func_0202f564((s32(*)()) func_020558bc, 0x10);
                v17->mUnk_20 = v1->mUnk_1c->mUnk_06 + 0x20;
                v17->mUnk_20 = v17->mUnk_20 + (v9 > 0 ? v15 * -4 : v15 * 4);
                v17->mUnk_22 = 0xa0;
            }
        }
        if (data_021115c0 == 1) {
            v18 = v1->mUnk_2c * 0x38 / v1->mUnk_40;
            v1->mUnk_1c->mUnk_08 = v18 + 0x22;
            func_0202b464(v1->mUnk_1c, 0, 0, 0x40, (u16) (0x60 - v18));
            v19 = (v1->mUnk_2c << 5) / v1->mUnk_40;
        } else {
            v20 = (v1->mUnk_2c << 5) / v1->mUnk_40;
            v1->mUnk_1c->mUnk_08 = v20 + 0x52;
            func_0202b464(v1->mUnk_1c, 0x40, 0, 0x28, (u16) (0x30 - v20));
            v19 = (v1->mUnk_2c << 4) / v1->mUnk_40;
        }
        v1->mUnk_28->mUnk_08 = 0xd8 - v19;
        return;
    }
    func_0206dbb0(-1, 0);
    v1->mUnk_30 = 0;
}

void func_0205596c(void) {
    struct Unk0205596cZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_2c >= v1->mUnk_40) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_40;
            v4 = v1->mUnk_2c;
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
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_021115c4 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_020558bc(void) {
    struct Unk020558bcY *v1;
    s32 v2;
    struct Unk021139dc *v3;

    v1 = func_0202f368();
    v2 = data_021115c0 == 1 ? 0 : 3;
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    v1->mUnk_1c = func_0202b024(1, &data_021115c8, 0, v2 + (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 3) >> 0x10), 0);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_20;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_22;
    v1->mUnk_1c->mUnk_0a = 0x1c;
    v1->mUnk_00 = (s32(*)()) func_0205588c;
}

void func_0205588c(void) {
    struct Unk0205588cZ *v1;

    v1 = func_0202f368();
    if (func_0202bdf4(v1->mUnk_1c) == 0) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_1c));
    v1->mUnk_10 = 1;
}

// non-matching: size: 20 bytes smaller (0x6c vs 0x80); 10 words differ (first +0x8)
void func_0205580c(void) {
    struct Unk0205580cY *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_1c = func_0202b024(1, &data_021115c8, data_021115c0 == 1 ? 3 : 0xc);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x58;
    v1->mUnk_1c->mUnk_0a = 0x1c;
    v1->mUnk_00 = (s32(*)()) func_0205575c;
}

void func_0205575c(void) {
    struct Unk0205575cX *v1;
    struct Unk0205575cY *v2;

    v1 = func_0202f368();
    if (func_02038374() == 0) {
        return;
    }
    v1->mUnk_1c->mUnk_08 = (v1->mUnk_20->mUnk_38 << 3) / 0x200 + 0x58;
    v2 = v1->mUnk_20;
    if (v2->mUnk_38 != 0x200) {
        return;
    }
    if (func_0202ac30(v2->mUnk_20, 0) == 0) {
        return;
    }
    func_0206dbb0(4, 1);
    func_0202ec14(0x4e);
    func_0202c03c(v1->mUnk_1c, data_021115c0 == 1 ? 4 : 0xd);
    v1->mUnk_00 = (s32(*)()) func_020556d0;
    v1->mUnk_20->mUnk_38 = 0;
}

void func_020556d0(void) {
    struct Unk020556d0Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202f368();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24;
    if (v2 <= 0x10) {
        v1->mUnk_1c->mUnk_08 = v2 * 0x38 / 0x10 + 0x60;
        return;
    }
    v1->mUnk_24 = 0;
    v3 = v1->mUnk_1c;
    v3->mUnk_08 = 0x58;
    if (data_021115c0 == 1) {
        v3 = (struct Unk0210bc6c *) 0x3;
    } else {
        v3 = (struct Unk0210bc6c *) 0xc;
    }
    func_0202c03c(v1->mUnk_1c, (s32) v3);
    v1->mUnk_00 = (s32(*)()) func_0205575c;
}

void func_0205563c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02111484 = 0;
    func_02055558();
    func_020554ec();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02055474, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02055600;
    v1->mUnk_14 = (s32(*)()) func_020555e4;
    func_0202c1a0(1);
}

void func_02055600(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111484;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111484 = 0;
    }
}

void func_020555e4(void) {
    func_0202dd48();
    func_0202b0f0();
    func_020554b8();
}

s32 func_02055558(void) {
    s32 v1;
    struct Unk02055558Y b4;

    b4.mUnk_00 = data_02083c00.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    func_0202e404(0, 1, 5, 5, data_020bb920);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x84 vs 0x6c); 22 words differ (first +0x0)
void func_020554ec(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];

    v1 = &b0;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_02083c1c.mUnk_00;
    }
    func_0202e0b8(&b0, &data_02111488);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_02111558);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) data_021114f0);
}

void func_020554b8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111488;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02055474(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_02019b4c(data_021114f0);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x4b0);
    func_020553c0();
    *v1 = (s32(*)()) func_02055278;
}

// non-matching: regs, order: 18 words differ (first +0xc)
void func_020553c0(void) {
    s32 v1;
    struct Unk020553c0Y *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = (s32) func_0202f368();
    v2 = func_0202b024(1, &data_02111558, 0, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x3f;
    v3 = 0;
    do {
        v4 = v1 + (v3 << 2);
        *(struct Unk020553c0Z **) ((u8 *) v4 + 0x1c) =
            (struct Unk020553c0Z *) func_0202f564((s32(*)()) func_020552c0, 0x10);
        (*(struct Unk020553c0Z **) ((u8 *) v4 + 0x1c))->mUnk_2c = data_020bb8e0[v3].mUnk_00;
        v5 = data_020bb8e0[v3].mUnk_02;
        v6 = v3 + 0xa;
        v3++;
        (*(struct Unk020553c0Z **) ((u8 *) v4 + 0x1c))->mUnk_2e = v5 - 0x10;
        (*(struct Unk020553c0Z **) ((u8 *) v4 + 0x1c))->mUnk_30 = v6;
    } while (v3 < 0x10);
}

void func_020552c0(void) {
    struct Unk020552c0Y *v1;
    struct Unk021139dc *v2;

    v1 = func_0202f368();
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v1->mUnk_24 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 3) >> 0x10) * 5;
    v1->mUnk_1c = func_0202b024(1, &data_02111488, v1->mUnk_24, -1, 0);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_2c;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_2e;
    v1->mUnk_1c->mUnk_0a = v1->mUnk_30;
    v1->mUnk_20 = func_0202b024(1, &data_02111488, v1->mUnk_24 + 4, -1, 0);
    v1->mUnk_20->mUnk_06 = v1->mUnk_2c;
    v1->mUnk_20->mUnk_08 = v1->mUnk_2e;
    v1->mUnk_20->mUnk_0a = 0x3e;
    v1->mUnk_20->mUnk_1a = 0;
    v1->mUnk_00 = (s32(*)()) func_020552b4;
}
