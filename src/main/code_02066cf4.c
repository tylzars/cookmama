#include "main/code_02066cf4.h"
#include "code_020015b0.h"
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
#include "main/code_02037b8c.h"
#include "main/code_02055e74.h"
#include "main/code_02056b40.h"
#include "main/code_02066014.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_020678d8(void) {
    struct Unk020678d8Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, data_02112f60, 0, 1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x48;
    v1->mUnk_1c->mUnk_0a = 0x14;
    v1->mUnk_1c->mUnk_1a = 0x10;
}

void func_02067848(void) {
    struct Unk02067848Y *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_24 == 0) {
        if (v1->mUnk_28 == 0x1e) {
            v1->mUnk_28 = 0;
            v1->mUnk_24 = 1;
        }
        return;
    }
    v2 = v1->mUnk_28;
    v1->mUnk_1c->mUnk_1a = 0x10 - (v2 << 4) / 0x1e;
    if (v1->mUnk_28 != 0x1e) {
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_020677a0(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02112d48 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0x14;
    }
    func_020676c0();
    func_0206763c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02067560, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02067764;
    v1->mUnk_14 = (s32(*)()) func_02067748;
    func_0202c1a0(1);
}

void func_02067764(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112d48;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112d48 = 0;
    }
}

void func_02067748(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02067608();
}

s32 func_020676c0(void) {
    s32 v1;
    struct Unk020676c0Y b4;

    b4.mUnk_00 = data_02084600.mUnk_00;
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

// non-matching: size, frame: 12 bytes larger (0x90 vs 0x84); 19 words differ (first +0x8)
void func_0206763c(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk0206763cZ *) ((u8 *) v1) = *(struct Unk0206763cZ *) ((u8 *) data_0208461c);
    }
    *(struct Unk0206763cY *) ((u8 *) v1) = *(struct Unk0206763cY *) ((u8 *) data_0208461c);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02112d4c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02112db4));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_02112e1c));
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02112e84));
}

void func_02067608(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112d4c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02067560(void) {
    s32 (**v1)();
    s32 v2;
    struct Unk02056c6cZ *v3;

    v1 = func_0202f368();
    func_02019b4c(data_02112e84);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x708);
    }
    func_0206d550(0x30, 0xa);
    func_02067480();
    for (v2 = 0; v2 < 0xa; v2++) {
        v3 = (struct Unk02056c6cZ *) func_0202f564((s32(*)()) func_02066e98, 0x11);
        v3->mUnk_24 = v1;
        v3->mUnk_28 = v2;
    }
    *v1 = (s32(*)()) func_02067444;
}

void func_02067480(void) {
    struct Unk02057754Y *v1;
    struct Unk020552c0Z *v2;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112d4c, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x40;
    v1->mUnk_1c->mUnk_08 = 0x68;
    v1->mUnk_1c->mUnk_0a = 0x1e;
    v1->mUnk_20 = func_0202b024(1, data_02112db4, 3, -1, 2);
    v1->mUnk_20->mUnk_06 = 0x40;
    v1->mUnk_20->mUnk_08 = 0x62;
    v1->mUnk_20->mUnk_0a = 0x17;
    v1->mUnk_20->mUnk_1a = 0;
    v2 = func_0202b024(1, data_02112e1c, 0, -1, 0);
    v2->mUnk_06 = 0xb8;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x28;
}

void func_02067444(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206dd6c(0xb8, 0x60);
    *v1 = (s32(*)()) func_020673d8;
}

void func_020673d8(void) {
    struct Unk020673d8Z *v1;

    v1 = func_0202f368();
    data_020bd994[v1->mUnk_24]();
    if (func_02038374() != 2 || v1->mUnk_24 != 0) {
        if (func_020197fc()->mUnk_16 == 4) {
            return;
        }
        if (v1->mUnk_38 != 0xa) {
            return;
        }
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0206732c;
}

void func_0206732c(void) {
    struct Unk0206732cZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_3c == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_38;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_38;
            if (v3 == 0xa) {
                func_02019818(0);
            } else if (v3 >= 8) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    if (func_02019808() == 3) {
        data_02112d48 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: size, frame: 24 bytes larger (0x210 vs 0x1f8); 35 words differ (first +0x0)
void func_02067134(void) {
    struct Unk02067134Y *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = func_0202f368();
    if (v1->mUnk_28 == 0) {
        return;
    }
    v2 = func_0206e770();
    if (v2->mUnk_04 == 1) {
        v3 = 0x68 - v2->mUnk_02;
        v4 = 0x40 - v2->mUnk_00;
        if (v4 * v4 + v3 * v3 <= 0x1000) {
            func_0206dc78(2);
            v5 = v1->mUnk_30;
            v6 = FX_Atan2Idx(v3, v4);
            if (v5 != 0) {
                v7 = v6 - v5;
                if (v7 > 0x8000) {
                    func_0202ec14(0x1e);
                    v1->mUnk_2c = v1->mUnk_2c + (v7 - 0x10000);
                } else if (v7 >= -0x8000) {
                    v1->mUnk_2c = v1->mUnk_2c + v7;
                } else {
                    func_0202ec14(0x1e);
                    v1->mUnk_2c = v1->mUnk_2c + (v7 + 0x10000);
                }
            }
            v8 = v1->mUnk_2c;
            if (v8 < 0) {
                v8 = -v8;
            }
            if (v8 > 0xe000) {
                v1->mUnk_2c = 0;
                v1->mUnk_30 = v1->mUnk_2c;
                v1->mUnk_20->mUnk_06 = 0x40;
                v1->mUnk_20->mUnk_08 = 0x62;
                v1->mUnk_20->mUnk_10 = 0;
                v9 = v1->mUnk_20;
                func_0202c03c(v9, v9->mUnk_18 + 1);
                v1->mUnk_34 = v1->mUnk_34 + 1;
                if (v1->mUnk_34 == 3) {
                    v1->mUnk_34 = 0;
                    v1->mUnk_24 = 1;
                }
                return;
            }
            v1->mUnk_30 = v6;
            v10 = v1->mUnk_2c;
            if (v10 < 0) {
                v10 += 0x1001b;
            }
            v1->mUnk_20->mUnk_06 = (s16) ((s16 *) data_0207c53c)[v10 >> 4 << 1] * 6 / 0x1000 + 0x40;
            v1->mUnk_20->mUnk_08 = -((s16 *) data_0207c53c)[(v10 >> 4 << 1) + 1] * 6 / 0x1000 + 0x68;
            if (v10 < 0) {
                v10 += 0x1001b;
            }
            v1->mUnk_20->mUnk_10 = v10;
            return;
        }
        v1->mUnk_30 = 0;
        return;
    }
    func_0206dc78(-1);
    v1->mUnk_30 = 0;
}

void func_02066ff8(void) {
    struct Unk02066ff8X *v1;
    s32 v2;
    s32 v3;
    struct Unk02066ff8Z *v4;
    s32 v5;

    v1 = func_0202f368();
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_3c;
    if (v2 < 0x14) {
        return;
    }
    v3 = v2 - 0x14;
    if (v3 <= 0x3c) {
        if (v3 == 0x1e) {
            func_0206ce88();
            v1->mUnk_20->mUnk_06 = 0x40;
            v1->mUnk_20->mUnk_08 = 0x62;
            v1->mUnk_20->mUnk_1a = 0;
            func_0202c03c(v1->mUnk_20, 3);
        }
        v4 = v1->mUnk_1c;
        v5 = (v4->mUnk_14 + 8) * ((struct Unk02066ff8W *) data_0207c53c)[(v3 << 0xf) / 0x3c >> 4].mUnk_00;
        v4->mUnk_06 = 0x40 - v5 / 0x1000;
        v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
        return;
    }
    v1->mUnk_38 = v1->mUnk_38 + 1;
    v1->mUnk_24 = 0;
    v1->mUnk_3c = v1->mUnk_24;
    v1->mUnk_28 = v1->mUnk_3c;
    if (func_020197fc()->mUnk_16 != 4 && v1->mUnk_38 >= 0xa) {
        return;
    }
    func_0206dd6c(0xb8, 0x60);
}

// non-matching: size: 8 bytes smaller (0x158 vs 0x160); 17 words differ (first +0x54)
void func_02066e98(void) {
    struct Unk0205632cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk021139dc *v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, data_02112db4, 0, -1, 0);
    v1->mUnk_20 = func_0202b024(1, data_02112db4, 1, -1, 0);
    v2 = v1->mUnk_28;
    if (v2 == 0) {
        v3 = 0;
        v4 = 0;
        v5 = 0x14;
    } else {
        v3 = v2 - 1;
        v5 = 9;
        v6 = func_0206eab8();
        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
        v4 = (u16) (v6->mUnk_00 >> 0x10 >> 0xd) + 0x10;
    }
    v7 = v4 * ((s16 *) data_0207c53c)[(u16) ((v3 << 0x10) / v5) >> 4 << 1];
    v1->mUnk_1c->mUnk_06 = v7 / 0x1000 + 0xb8;
    v8 = v4 * ((s16 *) data_0207c53c)[((u16) ((v3 << 0x10) / v5) >> 4 << 1) + 1];
    v1->mUnk_1c->mUnk_08 = v8 / 0x1000 + 0x60;
    v1->mUnk_1c->mUnk_0a = 0x17;
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x18;
    v1->mUnk_00 = (s32(*)()) func_02066dec;
}

void func_02066dec(void) {
    struct Unk02066decV *v1;

    v1 = func_0202f368();
    if (func_02038374() == 0) {
        return;
    }
    if (v1->mUnk_24->mUnk_28 != 0) {
        return;
    }
    if (func_0202ac30(v1->mUnk_1c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_24->mUnk_28 = v1->mUnk_28 + 1;
    func_0206de68(0x40, 0x68, 4, -1);
    v1->mUnk_24->mUnk_20->mUnk_1a = 0x1f;
    if (func_020197fc()->mUnk_16 == 4) {
        return;
    }
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20->mUnk_1a = 0;
    v1->mUnk_00 = (s32(*)()) func_02066de0;
}

void func_02066de0(void) {
    func_0202f368();
}

void func_02066d4c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02112c0c = 0;
    func_02066c6c();
    func_02066c00();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02066b78, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02066d10;
    v1->mUnk_14 = (s32(*)()) func_02066cf4;
    func_0202c1a0(1);
}

void func_02066d10(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112c0c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112c0c = 0;
    }
}

void func_02066cf4(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02066bcc();
}
