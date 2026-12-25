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

// non-matching: size, frame: 12 bytes larger (0x5a0 vs 0x594); 136 words differ (first +0x0)
void func_02056568(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x30);
    v3 = (s32) func_0206e770();
    v4 = 0;
    if (v2 == 0) {
        if ((*(s32 *) ((u8 *) v1 + 0x2c) & 1) == 1) {
            if (func_0202acbc((void *) (*(s32 *) ((u8 *) v1 + 0x1c)), v4) != 0) {
                func_0206dc78(2);
                (*(s32 *) ((u8 *) v1 + 0x30))++;
                *(s32 *) ((u8 *) v1 + 0x3c) = *(u16 *) ((u8 *) v3);
            }
        } else if (func_0202acbc((void *) (*(s32 *) ((u8 *) v1 + 0x20)), v4) != 0) {
            func_0206dc78(2);
            (*(s32 *) ((u8 *) v1 + 0x30))++;
            *(s32 *) ((u8 *) v1 + 0x3c) = *(u16 *) ((u8 *) v3);
        }
    } else if (v2 == 1) {
        if (*(u16 *) ((u8 *) v3 + 4) == 0) {
            func_0206dc78(-1);
            *(s32 *) ((u8 *) v1 + 0x30) = v4;
        } else if ((*(s32 *) ((u8 *) v1 + 0x2c) & 1) == 1) {
            if (*(u16 *) ((u8 *) v3) > *(s32 *) ((u8 *) v1 + 0x3c)) {
                *(s32 *) ((u8 *) v1 + 0x30) = v2 + 1;
            }
        } else if (*(u16 *) ((u8 *) v3) < *(s32 *) ((u8 *) v1 + 0x3c)) {
            *(s32 *) ((u8 *) v1 + 0x30) = v2 + 1;
        }
    } else if (v2 == 2) {
        if ((*(s32 *) ((u8 *) v1 + 0x2c) & 1) == 1) {
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), v4);
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20)), 3);
        } else {
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 1);
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20)), 2);
        }
        (*(s32 *) ((u8 *) v1 + 0x30))++;
    } else if (v2 == 3) {
        (*(s32 *) ((u8 *) v1 + 0x34))++;
        if (*(s32 *) ((u8 *) v1 + 0x34) == 5) {
            v9 = *(s32 *) ((u8 *) v1 + 0x2c);
            v3 = v9 < 9 ? v9 : 9;
            if ((v9 & 1) == 1) {
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)), v3 / 3 * 3 + 1);
            } else {
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)), v3 / 3 * 3 + 2);
            }
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 6) = 0x80;
            *(s32 *) ((u8 *) v1 + 0x34) = 0;
            (*(s32 *) ((u8 *) v1 + 0x30))++;
        }
    } else if (v2 == 4) {
        (*(s32 *) ((u8 *) v1 + 0x34))++;
        if (*(s32 *) ((u8 *) v1 + 0x34) == 2) {
            v7 = *(s32 *) ((u8 *) v1 + 0x2c);
            if (v7 >= 9) {
                v7 = 9;
            }
            func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)), v7 / 3 * 3);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 6) = (*(s32 *) ((u8 *) v1 + 0x2c) & 1) == 1 ? 0xe0 : 0x20;
            *(s32 *) ((u8 *) v1 + 0x34) = 0;
            func_0202ec14(0x4f);
            (*(s32 *) ((u8 *) v1 + 0x2c))++;
            v8 = *(s32 *) ((u8 *) v1 + 0x2c);
            if (v8 == 0xd) {
                *(s32 *) ((u8 *) v1 + 0x2c) = 0;
                (*(s32 *) ((u8 *) v1 + 0x30))++;
            } else {
                if ((v8 & 1) == 1) {
                    func_0206de68(0x40, 0x60, -3, -1);
                } else {
                    func_0206de68(0xc0, 0x60, -2, -1);
                }
                *(s32 *) ((u8 *) v1 + 0x30) = 0;
            }
        }
    } else if (v2 == 5) {
        if (*(s32 *) ((u8 *) v1 + 0x34) == 0) {
            if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 4) {
                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20)), 4);
                *(s32 *) ((u8 *) v1 + 0x2c) = 1;
            } else if (*(s32 *) ((u8 *) v1 + 0x38) < 4) {
                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20)), 4);
                *(s32 *) ((u8 *) v1 + 0x2c) = 1;
            }
        }
        (*(s32 *) ((u8 *) v1 + 0x34))++;
        v5 = *(s32 *) ((u8 *) v1 + 0x34);
        if (v5 <= 0x18 && *(s32 *) ((u8 *) v1 + 0x2c) != 0) {
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 6) =
                0xc8 - (s16) * (s16 *) ((u8 *) data_0207c53c + ((v5 << 0xf) / 0x18 >> 4 << 2)) * 0x30 / 0x1000;
        }
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) =
            0x38 -
            (*(s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x34) << 0xf) / 0x1e >> 4 << 2)) << 6) / 0x1000;
        v6 = *(s32 *) ((u8 *) v1 + 0x34);
        if (v6 <= 0x10) {
            if (v6 == 0x10) {
                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 0);
                (*(s32 *) ((u8 *) v1 + 0x38))++;
                func_0206ce88();
            }
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 6) =
                0x20 -
                (*(s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x34) << 0xf) / 0x1e >> 4 << 2)) << 6) /
                    0x1000;
        } else if (v6 == 0x19) {
            func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x24)), 0);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 6) = 0xe0;
        } else if (v6 == 0x1e) {
            *(s32 *) ((u8 *) v1 + 0x2c) = 0;
            *(s32 *) ((u8 *) v1 + 0x34) = 0;
            *(s32 *) ((u8 *) v1 + 0x30) = 0;
            func_0206de68(0xc0, 0x60, -2, -1);
        }
    }
    if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 4) {
        if (func_02038374() == 2 && *(s32 *) ((u8 *) v1 + 0x30) < 2) {
            v4 = 1;
        }
    } else if ((func_02038374() == 2 && *(s32 *) ((u8 *) v1 + 0x30) < 2) || *(s32 *) ((u8 *) v1 + 0x38) == 5) {
        v4 = 1;
    }
    if (v4 != 1) {
        return;
    }
    *(s32 *) ((u8 *) v1 + 0x34) = 0;
    if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c))) == 0) {
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0x28) + 8) = 0;
    }
    if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20))) == 0) {
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 0x28) + 8) = 0;
    }
    func_02038384(0);
    *(s32 *) ((u8 *) v1) = (s32) func_020564bc;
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
        data_02111698 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 16 bytes smaller (0x180 vs 0x190); 46 words differ (first +0x54)
void func_0205632c(void) {
    struct Unk0205632cY *v1;
    s32 v2;
    struct Unk021139dc *v3;
    s32 v4;
    struct Unk021139dc *v5;
    s32 v6;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, data_02111704, 0xd, -1, 0);
    v1->mUnk_20 = func_0202b024(1, data_02111704, 0xe, -1, 0);
    v2 = v1->mUnk_28 << 0x10;
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    v4 = ((u16) (v3->mUnk_00 >> 0x10 >> 0xd) + 0x10) * ((s16 *) data_0207c53c)[(u16) (v2 / 5) >> 4 << 1];
    v1->mUnk_1c->mUnk_06 = v4 / 0x1000 + 0x80;
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    v6 = ((u16) (v5->mUnk_00 >> 0x10 >> 0xd) + 8) * ((s16 *) data_0207c53c)[((u16) (v2 / 5) >> 4 << 1) + 1];
    v1->mUnk_1c->mUnk_08 = v6 / 0x1000 + 0x60;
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

// non-matching: size: 4 bytes smaller (0xc4 vs 0xc8); 18 words differ (first +0x2c)
void func_02056210(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_021115c4 = 0;
    if (v2->mUnk_16 != 4) {
        data_021115c0 = v2->mUnk_14;
    } else {
        v2->mUnk_30.mUnk_01 = 3;
        data_021115c0 = 1;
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
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_021115c4;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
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
    struct Unk02056130Y b4;

    b4.mUnk_00 = data_02083c6c.mUnk_00;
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
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02083c88.mUnk_00;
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
    v1->mUnk_00[0].mUnk_00 = (s32(*)()) func_02055e20;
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
