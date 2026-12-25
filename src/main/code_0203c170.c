#include "main/code_0203c170.h"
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
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203b950.h"
#include "main/code_0203d760.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 8 bytes larger (0x230 vs 0x228); 31 words differ (first +0x50)
void func_0203cb6c(void) {
    struct Unk0203cb6cZ *v1;
    struct Unk021139ac *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    struct Unk0210d540 *v8;
    struct Unk0210d7f0 *v9;
    s32 v10;
    s32 v11;
    s32 v12;

    v1 = func_0202f368();
    v2 = func_0206e764();
    v1->mUnk_26 = v1->mUnk_26 + 1;
    if (v1->mUnk_26 <= 0x1e) {
        v3 = 0;
        if (v1->mUnk_2a << 2 > 0) {
            do {
                v4 = data_0210d540.mUnk_00[v3];
                v4->mUnk_06 = v4->mUnk_06 - 1;
                v5 = data_0210d540.mUnk_00[v3];
                v3++;
                v6 = (s16) v1->mUnk_26 * 0x1f;
                v5->mUnk_1a = v6 / 0x1e;
            } while (v3 < v1->mUnk_2a << 2);
        }
    }
    if (v2->mUnk_04 != 1 && v1->mUnk_26 < 0x190) {
        return;
    }
    v7 = 0;
    v1->mUnk_26 = v7;
    if (v1->mUnk_6a >= v1->mUnk_30) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    if ((v1->mUnk_24 & 2) != 0) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    v8 = &data_0210d540;
    do {
        if (v7 < 0xc || v7 >= 0x30) {
            func_0202b1a0((struct Unk0206dd7c **) v8);
        }
        v7++;
        v8++;
    } while (v7 < 0x44);
    v9 = (struct Unk0210d7f0 *) (&data_0210d7f0);
    v10 = 0;
    do {
        func_0202b014(data_0210d540.mUnk_00[v10 + 0xc], (s16) (v10 / 6 * 0x16 + 0xdc), (s16) (v10 % 6 * 0x14 + 0x28),
                      2);
        v9->mUnk_06 = v10;
        v11 = v10 << 1;
        v10++;
        *(u16 *) ((u8 *) data_0210d51c + v11) = 1;
        v9++;
    } while (v10 < 0xc);
    for (v12 = 0xc; v12 < 0x24; v12++) {
        func_0202b014(data_0210d540.mUnk_00[v12 + 0xc], (s16) (v12 / 6 * 0x16 + 0xdc), -0x14, 2);
    }
    func_0203830c(0);
    v1->mUnk_00 = (s32(*)()) func_0203da40;
}

void func_0203cae8(void) {
    struct Unk0203cae8Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = v1->mUnk_6a;
    if (v2 >= v1->mUnk_30) {
        v4 = data_0210d518;
        v5 = v4->mUnk_30.mUnk_00;
        v6 = v4->mUnk_30.mUnk_01 - 1;
        if (v6 <= v5) {
            v4->mUnk_30.mUnk_04 = 2;
        }
        v3 = 0;
    } else if (v2 >= 2) {
        v3 = 1;
        data_0210d518->mUnk_30.mUnk_04 = v3;
    } else {
        v3 = 2;
        data_0210d518->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    v1->mUnk_00 = (s32(*)()) func_0203cab4;
}

void func_0203cab4(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0203ca80(struct Unk0202ae20 *a0, struct Unk0202ae20 *a1) {
    u8 b0[8];
    u8 b8[8];

    func_0202ae20(a0, (struct Unk0202add4 *) b0);
    func_0202ae20(a1, (struct Unk0202add4 *) b8);
    return func_0202add4((struct Unk0202add4 *) b0, (struct Unk0202add4 *) b8);
}

void func_0203c9d0(void) {
    struct Unk02008cf8B *v1;
    struct Unk0210b878B *v2;

    v1 = func_0202f368();
    func_020197fc();
    v2 = &func_020197fc()->mUnk_30;
    data_0210d360 = v2;
    v2->mUnk_01 = 5;
    func_0203c90c();
    func_0203c88c();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203c7a8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203c994;
    func_0202c1a0(1);
}

void func_0203c994(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 4; v1++) {
        ((s32 *) data_0210d364)[v1] = 0;
    }
    func_0203c858();
}

s32 func_0203c90c(void) {
    s32 v1;
    struct Unk0203c90cY b4;

    b4.mUnk_00 = data_02082574.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_0203c88c(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082590.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210d374);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210d3dc);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210d444);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210d4ac);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203c858(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210d374;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0203c7a8(void) {
    struct Unk0203c7a8Z *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v1->mUnk_28 = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_2c = 0x40;
    func_0203c764();
    func_0203c6c0();
    func_0206ce78(&v1->mUnk_30, v1->mUnk_2c);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    if (v2->mUnk_16 != 4) {
        func_02038394(0x5dc);
    } else {
        func_02038394(data_020b7120[data_0210d360->mUnk_00]);
    }
    v1->mUnk_00 = (s32(*)()) func_0203c778;
}

void func_0203c778(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0203c4b4;
}

s32 func_0203c764(void) {
    return func_02019b4c(data_0210d4ac);
}

void func_0203c6c0(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    v2 = 0x5a;
    do {
        data_0210d364[v1] = func_0202b024(1, &data_0210d374, v1, -1, 2);
        func_0202b014(data_0210d364[v1], (s16) v2, 0x60, 0xc);
        v1++;
        v2 += 0x3c;
    } while (v1 < 2);
    func_0206de68((s16) (data_0210d364[0]->mUnk_06 - 0x32), 0x7d, 0, 5);
}

// non-matching: size: 144 bytes larger (0x29c vs 0x20c); 74 words differ (first +0x120)
void func_0203c4b4(void) {
    struct Unk0203c170Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    struct Unk0203c4b4W *v5;
    s16 v6;
    s16 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s16 v12;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = v1->mUnk_34;
    if (func_02038374() == 2 || v1->mUnk_30 >= v1->mUnk_2c) {
        if (v1->mUnk_30 >= v1->mUnk_2c) {
            func_0206dc78(2);
        }
        func_0203be8c();
        return;
    }
    if (v1->mUnk_34 == 0) {
        v5 = (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4];
        v6 = v5->mUnk_06 - 0x30;
    } else {
        v5 = (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4];
        v6 = v5->mUnk_06 + 0x30;
    }
    v7 = v5->mUnk_08 + 0x20;
    if (v3->mUnk_04 == 1) {
        v8 = v2->mUnk_00;
        if (v6 - 0x30 <= v8 && v8 <= v6 + 0x30) {
            v9 = v2->mUnk_02;
            if (v7 - 0x20 <= v9 && v9 <= v7 + 0x20) {
                v1->mUnk_24 = v1->mUnk_24 | 1;
                func_0206dc78(2);
            }
        }
    }
    if (v2->mUnk_04 != 1) {
        if ((v1->mUnk_24 & 1) == 0) {
            return;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
        v1->mUnk_00 = (s32(*)()) func_0203c170;
        func_0202ec14(0x1a);
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v10 = v1->mUnk_34;
    if (v10 == 0) {
        v11 = v2->mUnk_00;
        if (v11 + 0x30 >= (*(struct Unk0203c4b4U *) data_0210d364).mUnk_04->mUnk_06) {
            if (v10 == 1) {
                v11 = v2->mUnk_00;
                if (v11 - 0x30 > (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[0]->mUnk_06) {
                    if (v10 == 0) {
                        v12 = v11 + 0x30;
                    } else {
                        v12 = v11 - 0x30;
                    }
                    (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4]->mUnk_06 = v12;
                    return;
                }
            }
            (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4]->mUnk_06 =
                (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v10 ^ 1]->mUnk_06;
            return;
        }
    } else {
        if (v10 == 1) {
            v11 = v2->mUnk_00;
            if (v11 - 0x30 > (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[0]->mUnk_06) {
                if (v10 == 0) {
                    v12 = v11 + 0x30;
                } else {
                    v12 = v11 - 0x30;
                }
                (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4]->mUnk_06 = v12;
                return;
            }
        }
        (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4]->mUnk_06 =
            (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v10 ^ 1]->mUnk_06;
        return;
    }
    if (v10 == 0) {
        v12 = v11 + 0x30;
    } else {
        v12 = v11 - 0x30;
    }
    (*(struct Unk0203c4b4U *) data_0210d364).mUnk_00[v4]->mUnk_06 = v12;
}

// non-matching: pool, regs, order: 175 words differ (first +0xc)
void func_0203c170(void) {
    struct Unk0203c170Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0203c170Y *v4;
    s32 v5;
    struct Unk0203c170Y *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s16 v10;
    s16 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    s32 v14;
    s16 v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    s16 v18;
    struct Unk0210bc6c *v19;
    struct Unk0210bc6c *v20;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    v3 = v1->mUnk_34;
    if (v2 <= 0x10) {
        if (v2 % 4 == 0) {
            v4 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3];
            if (v3 == 0) {
                v5 = 0xccc;
            } else {
                v5 = 0xfffff334;
            }
            v4->mUnk_10 = v4->mUnk_10 + v5;
            v6 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3];
            v6->mUnk_08 = v6->mUnk_08 - 4;
        }
        v1->mUnk_28 = v1->mUnk_28 + 1;
        return;
    }
    v7 = 0;
    v1->mUnk_28 = v7;
    (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_08 = 0x50;
    v8 = v1->mUnk_34;
    if (v8 != 0) {
        v7 = 0x10;
    }
    v9 = (*(struct Unk0203c170V *) data_0210d364).mUnk_04->mUnk_06 -
         (*(struct Unk0203c170V *) data_0210d364).mUnk_00[0]->mUnk_06;
    if (v9 <= 0xa) {
        if (v8 != 0) {
            v18 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 - 0x10;
        } else {
            v18 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 + 0x10;
        }
        v19 = func_0202b024(1, &data_0210d374, -1, 3, v7);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_08 = v19;
        func_0202b014(v19, v18, 0x5d, 0xd);
        v20 = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34, v7);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_0c = v20;
        func_0202b014(v20, v18, 0x60, 0xe);
        func_0202ec14(0x32);
    } else if (v9 <= 0x20) {
        v10 = v9;
        if (v8 == 0) {
            v11 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 + v10 / 2;
        } else {
            v11 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 - v10 / 2;
        }
        v12 = func_0202b024(1, &data_0210d374, -1, 2, (u16) (v7 | 1));
        (*(struct Unk0203c170V *) data_0210d364).mUnk_08 = v12;
        func_0202b014(v12, v11, 0x5d, 0xd);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_08->mUnk_0c = (v10 << 0xc) / 0x20;
        v13 = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34, v7);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_0c = v13;
        func_0202b014(v13, v11, 0x60, 0xe);
        v1->mUnk_30 = v1->mUnk_30 + ((*(struct Unk0203c170V *) data_0210d364).mUnk_04->mUnk_06 -
                                     (*(struct Unk0203c170V *) data_0210d364).mUnk_00[0]->mUnk_06);
        v14 = v1->mUnk_2c;
        if (v1->mUnk_30 >= v14) {
            v1->mUnk_30 = v14;
            func_02038384(0);
        }
        func_0202ec14(0x32);
    } else {
        if (v8 != 0) {
            v15 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 - 0x10;
        } else {
            v15 = (*(struct Unk0203c170V *) data_0210d364).mUnk_00[v3]->mUnk_06 + 0x10;
        }
        v16 = func_0202b024(1, &data_0210d374, -1, 6, v7);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_08 = v16;
        func_0202b014(v16, v15, 0x5d, 0xc);
        v17 = func_0202b024(1, &data_0210d374, -1, v1->mUnk_34 + 4, v7);
        (*(struct Unk0203c170V *) data_0210d364).mUnk_0c = v17;
        func_0202b014(v17, v15, 0x60, 0xd);
        v1->mUnk_24 = v1->mUnk_24 | 2;
        func_0202ec14(0x19);
    }
    v1->mUnk_00 = (s32(*)()) func_0203c10c;
}
