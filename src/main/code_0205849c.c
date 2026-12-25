#include "main/code_0205849c.h"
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
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02059084(void) {
    struct Unk02059084Y *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    if (v2 == 0x20) {
        return;
    }
    v1->mUnk_2c = v2 + 1;
    v3 = v1->mUnk_2c * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x20;
}

void func_02058ff0(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02111914 = 0;
    func_02058f10();
    func_02058e5c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02058d94, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02058fb4;
    v1->mUnk_14 = (s32(*)()) func_02058f98;
    func_0202c1a0(1);
}

void func_02058fb4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111914;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111914 = 0;
    }
}

void func_02058f98(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02058e28();
}

s32 func_02058f10(void) {
    s32 v1;
    struct Unk02058f10Y b4;

    b4.mUnk_00 = data_02083dc0.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 16 bytes larger (0xc4 vs 0xb4); 24 words differ (first +0x8)
void func_02058e5c(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s8 v5;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk02058e5cZ *) ((u8 *) v1) = *(struct Unk02058e5cZ *) ((u8 *) data_02083ddc);
    }
    *(struct Unk02058e5cY *) ((u8 *) v1) = *(struct Unk02058e5cY *) ((u8 *) data_02083ddc);
    v3 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
    v4 = *(s32 *) ((u8 *) b80 + 8);
    if (v3 >= 8) {
        v3 = 0;
    }
    v5 = v3 + 0x30;
    *(u8 *) ((u8 *) v4 + 0x16) = v5;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b80 + 0xc) + 0x16) = v5;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b80 + 0x14) + 0x16) = v5;
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02111918));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02111980));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_021119e8));
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02111a50));
}

void func_02058e28(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111918;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02058d94(void) {
    struct Unk02058d94Z *v1;
    struct Unk021139dc *v2;

    v1 = func_0202f368();
    func_02019b4c(data_02111a50);
    func_0206ce78(v1->mUnk_68, 0xa);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x384);
    func_0206df1c(data_02111980);
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v1->mUnk_84 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 3) >> 0x10);
    func_02058ac0();
    v1->mUnk_00 = (s32(*)()) func_02058a78;
}

// non-matching: size: 12 bytes smaller (0x2c8 vs 0x2d4); 82 words differ (first +0xd4)
void func_02058ac0(void) {
    struct Unk02058ac0X *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    s32 v9;
    struct Unk021139dc *v10;
    s32 v11;
    struct Unk02058ac0Y *v12;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02111918, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_0a = 0x19;
    v1->mUnk_20 = func_0202b024(1, data_02111980, 1, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = 0x50;
    v1->mUnk_20->mUnk_0a = 0xc;
    v1->mUnk_24 = func_0202b024(1, data_02111980, 0, -1, 0);
    v2 = 0;
    v1->mUnk_24->mUnk_06 = 0x80;
    v1->mUnk_24->mUnk_08 = 0x60;
    v1->mUnk_24->mUnk_0a = 0xc;
    v3 = 0;
    v4 = 0x14;
    do {
        v5 = v2 + 3;
        *(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c) = func_0202b024(1, data_021119e8, v3, -1, 1);
        v6 = (s16) ((s16 *) data_0207c53c)[(v2 * 0x10000 + ((u32) (v2 * 0x10000 >> 2) >> 0x1d) >> 7 << 1) + 1] * 0x18;
        (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_06 = v6 / 0x1000 + 0x80;
        v7 = -((s16 *) data_0207c53c)[v2 * 0x10000 + ((u32) (v2 * 0x10000 >> 2) >> 0x1d) >> 7 << 1] * 0x18;
        (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_08 = v7 / 0x1000 + 0x60;
        (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0a = 0xd;
        v8 = func_0206eab8();
        v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
        v9 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
        (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0c = 0x1000 - v9 / 2;
        v10 = func_0206eab8();
        v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
        v11 = (u16) ((u32) ((v10->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
        (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0e = 0x1000 - v11 / 2;
        v12 = &v1->mUnk_00[v2 + 0xb];
        *(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c) = func_0202b024(1, data_021119e8, 1, -1, 1);
        v2++;
        (*(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c))->mUnk_06 =
            (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_06;
        (*(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c))->mUnk_08 =
            (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_08;
        (*(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c))->mUnk_0a = v4;
        (*(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c))->mUnk_0c =
            (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0c;
        (*(struct Unk02058ac0Z **) ((u8 *) v12 + 0x1c))->mUnk_0e =
            (*(struct Unk02058ac0Z **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0e;
    } while (v2 < 8);
}

void func_02058a78(void) {
    struct Unk02058a78Z *v1;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0x80, 0x60, v1->mUnk_84 + 4, -1);
    v1->mUnk_00 = (s32(*)()) func_0205899c;
}

void func_0205899c(void) {
    struct Unk0205899cZ *v1;
    struct Unk021139dc *v2;

    v1 = func_0202f368();
    if (data_020bbd60[v1->mUnk_84]() == 1) {
        v1->mUnk_68 = v1->mUnk_68 + 1;
        if (v1->mUnk_68 >= 0xa) {
            v1->mUnk_6c = 2;
            v1->mUnk_84 = 3;
        } else {
            v2 = func_0206eab8();
            v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
            v1->mUnk_84 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 3) >> 0x10);
            func_0206de68(0x80, 0x60, v1->mUnk_84 + 4, -1);
        }
    }
    if (v1->mUnk_6c == 2) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_68 != 0xa) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205891c;
}

void func_0205891c(void) {
    struct Unk0205891cZ *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_80 == 0) {
        v2 = v1->mUnk_68;
        if (v2 == 0xa) {
            func_02019818(0);
        } else if (v2 >= 8) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_80 = v1->mUnk_80 + 1;
    if (func_02019808() == 3) {
        data_02111914 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: regs, order: 68 words differ (first +0xc)
s32 func_0205849c(void) {
    struct Unk0205849cX *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u16 v6;
    struct Unk0207c53c *v7;
    s32 v8;
    s32 v9;
    u16 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk0205849cZ *v16;
    s32 v17;
    struct Unk0205849cZ *v18;
    s32 v19;
    s32 v20;
    struct Unk021139dc *v21;
    s32 v22;
    struct Unk021139dc *v23;
    s32 v24;
    u16 v25;
    u32 v26;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v1->mUnk_6c;
    if (v3 == 0) {
        if (v2->mUnk_04 == 1 &&
            (u32) (v26 = (u16) (0x10000 - (FX_Atan2Idx(v2->mUnk_02 - 0x60, v2->mUnk_00 - 0x80) + 0x4000))) >= 0x1000 &&
            v26 <= 0x3000) {
            v1->mUnk_6c = 1;
            v1->mUnk_6e = v26;
            func_0206dc78(2);
        }
    } else if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            func_0206dc78(1);
            v1->mUnk_6c = 0;
        } else {
            v25 = 0x10000 - (FX_Atan2Idx(v2->mUnk_02 - 0x60, v2->mUnk_00 - 0x80) + 0x4000);
            if (v25 < v1->mUnk_6e - 0x400) {
                func_0206dc78(1);
                v1->mUnk_6c = 0;
            } else {
                if (v25 >= 0xd000 && v25 <= 0xf000) {
                    v1->mUnk_6c = 2;
                }
                v1->mUnk_6e = v25;
            }
        }
    } else if (v3 == 2) {
        if (v1->mUnk_80 == 0) {
            func_0202ec14(0x1d);
            func_0202bfe4(v1->mUnk_20, 0);
            func_0202bea8(v1->mUnk_20, 0x2000);
        }
        v4 = 0;
        v1->mUnk_80 = v1->mUnk_80 + 1;
        v5 = v1->mUnk_80 << 0x10;
        v6 = v5 / 0x16;
        v7 = data_0207c53c;
        v8 = -v7->mUnk_00[v6 >> 4 << 1] << 4;
        v1->mUnk_20->mUnk_06 = v8 / 0x1000 + 0x80;
        v9 = -v7->mUnk_00[(v6 >> 4 << 1) + 1] << 4;
        v1->mUnk_20->mUnk_08 = v9 / 0x1000 + 0x60;
        do {
            v10 = v4 * 0x10000 + ((u32) (v4 * 0x10000 >> 2) >> 0x1d) >> 3;
            if (func_020197fc()->mUnk_14 == 2) {
                v11 = v4 + 3;
                v12 = v7->mUnk_00[(v10 >> 4 << 1) + 1] << 4;
                v1->mUnk_1c[v11]->mUnk_06 = v12 / 0x1000 + 0x80;
                v13 = -v7->mUnk_00[v10 >> 4 << 1] << 4;
                v1->mUnk_1c[v11]->mUnk_08 = v13 / 0x1000 + 0x60;
            } else {
                v11 = v4 + 3;
                v14 = (0x10 - v1->mUnk_68) * v7->mUnk_00[(v10 >> 4 << 1) + 1];
                v1->mUnk_1c[v11]->mUnk_06 = v14 / 0x1000 + 0x80;
                v15 = (0x10 - v1->mUnk_68) * -v7->mUnk_00[v10 >> 4 << 1];
                v1->mUnk_1c[v11]->mUnk_08 = v15 / 0x1000 + 0x60;
            }
            v16 = v1->mUnk_1c[v11];
            v17 = v7->mUnk_00[((u16) (v6 + v10) >> 4 << 1) + 1] << 3;
            v16->mUnk_06 = v16->mUnk_06 + (v17 + ((u32) (v17 >> 0xb) >> 0x14) << 4 >> 0x10);
            v18 = v1->mUnk_1c[v11];
            v19 = v4 + 0xb;
            v20 = -v7->mUnk_00[(u16) (v6 + v10) >> 4 << 1] << 3;
            v18->mUnk_08 = v18->mUnk_08 + (v20 + ((u32) (v20 >> 0xb) >> 0x14) << 4 >> 0x10);
            v1->mUnk_1c[v19]->mUnk_06 = v1->mUnk_1c[v11]->mUnk_06;
            v1->mUnk_1c[v19]->mUnk_08 = v1->mUnk_1c[v11]->mUnk_08;
            if (v1->mUnk_80 == 0xb) {
                v21 = func_0206eab8();
                v21->mUnk_00 = v21->mUnk_04 * v21->mUnk_00 + v21->mUnk_08;
                v22 = (u16) ((u32) ((v21->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v11]->mUnk_0c = 0x1000 - v22 / 2;
                v23 = func_0206eab8();
                v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
                v24 = (u16) ((u32) ((v23->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v11]->mUnk_0e = 0x1000 - v24 / 2;
                v1->mUnk_1c[v19]->mUnk_0c = v1->mUnk_1c[v11]->mUnk_0c;
                v1->mUnk_1c[v19]->mUnk_0e = v1->mUnk_1c[v11]->mUnk_0e;
            }
            v4++;
        } while (v4 < 8);
        if (v1->mUnk_80 == 0x16) {
            v1->mUnk_6c = 0;
            v1->mUnk_80 = v1->mUnk_6c;
            return 1;
        }
    }
    return 0;
}
