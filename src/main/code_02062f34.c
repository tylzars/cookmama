#include "main/code_02062f34.h"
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
#include "main/code_02062284.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02063b84(void) {
    struct Unk02063b84Y *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24 * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v2 / 0x20;
    if (v1->mUnk_24 != 0x20) {
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

// non-matching: regs, order: 3 words differ (first +0x10)
void func_020639b0(void) {
    struct Unk020639b0W *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_68;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x68) {
            return;
        }
        if (v4 > 0x98) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x90) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_68 = 1;
        v1->mUnk_6e = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 > v1->mUnk_6e) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x68 && v7 <= 0x98) {
            if (v6 <= 0x68) {
                func_0202ec14(0x21);
                v1->mUnk_58->mUnk_1a = 0;
                func_0202c03c(v1->mUnk_54, 2);
                v1->mUnk_68 = 2;
            }
            v1->mUnk_6e = v3->mUnk_02;
            return;
        }
        v1->mUnk_68 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    v8 = 0;
    v1->mUnk_68 = v8;
    v1->mUnk_30->mUnk_10 = 1;
    if (data_02112990 != 2) {
        v1->mUnk_64 = 5;
        do {
            v1->mUnk_34[v8] = func_0202f564((s32(*)()) func_020638bc, 0x10);
            v1->mUnk_34[v8]->mUnk_20 = (struct Unk0206c5e8W *) v8;
            v8++;
        } while (v8 < 8);
        return;
    }
    v1->mUnk_64 = 6;
}

void func_020638bc(void) {
    struct Unk020638bcY *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112994, 0, 1, 0);
    v2 = (u16) ((v1->mUnk_20 << 0x10) / 0x10 + 0x8800) >> 4 << 1;
    v1->mUnk_1c->mUnk_06 = (s16) ((s16 *) data_0207c53c)[v2 + 1] * 0x30 / 0x1000 + 0x80;
    v3 = 5;
    v1->mUnk_1c->mUnk_08 = (s16) ((s16 *) data_0207c53c)[v2] * 0x30 / 0x1000 + 0x80;
    v1->mUnk_1c->mUnk_0a = v3;
    v3 = v1->mUnk_20 == 0 ? 0x1f : 0;
    v1->mUnk_1c->mUnk_1a = v3;
    v1->mUnk_14 = (s32(*)()) func_020638a0;
    v1->mUnk_00 = (s32(*)()) func_020638b0;
}

void func_020638b0(void) {
    func_0202f368();
}

void func_020638a0(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

void func_020637b4(void) {
    struct Unk020637b4X *v1;
    struct Unk020637b4Y *v2;
    struct Unk020637b4Y *v3;
    u32 v4;

    v1 = func_0202f368();
    if (func_0202ac30(v1->mUnk_34[v1->mUnk_68]->mUnk_1c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    func_0202bda4(v1->mUnk_34[v1->mUnk_68]->mUnk_1c);
    v2 = v1->mUnk_34[v1->mUnk_68];
    func_0202c03c(v2->mUnk_1c, v2->mUnk_20 + 0xa);
    v1->mUnk_34[v1->mUnk_68]->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_34[v1->mUnk_68]->mUnk_1c->mUnk_08 = 0x80;
    v3 = v1->mUnk_34[v1->mUnk_68];
    v3->mUnk_1c->mUnk_0a = 0x12 - v3->mUnk_20;
    v1->mUnk_68 = v1->mUnk_68 + 1;
    v4 = v1->mUnk_68;
    if (v4 < 8) {
        v1->mUnk_34[v4]->mUnk_1c->mUnk_1a = 0x1f;
    } else {
        v1->mUnk_68 = 0;
        v1->mUnk_64 = 6;
    }
}

// non-matching: size: 12 bytes larger (0x164 vs 0x158); 18 words differ (first +0x74)
void func_0206365c(void) {
    struct Unk0206365cT *v1;
    s32 v2;
    s32 v3;
    struct Unk0206365cY *v4;
    struct Unk0206365cZ *v5;
    s32 v6;
    struct Unk0206365cV *v7;

    v1 = func_0202f368();
    v1->mUnk_70 = v1->mUnk_70 + 1;
    if (v1->mUnk_68 == 0) {
        if (v1->mUnk_70 == 0x1e) {
            v1->mUnk_70 = 0;
            v1->mUnk_68 = 1;
        }
        return;
    }
    v2 = v1->mUnk_70 * 0xc0;
    v1->mUnk_54->mUnk_06 = 0x80 - v2 / 0x20;
    if (data_02112990 != 2) {
        v3 = 0;
        do {
            v4 = *(struct Unk0206365cY **) ((u8 *) v1 + (v3 << 2) + 0x34);
            v3++;
            v5 = v4->mUnk_1c;
            v5->mUnk_06 = v5->mUnk_06 - 6;
        } while (v3 < 8);
    }
    if (v1->mUnk_70 != 0x20) {
        return;
    }
    func_0206ce88();
    v1->mUnk_70 = 0;
    v1->mUnk_68 = 0;
    func_0202c03c(v1->mUnk_54, 0);
    v1->mUnk_54->mUnk_06 = 0x80;
    v6 = 0;
    v1->mUnk_54->mUnk_1a = v6;
    if (data_02112990 != 2) {
        do {
            v7 = &v1->mUnk_00[v6];
            v6++;
            (*(struct Unk0206365cW **) ((u8 *) v7 + 0x34))->mUnk_1c->mUnk_1a = 0;
            (*(struct Unk0206365cW **) ((u8 *) v7 + 0x34))->mUnk_10 = 1;
        } while (v6 < 8);
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    if (v1->mUnk_60 < 5 || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_64 = 0;
        return;
    }
    v1->mUnk_64 = 7;
}

void func_02063650(void) {
    func_0202f368();
}

void func_020635a8(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02112780 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
    }
    func_020634c8();
    func_0206343c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0206335c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206356c;
    v1->mUnk_14 = (s32(*)()) func_02063550;
    func_0202c1a0(1);
}

void func_0206356c(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112780;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112780 = 0;
    }
}

void func_02063550(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02063408();
}

s32 func_020634c8(void) {
    s32 v1;
    struct Unk020634c8Y b4;

    b4.mUnk_00 = data_020843d4.mUnk_00;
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

// non-matching: size, frame: 24 bytes larger (0xa4 vs 0x8c); 24 words differ (first +0x0)
void func_0206343c(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020843f0.mUnk_00;
    }
    func_0202e0b8(&b0, &data_02112784);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_021127ec);
    func_0202e0b8((struct Unk020226d0 *) b80, (struct Unk020d34c4 *) (&data_02112854));
    func_0202e0b8((struct Unk020226d0 *) b120, &data_021128bc);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) data_02112924);
}

void func_02063408(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112784;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

// non-matching: size: 4 bytes smaller (0xa8 vs 0xac); 21 words differ (first +0x1c)
void func_0206335c(void) {
    void *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    u8 b0[20];

    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = (s32) b0;
    *(struct Unk0206335cZ *) ((u8 *) v3) = *(struct Unk0206335cZ *) ((u8 *) data_020843c0);
    *(s32 *) ((u8 *) v3) = *(s32 *) ((u8 *) data_020843c0);
    func_02019b4c((u8 *) ((s32) data_02112924));
    func_0202f564((s32(*)())((s32) func_02038288), 0x15);
    func_02038394(0x4b0);
    if (*(s16 *) ((u8 *) v2 + 0x16) != 4) {
        *(s32 *) ((u8 *) &data_0211277c) = 0x28;
    } else {
        *(s32 *) ((u8 *) &data_0211277c) = *(s32 *) ((u8 *) b0 + (*(u8 *) ((u8 *) v2 + 0x30) << 2));
    }
    func_0206d550(0x24, 4);
    func_0206313c();
    *(s32 *) ((u8 *) v1) = (s32) func_020630f8;
}

// non-matching: size, frame: 4 bytes larger (0x224 vs 0x220); 58 words differ (first +0x4)
void func_0206313c(void) {
    void *v1;
    void *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_02112784, 0, -1, 0);
    *(u16 *) ((u8 *) v2 + 6) = 0xb8;
    *(u16 *) ((u8 *) v2 + 8) = 0x60;
    *(u16 *) ((u8 *) v2 + 0xa) = 0x32;
    *(s32 *) ((u8 *) v1 + 0x1c) = (s32) func_0202b024(1, data_021127ec, 3, -1, 0);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = 0x40;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = 0x60;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0xa) = 0x2d;
    *(s32 *) ((u8 *) v1 + 0x20) = (s32) func_0202b024(1, data_021127ec, 2, -1, 0);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 6) = 0x40;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 8) = 0x60;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 0xa) = 0x2d;
    *(s32 *) ((u8 *) v1 + 0x24) = (s32) func_0202b024(1, &data_021128bc, 3, -1, 0);
    v3 = 0x44;
    v4 = 0x58;
    v5 = 0;
    v6 = 6;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 6) = v3;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 8) = v4;
    v7 = 0x29;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 0xa) = 0x28;
    v8 = 0;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24) + 0x1a) = v5;
    v9 = -0x20;
    v10 = 0x18;
    v11 = -1;
    do {
        *(s32 *) ((u8 *) v1 + (v5 + 3 << 2) + 0x1c) = (s32) func_0202b024(1, &data_021128bc, v6, v11, 0x80);
        v12 = v5 + 7;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v5 + 3 << 2) + 0x1c) + 6) = v3;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v5 + 3 << 2) + 0x1c) + 8) = v4;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v5 + 3 << 2) + 0x1c) + 0xa) = 0x23;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v5 + 3 << 2) + 0x1c) + 0x1a) = 0;
        v13 = (s32) func_0202b024(1, &data_021128bc, 0, v11, 0x80);
        *(s32 *) ((u8 *) v1 + (v12 << 2) + 0x1c) = v13;
        v13 = (v5 & 1) != 0 ? 0x18 : -0x20;
        v5++;
        v6 += 7;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v12 << 2) + 0x1c) + 6) = v13 + 0xc0;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v12 << 2) + 0x1c) + 8) = v7;
        v7 += 0x24;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + (v12 << 2) + 0x1c) + 0xa) = 0x23;
    } while (v5 < 4);
}

void func_020630f8(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0x88, 0x60, 0, 4);
    *v1 = (s32(*)()) func_02063010;
}

void func_02063010(void) {
    struct Unk02063010X *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    data_020bd2c8[v1->mUnk_68]();
    for (v2 = 0; v2 < 4; v2++) {
        v3 = v2 + 7;
        if (v1->mUnk_1c[v3]->mUnk_1a != 0) {
            func_02062348(v3);
        }
    }
    if (v1->mUnk_24->mUnk_1a != 0) {
        func_02062348(2);
    }
    v4 = v1->mUnk_68;
    if (v4 == 2) {
        return;
    }
    if (v4 == 3) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_60 + v1->mUnk_64 != 4) {
        if (func_020197fc()->mUnk_16 != 4) {
            return;
        }
        if (v1->mUnk_64 == 0) {
            return;
        }
    }
    v1->mUnk_6c = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02062f34;
}

void func_02062f34(void) {
    struct Unk02062f34Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_6c == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_60 == 4) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_60;
            if (v3 == 4) {
                func_02019818(0);
            } else if (v3 == 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_6c = v1->mUnk_6c + 1;
    if (func_02019808() == 3) {
        data_02112780 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}
