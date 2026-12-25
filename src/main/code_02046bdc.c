#include "main/code_02046bdc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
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
#include "main/code_0203b950.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_02047844.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 8 bytes smaller (0xd4 vs 0xdc); 12 words differ (first +0xa4)
void func_02047768(void) {
    struct Unk02047768Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk021139dc *v5;

    v1 = func_0202f368();
    func_0206e770();
    v2 = data_0210f358.mUnk_24;
    v3 = v2->mUnk_08;
    if (v3 < 0x78) {
        v2->mUnk_08 = v3 + 5;
        return;
    }
    v4 = data_0210f358.mUnk_04;
    v4->mUnk_06 = v4->mUnk_06 - 6;
    if (data_0210f358.mUnk_04->mUnk_06 > 0x78) {
        return;
    }
    func_0202c03c(data_0210f358.mUnk_00, 6);
    data_0210f358.mUnk_08->mUnk_06 = -0x32;
    data_0210f358.mUnk_24->mUnk_06 = -0x32;
    func_0202b014(data_0210f358.mUnk_28, 0x78, 0x78, 3);
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    v1->mUnk_30 = (u16) (v5->mUnk_00 >> 0x10 >> 0xe);
    func_0202bfe4(data_0210f358.mUnk_28, v1->mUnk_30);
    v1->mUnk_32 = 0;
    v1->mUnk_00 = (s32(*)()) func_020474f0;
}

void func_020474f0(void) {
    struct Unk020474f0Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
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
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    if (func_02038374() == 2) {
        func_020470e0();
        return;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    if (v3->mUnk_04 == 1) {
        v1->mUnk_2c = v3->mUnk_00;
        v1->mUnk_2e = v3->mUnk_02;
    }
    if (func_020378e0(data_0210f358.mUnk_00, 0x28, 0x28) != 0) {
        v5 = v1->mUnk_2c;
        v6 = v2->mUnk_00;
        if (v6 == v5 && v2->mUnk_02 == v1->mUnk_2e) {
            v4 = 1;
        } else {
            v7 = v1->mUnk_30;
            v8 = FX_Atan2Idx((s16) (v6 - v5), (s16) (v2->mUnk_02 - v1->mUnk_2e));
            v9 = v7 * 0xffff;
            if (v9 / 4 <= v8) {
                v10 = (v7 + 1) * 0xffff;
                if (v8 <= v10 / 4) {
                    v4 = 1;
                }
            }
        }
        v1->mUnk_2c = v2->mUnk_00;
        v1->mUnk_2e = v2->mUnk_02;
    }
    if (v4 == 0) {
        v11 = v1->mUnk_24;
        if ((v11 & 2) != 0) {
            v1->mUnk_24 = v11 & 0xfffd;
        }
        v12 = v1->mUnk_24;
        if ((v12 & 4) != 0) {
            v1->mUnk_24 = v12 & 0xfffb;
        }
    } else {
        v13 = data_0210f358.mUnk_00->mUnk_08 - 4;
        v14 = v2->mUnk_02;
        if (v14 < v13) {
            v1->mUnk_24 = v1->mUnk_24 | 2;
        }
        v15 = data_0210f358.mUnk_00->mUnk_08 + 4;
        v16 = v2->mUnk_02;
        if (v16 > v15) {
            v1->mUnk_24 = v1->mUnk_24 | 4;
        }
    }
    v17 = v1->mUnk_24;
    if ((v17 & 2) == 0) {
        return;
    }
    if ((v17 & 4) == 0) {
        return;
    }
    func_0202bfe4(data_0210f358.mUnk_00, ((s16) v1->mUnk_30 << 1) + 6);
    func_0202bfe4(data_0210f358.mUnk_04, ((s16) v1->mUnk_30 << 1) + 7);
    func_0202ec14(0x7c);
    v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
    data_0210f358.mUnk_28->mUnk_06 = -0x32;
    v1->mUnk_32 = v1->mUnk_32 + 1;
    if (v1->mUnk_32 >= 3) {
        func_0202b014(data_0210f358.mUnk_08, 0x78, 0x78, 6);
        func_0202c03c(data_0210f358.mUnk_08, 3);
    }
    v1->mUnk_28 = 0;
    v1->mUnk_00 = (s32(*)()) func_02047404;
}

// non-matching: size: 8 bytes smaller (0xe4 vs 0xec); 13 words differ (first +0x64)
void func_02047404(void) {
    struct Unk02043c30Z *v1;
    struct Unk021139dc *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202f368();
    if (func_0202bdf4(data_0210f358.mUnk_00) == 0) {
        return;
    }
    if (v1->mUnk_32 < 3) {
        func_0202b014(data_0210f358.mUnk_28, 0x78, 0x78, 3);
        v2 = func_0206eab8();
        v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
        v1->mUnk_30 = (u16) (v2->mUnk_00 >> 0x10 >> 0xe);
        func_0202bfe4(data_0210f358.mUnk_28, v1->mUnk_30);
        v1->mUnk_00 = (s32(*)()) func_020474f0;
        return;
    }
    v3 = data_0210f358.mUnk_04;
    v3->mUnk_06 = v3->mUnk_06 + 5;
    if (data_0210f358.mUnk_04->mUnk_06 < 0xf0) {
        return;
    }
    func_0202b014(data_0210f358.mUnk_28, 0x78, 0x78, 3);
    func_0202bfe4(data_0210f358.mUnk_28, 4);
    v1->mUnk_00 = (s32(*)()) func_0204729c;
}

// non-matching: size: 44 bytes larger (0x194 vs 0x168); 22 words differ (first +0xa0)
void func_0204729c(void) {
    struct Unk0204729cZ *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (v3->mUnk_04 == 1) {
        v1->mUnk_2c = v3->mUnk_00;
        v1->mUnk_2e = v3->mUnk_02;
    }
    if (v2->mUnk_04 == 1) {
        v4 = v2->mUnk_00;
        v5 = data_0210f358.mUnk_00;
        v6 = v5->mUnk_06;
        if (v6 - 0x14 <= v4 && v4 <= v6 + 0x14) {
            v7 = v5->mUnk_08 - 0x10;
            v8 = v2->mUnk_02;
            if (v8 < v7) {
                v1->mUnk_24 = v1->mUnk_24 | 2;
            }
            v9 = data_0210f358.mUnk_00->mUnk_08 + 0x10;
            v10 = v2->mUnk_02;
            if (v10 > v9) {
                v11 = v1->mUnk_24;
                if ((v11 & 2) != 0) {
                    v1->mUnk_24 = v11 | 4;
                }
            }
        } else {
            v12 = v1->mUnk_24;
            if ((v12 & 2) != 0) {
                v1->mUnk_24 = v12 & 0xfffd;
            }
            v13 = v1->mUnk_24;
            if ((v13 & 4) != 0) {
                v1->mUnk_24 = v13 & 0xfffb;
            }
        }
    } else {
        v12 = v1->mUnk_24;
        if ((v12 & 2) != 0) {
            v1->mUnk_24 = v12 & 0xfffd;
        }
        v13 = v1->mUnk_24;
        if ((v13 & 4) != 0) {
            v1->mUnk_24 = v13 & 0xfffb;
        }
    }
    v14 = v1->mUnk_24;
    if ((v14 & 2) == 0) {
        return;
    }
    if ((v14 & 4) == 0) {
        return;
    }
    v15 = func_0202b024(1, data_0210f400, 0x17, -1, 0);
    data_0210f358.mUnk_2c = v15;
    func_0202b014(v15, 0x78, 0, 3);
    func_0202b014(data_0210f358.mUnk_28, -0x32, 0x78, 3);
    v1->mUnk_00 = (s32(*)()) func_02047148;
}

void func_02047148(void) {
    struct Unk0203c058Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = data_0210f358.mUnk_2c;
    v3 = v2->mUnk_08;
    if (v3 < 0x78) {
        v2->mUnk_08 = v3 + 5;
        v4 = data_0210f358.mUnk_2c;
        if (v4->mUnk_08 < 0x78) {
            return;
        }
        v4->mUnk_08 = 0x78;
        func_0202bfe4(data_0210f358.mUnk_2c, 5);
        func_0202ec14(0x21);
        return;
    }
    if (func_0202bdf4(v2) == 0) {
        return;
    }
    v5 = v1->mUnk_28;
    if (v5 < 0x19) {
        v1->mUnk_28 = v5 + 1;
        return;
    }
    if (data_0210f358.mUnk_08->mUnk_06 > -0x32) {
        v6 = data_0210f358.mUnk_00;
        v6->mUnk_06 = v6->mUnk_06 - 5;
        v7 = data_0210f358.mUnk_08;
        v7->mUnk_06 = v7->mUnk_06 - 5;
        v8 = data_0210f358.mUnk_2c;
        v8->mUnk_06 = v8->mUnk_06 - 5;
        return;
    }
    v9 = data_0210f358.mUnk_00;
    v10 = v9->mUnk_06;
    if (v10 < 0x78) {
        v9->mUnk_06 = v10 + 5;
        return;
    }
    v9->mUnk_06 = 0x78;
    v1->mUnk_28 = 0;
    func_0202c03c(data_0210f358.mUnk_08, 0);
    func_0202b1a0((struct Unk0206dd7c **) data_0210f384);
    func_0206ce88();
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (v1->mUnk_34 >= 3 && data_0210f354->mUnk_16 != 4) {
        v1->mUnk_00 = (s32(*)()) func_020470e0;
        return;
    }
    v1->mUnk_00 = (s32(*)()) func_02047904;
}

void func_020470e0(void) {
    struct Unk0203bf5cZ *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    v3 = v2 >= 3 ? 0 : v2 >= 1 ? 1 : 2;
    v4 = data_0210f354;
    if (v4->mUnk_16 == 4) {
        v4->mUnk_30.mUnk_02 = v2;
        data_0210f354->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020470ac;
}

void func_020470ac(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02047020(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02046f78();
    func_02046ef8();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02046e6c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02046fe4;
    func_0202c1a0(1);
}

void func_02046fe4(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x10; v1++) {
        ((s32 *) &data_0210f174)[v1] = 0;
    }
    func_02046ec4();
}

s32 func_02046f78(void) {
    s32 v1;
    struct Unk02046f78Y b0;

    b0.mUnk_00 = data_02082f14.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b0, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_02046ef8(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082f30.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210f1b4);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210f21c);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210f284);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210f2ec);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02046ec4(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210f1b4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02046e6c(void) {
    struct Unk02046e6cZ *v1;

    v1 = func_0202f368();
    v1->mUnk_20 = 0;
    v1->mUnk_26 = 0;
    v1->mUnk_24 = 5;
    func_02046e28();
    func_02046bdc();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x12c);
    v1->mUnk_00 = (s32(*)()) func_02046e3c;
}

void func_02046e3c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_020468cc;
}

s32 func_02046e28(void) {
    return func_02019b4c(data_0210f2ec);
}

// non-matching: size: 4 bytes larger (0x250 vs 0x24c); 34 words differ (first +0xf0)
void func_02046bdc(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;

    func_0202f368();
    v1 = func_0202b024(1, &data_0210f1b4, 0, -1, 0);
    (*(struct Unk02046bdcY *) &data_0210f174).mUnk_34 = v1;
    func_0202b014(v1, 0xbc, 0x59, 0xc);
    v2 = func_0202b024(1, &data_0210f1b4, 2, -1, 0);
    data_0210f174.mUnk_00[0] = v2;
    func_0202b014(v2, 0x70, 0x78, 0xb);
    v3 = func_0202b024(1, &data_0210f1b4, 1, -1, 0);
    (*(struct Unk02046bdcY *) &data_0210f174).mUnk_04 = v3;
    func_0202b014(v3, 0x70, 0x78, 0xa);
    v4 = func_0202b024(1, &data_0210f1b4, 3, -1, 0);
    (*(struct Unk02046bdcY *) &data_0210f174).mUnk_08 = v4;
    func_0202b014(v4, 0x70, 0x78, 8);
    v5 = func_0202b024(1, &data_0210f1b4, -1, 0, 0);
    data_0210f174.mUnk_38 = v5;
    func_0202b014(v5, 0x62, 0x19, 6);
    v6 = func_0202b024(1, &data_0210f1b4, 0xf, -1, 0x80);
    data_0210f174.mUnk_3c = v6;
    func_0202b014(v6, 0xbc, 0x59, 5);
    v7 = func_0202b024(1, &data_0210f21c, 7, -1, 1);
    data_0210f174.mUnk_28 = v7;
    func_0202b014(v7, 0x70, 0x190, 9);
    v8 = 0;
    v9 = 0x78;
    do {
        v10 = v8 + 3;
        data_0210f174.mUnk_00[v10] = func_0202b024(1, &data_0210f21c, v8, -1, 8);
        func_0202b014(data_0210f174.mUnk_00[v10], 0x70, v9, 8);
        v8++;
        data_0210f174.mUnk_00[v10]->mUnk_1a = 0;
    } while (v8 < 7);
    v11 = func_0202b024(1, &data_0210f21c, -1, 0, 0);
    data_0210f174.mUnk_2c = v11;
    func_0202b014(v11, 0x70, 0x190, 8);
    v12 = func_0202b024(1, &data_0210f21c, -1, 1, 0);
    data_0210f174.mUnk_30 = v12;
    func_0202b014(v12, 0x70, 0x190, 7);
}
