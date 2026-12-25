#include "main/code_02047844.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02046bdc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 8 bytes smaller (0x240 vs 0x248); 68 words differ (first +0x28)
void func_020481f0(void) {
    struct Unk020481f0Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 *v6;
    struct Unk0206dd7c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    struct Unk021139dc *v18;
    s32 *v19;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = v1->mUnk_24;
    if ((v4 & 1) == 0) {
        v5 = 0;
        v6 = &v1->mUnk_24;
        do {
            v7 = ((struct Unk0206dd7c **) data_0210f608)[v5 + 0x2b];
            v8 = v2->mUnk_00;
            v9 = v7->mUnk_06;
            if (v9 - 0xe <= v8 && v8 <= v9 + 0xe) {
                v10 = v7->mUnk_08;
                v11 = v2->mUnk_02;
                if (v10 - 0x10 <= v11 && v11 <= v10 + 0x10 && v3->mUnk_04 == 1 && v1->mUnk_34[v5] == 2) {
                    v1->mUnk_70 = v11;
                    v1->mUnk_50 = v5;
                    *v6 = *v6 | 1;
                }
            }
            v5++;
        } while (v5 < 0xe);
        return;
    }
    if (v2->mUnk_04 == 1) {
        v12 = v2->mUnk_00;
        v13 = ((struct Unk0206dd7c **) data_0210f608)[v1->mUnk_50 + 0x2b]->mUnk_06;
        if (v12 >= v13 - 0x14 && v13 + 0x14 >= v12) {
            if ((v4 & 2) == 0) {
                v14 = v1->mUnk_70 - 1;
                v15 = v2->mUnk_02;
                if (v15 < v14) {
                    v1->mUnk_24 = v4 | 2;
                    v1->mUnk_70 = v2->mUnk_02;
                }
            }
            if ((v1->mUnk_24 & 2) == 0) {
                return;
            }
            v16 = v1->mUnk_70 + 1;
            v17 = v2->mUnk_02;
            if (v17 <= v16) {
                return;
            }
            func_0202ec14(0x1a);
            v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
            v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
            v1->mUnk_34[v1->mUnk_50] = 4;
            func_0202b1a0(&((struct Unk0206dd7c **) data_0210f608)[v1->mUnk_50 + 0xf]);
            func_0202b1a0(&((struct Unk0206dd7c **) data_0210f608)[v1->mUnk_50 + 1]);
            v18 = func_0206eab8();
            v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
            func_0202bfe4((struct Unk0210bc6c *) ((struct Unk0206dd7c **) data_0210f608)[v1->mUnk_50 + 0x1d],
                          (u16) (v18->mUnk_00 >> 0x10 >> 0xf) + 1);
            func_0206ce88();
            v1->mUnk_52 = v1->mUnk_52 + 1;
            return;
        }
    }
    v19 = &v1->mUnk_24;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    if ((v1->mUnk_24 & 2) != 0) {
        *v19 = *v19 & 0xfffd;
    }
}

// non-matching: size, frame: 8 bytes larger (0x64 vs 0x5c); 16 words differ (first +0x0)
void func_02048194(void) {
    s32 v1;
    struct Unk02048194Z *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = 0;
    v2 = func_0202f368();
    v3 = 0;
    do {
        v4 = v2->mUnk_34[v3];
        v3++;
        if (v4 == 4) {
            v1++;
        }
    } while (v3 < 0xe);
    v5 = v1 >= 0xe ? 0 : v1 >= 7 ? 1 : 2;
    func_0203773c(v5);
    v2->mUnk_00 = (s32(*)()) func_02048160;
}

void func_02048160(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02048044(void) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;

    func_0202f368();
    for (v1 = 0; v1 < 6; v1++) {
        v2 = v1 + 0x3a;
        if (func_0202bdf4((struct Unk0210bc6c *) ((s32 *) data_0210f608)[v2]) != 0) {
            v3 = func_0206eab8();
            v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
            if ((u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x1e) >> 0x10) == 0) {
                func_0202bfe4((struct Unk0210bc6c *) ((s32 *) data_0210f608)[v2], 1);
                v4 = func_0206eab8();
                v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
                v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0xa0) >> 0x10;
                v6 = func_0206eab8();
                v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210f608)[v2], (s16) (v5 + 0x30),
                              (s16) ((u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
            }
        }
    }
}

void func_02047fa0(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    func_02047ef8();
    func_02047e58();
    v2 = func_020197fc();
    data_0210f354 = v2;
    v2->mUnk_30.mUnk_01 = 5;
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02047dd4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02047f64;
    func_0202c1a0(1);
}

void func_02047f64(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x10; v1++) {
        ((s32 *) &data_0210f358)[v1] = 0;
    }
    func_02047e24();
}

s32 func_02047ef8(void) {
    s32 v1;
    struct Unk02047ef8Y b0;

    b0.mUnk_00 = data_02082fd0.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b0, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xb8 vs 0xa0); 25 words differ (first +0x0)
void func_02047e58(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];
    u8 b200[40];

    v1 = &b0;
    for (v2 = 0xf; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082fec.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210f398);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_0210f400);
    func_0202e0b8((struct Unk020226d0 *) b80, (struct Unk020d34c4 *) data_0210f468);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0210f4d0);
    func_0202e0b8((struct Unk020226d0 *) b160, &data_0210f538);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_0210f5a0);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02047e24(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210f398;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_02047dd4(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x7d0);
    func_02047d1c();
    func_02047aac();
    func_0206d550(0x3d, 3);
    *v1 = (s32(*)()) func_02047da4;
}

void func_02047da4(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02047904;
}

struct Unk0210bc6c *func_02047d1c(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;

    func_02019b4c(data_0210f5a0);
    for (v1 = 0; v1 < 3; v1++) {
        v2 = v1 + 0xd;
        ((s32 *) &data_0210f358)[v2] = (s32) func_0202b024(4, &data_0210f4d0, 0, -1, 0);
        v3 = func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210f358)[v2], -0x32, 0xb0, 1);
    }
    return v3;
}

// non-matching: size, frame: 4 bytes smaller (0x26c vs 0x270); 48 words differ (first +0x8)
void func_02047aac(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk021139dc *v10;
    u16 v11;
    struct Unk021139dc *v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;

    v1 = func_0202b024(1, (void *) ((s32) &data_0210f398), 0, -1, 0);
    *(s32 *) ((u8 *) &data_0210f358) = (s32) v1;
    func_0202b014(v1, 0x78, 0x78, 0xa);
    v2 = 0;
    v3 = func_0202b024(1, (void *) ((s32) &data_0210f398), 2, -1, v2);
    *(s32 *) ((u8 *) &data_0210f358 + 4) = (s32) v3;
    func_0202b014(v3, 0xf0, 0x78, 5);
    v4 = func_0202b024(1, (void *) ((s32) data_0210f400), 0, -1, 0);
    *(s32 *) ((u8 *) &data_0210f358 + 8) = (s32) v4;
    func_0202b014(v4, -0x32, 0x78, 9);
    v5 = 0xb;
    v6 = 7;
    v7 = 0;
    v8 = 0xc;
    do {
        v9 = v2 + 3;
        *(s32 *) ((u8 *) &data_0210f358 + (v9 << 2)) = (s32) func_0202b024(1, (void *) ((s32) data_0210f400), 6, -1, 0);
        v10 = func_0206eab8();
        *(s32 *) ((u8 *) v10) = *(s32 *) ((u8 *) v10 + 4) * *(s32 *) ((u8 *) v10) + *(s32 *) ((u8 *) v10 + 8);
        v11 = (u32) (((u32) * (s32 *) ((u8 *) v10) >> 0x10) * 0x28) >> 0x10;
        v12 = func_0206eab8();
        *(s32 *) ((u8 *) v12) = *(s32 *) ((u8 *) v12 + 4) * *(s32 *) ((u8 *) v12) + *(s32 *) ((u8 *) v12 + 8);
        func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + (v9 << 2))), (s16) (v11 + 0x6e),
                      (s16) ((u16) ((u32) (((u32) * (s32 *) ((u8 *) v12) >> 0x10) * 0x28) >> 0x10) + 0x1e), v5);
        v13 = v2 + 6;
        *(s32 *) ((u8 *) &data_0210f358 + (v13 << 2)) =
            (s32) func_0202b024(1, (void *) ((s32) data_0210f400), v6, -1, v7);
        v14 = *(s32 *) ((u8 *) &data_0210f358 + (v9 << 2));
        func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + (v13 << 2))), *(s16 *) ((u8 *) v14 + 6),
                      *(s16 *) ((u8 *) v14 + 8), v8);
        v2++;
    } while (v2 < 3);
    v15 = func_0202b024(1, (void *) ((s32) data_0210f400), 9, -1, 0);
    *(s32 *) ((u8 *) &data_0210f358 + 0x24) = (s32) v15;
    func_0202b014(v15, -0x32, 0x32, 8);
    v16 = func_0202b024(1, (void *) ((s32) data_0210f400), 9, -1, 0);
    *(s32 *) ((u8 *) &data_0210f358 + 0x28) = (s32) v16;
    func_0202b014(v16, -0x32, 0x32, 3);
    v17 = func_0202b024(1, (void *) ((s32) data_0210f468), 0, -1, 0);
    *(s32 *) ((u8 *) &data_0210f358 + 0x30) = (s32) v17;
    func_0202b014(v17, 0x82, 0x32, 0xd);
}

// non-matching: order: 3 words differ (first +0x130)
void func_02047904(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x28);
    if (v2 < 0x14) {
        v7 = *(s32 *) ((u8 *) &data_0210f358 + 4);
        *(u16 *) ((u8 *) v7 + 6) = *(s16 *) ((u8 *) v7 + 6) - 5;
        v8 = *(s32 *) ((u8 *) &data_0210f358 + 4);
        *(u16 *) ((u8 *) v8 + 8) = *(s16 *) ((u8 *) v8 + 8) - 3;
    } else if (v2 == 0x14) {
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + 4)), 0);
    } else if (v2 >= 0x34) {
        if (v2 < 0x44) {
            if (v2 == 0x34 && *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f354) + 0x16) != 4) {
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + (*(s16 *) ((u8 *) v1 + 0x34) + 3 << 2)) + 6) = -0x32;
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + (*(s16 *) ((u8 *) v1 + 0x34) + 6 << 2)) + 6) = -0x32;
            }
            v6 = *(s32 *) ((u8 *) &data_0210f358 + 4);
            *(u16 *) ((u8 *) v6 + 8) = *(s16 *) ((u8 *) v6 + 8) + 4;
        } else if (v2 == 0x44) {
            func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + 8)), 0x78, 0x78, 9);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + 4) + 6) = 0x78;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + 4) + 8) = 0x78;
        } else if (v2 >= 0x44) {
            if (v2 < 0x58) {
                v3 = *(s32 *) ((u8 *) &data_0210f358 + 4);
                *(u16 *) ((u8 *) v3 + 6) = *(s16 *) ((u8 *) v3 + 6) + 6;
            } else {
                v4 = 0;
                v5 = 0x10;
                do {
                    func_0206d8e0(v4, (void *) ((s32) data_0210f400), 0xf0, v5, v4 + 0xd);
                    v4++;
                    v5 += 0x20;
                } while (v4 < 3);
                *(s32 *) ((u8 *) v1 + 0x28) = 0;
                *(s32 *) ((u8 *) v1) = (s32) func_02047844;
                return;
            }
        }
    }
    (*(s32 *) ((u8 *) v1 + 0x28))++;
}

void func_02047844(void) {
    s32 (**v1)();
    s32 v3;
    s32 v2;

    v1 = func_0202f368();
    func_0206e770();
    if (func_02038374() == 2) {
        func_020470e0();
        return;
    }
    v2 = func_0206d7c8();
    for (v3 = 0; v3 < 3; v3++) {
        if (v2 == v3) {
            func_0202c03c(data_0210f358.mUnk_24, v3 + 9);
            func_0202b014(data_0210f358.mUnk_24, 0x78, 0, 8);
            for (v3 = 0; v3 < 3; v3++) {
                func_0206d788(v3);
            }
            func_0202ec14(0x19);
            *v1 = (s32(*)()) func_02047768;
        }
    }
}
