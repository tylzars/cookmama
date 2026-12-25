#include "main/code_02060ab8.h"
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
#include "main/code_020552c0.h"
#include "main/code_0205febc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02061590(void) {
    struct Unk02061590W *v1;
    s32 v2;
    s32 v3;
    struct Unk02061590X *v4;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_3c << 0xe;
    v3 = (s16) ((struct Unk02061590V *) data_0207c53c)[v2 / 0x18 + 0x4000 >> 4].mUnk_00 * 0x84;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_38 + 0x48 - v3 / 0x1000;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    if (v1->mUnk_3c != 0x18) {
        return;
    }
    v1->mUnk_3c = 0;
    v4 = v1->mUnk_24;
    v4->mUnk_30 = v4->mUnk_30 + 1;
    v1->mUnk_00 = (s32(*)()) func_020614ec;
}

// non-matching: regs, order: 13 words differ (first +0x20)
void func_020614ec(void) {
    struct Unk020614ecW *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    if (v1->mUnk_24->mUnk_24 == 0) {
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_3c << 0xf;
    v3 = ((struct Unk020614ecV *) data_0207c53c)[v2 + ((u32) (v2 >> 2) >> 0x1d) >> 7].mUnk_00 << 2;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_38 + 0x48 + v3 / 0x1000;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    if (v1->mUnk_3c == 8) {
        v1->mUnk_3c = 0;
        v1->mUnk_00 = (s32(*)()) func_020613f4;
    }
}

// non-matching: regs, sched: 7 words differ (first +0x2c)
void func_020613f4(void) {
    struct Unk020613f4X *v1;
    struct Unk0211399c *v2;
    struct Unk020613f4Z *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_24->mUnk_2c == 0) {
        v1->mUnk_34 = 0;
        v1->mUnk_2c = 0;
        return;
    }
    v3 = v1->mUnk_1c;
    v4 = v3->mUnk_08 - v2->mUnk_02;
    v5 = v3->mUnk_06 - v2->mUnk_00;
    if (v5 * v5 + v4 * v4 > 0x10) {
        v6 = FX_Atan2Idx(v4, v5);
        if (v1->mUnk_34 == 0) {
            v1->mUnk_34 = 1;
        } else {
            v7 = v6 - v1->mUnk_30;
            if (v7 > 0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v7 - 0x10000);
            } else if (v7 < -0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v7 + 0x10000);
            } else {
                v1->mUnk_2c = v1->mUnk_2c + v7;
            }
        }
        v8 = v1->mUnk_2c;
        if (v8 < 0) {
            v8 = -v8;
        }
        if (v8 > 0xe000) {
            v1->mUnk_24->mUnk_48 = 1;
            v1->mUnk_00 = (s32(*)()) func_02061374;
        }
        v1->mUnk_30 = v6;
        return;
    }
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
}

void func_02061374(void) {
    struct Unk02061374W *v1;
    struct Unk02061374X *v2;
    struct Unk02061374X *v3;

    v1 = func_0202f368();
    if (func_02038374() == 0) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2->mUnk_2c != 0) {
        return;
    }
    if (v2->mUnk_48 == 1) {
        func_0202ec14(0x1b);
        v1->mUnk_24->mUnk_48 = 2;
    }
    v1->mUnk_1c->mUnk_0a = 0x14;
    v1->mUnk_20->mUnk_0a = 0x15;
    v3 = v1->mUnk_24;
    v3->mUnk_3c = v3->mUnk_3c - 0xa;
    v1->mUnk_00 = (s32(*)()) func_020612c8;
}

void func_020612c8(void) {
    struct Unk020612c8W *v1;
    struct Unk020612c8Z *v2;
    s32 v3;
    struct Unk020612c8X *v4;

    v1 = func_0202f368();
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_1c;
    v2->mUnk_08 = v2->mUnk_08 - 4;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v3 = v1->mUnk_3c * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x10;
    v1->mUnk_20->mUnk_1a = 0;
    if (v1->mUnk_3c != 0x10) {
        return;
    }
    v4 = v1->mUnk_24;
    if (v4->mUnk_48 == 2) {
        v4->mUnk_40 = v4->mUnk_40 - 1;
        v1->mUnk_24->mUnk_48 = 0;
    }
    v1->mUnk_00 = (s32(*)()) func_020612bc;
}

void func_020612bc(void) {
    func_0202f368();
}

// non-matching: size: 4 bytes smaller (0xa0 vs 0xa4); 27 words differ (first +0xc)
void func_02061218(void) {
    struct Unk02061218Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 (**v8)();

    v1 = func_0202f368();
    v2 = 0;
    v3 = 0x70;
    v4 = 1;
    v5 = -1;
    do {
        if (v2 != 2) {
            v6 = 3;
        }
        if (v2 == 2) {
            v6 = 4;
        }
        v7 = 0;
        v8 = &v1->mUnk_00[v2];
        *(struct Unk020553c0Y **) ((u8 *) v8 + 0x1c) = func_0202b024(1, &data_021125dc, v6);
        v2++;
        (*(struct Unk020553c0Y **) ((u8 *) v8 + 0x1c))->mUnk_06 = v3;
        (*(struct Unk020553c0Y **) ((u8 *) v8 + 0x1c))->mUnk_08 = 0xa0;
        v3 += 0x10;
        (*(struct Unk020553c0Y **) ((u8 *) v8 + 0x1c))->mUnk_0a = 0x19;
    } while (v2 < 3);
    v1->mUnk_00[0] = (s32(*)()) func_02060fd0;
}

void func_02060fd0(void) {
    struct Unk02060fd0V *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk02060fd0W *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;

    v1 = func_0202f368();
    v2 = 0;
    v3 = v1->mUnk_28->mUnk_24;
    if (v3 == 0) {
        return;
    }
    if ((v3 & 2) != 0) {
        if (v1->mUnk_30 == 0) {
            v1->mUnk_24->mUnk_1a = v2;
            v1->mUnk_20->mUnk_1a = v1->mUnk_24->mUnk_1a;
            v1->mUnk_1c->mUnk_1a = v1->mUnk_20->mUnk_1a;
            v1->mUnk_30 = 1;
            func_0202c03c(v1->mUnk_28->mUnk_20, 0x23);
        }
    } else if (v1->mUnk_30 == 1) {
        v1->mUnk_24->mUnk_1a = 0x1f;
        v1->mUnk_20->mUnk_1a = v1->mUnk_24->mUnk_1a;
        v1->mUnk_1c->mUnk_1a = v1->mUnk_20->mUnk_1a;
        v1->mUnk_30 = v2;
        func_0202c03c(v1->mUnk_28->mUnk_20, 0x22);
    }
    v4 = v1->mUnk_2c;
    v5 = v1->mUnk_28->mUnk_3c;
    if (v5 > v4) {
        if (v5 - v4 >= 0x14) {
            v1->mUnk_2c = v4 + 0xa;
        }
        v2 = 1;
        v1->mUnk_2c = v1->mUnk_2c + 1;
    } else if (v5 < v4) {
        if (v5 - v4 <= -0x14) {
            v1->mUnk_2c = v4 - 0xa;
        }
        v2 = 1;
        v1->mUnk_2c = v1->mUnk_2c - 1;
    }
    if (v2 != 1) {
        return;
    }
    v6 = v1->mUnk_28;
    v7 = v1->mUnk_2c;
    v8 = v6->mUnk_38;
    v9 = (v7 < v8 && v6->mUnk_3c < v8) ? 0xe : 4;
    v10 = v7 / 0x64;
    if (v10 == 0) {
        func_0202c03c(v1->mUnk_1c, 3);
    } else {
        func_0202c03c(v1->mUnk_1c, v9 + v10);
    }
    v11 = v1->mUnk_2c;
    v12 = v11 % 0x64;
    v13 = v12 / 0xa;
    if (v13 == 0 && v11 < 0xa) {
        func_0202c03c(v1->mUnk_20, 3);
    } else {
        func_0202c03c(v1->mUnk_20, v9 + v13);
    }
    v14 = v1->mUnk_2c;
    func_0202c03c(v1->mUnk_24, v9 + v14 % 0xa);
    func_0202ec14(0x70);
}

void func_02060f74(void) {
    struct Unk02060f74Z *v1;
    struct Unk020553c0Y *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021125dc, 0, -1, 0x1000);
    v2->mUnk_06 = v1->mUnk_28;
    v2->mUnk_08 = v1->mUnk_2a;
    v2->mUnk_0a = 0x16;
    v1->mUnk_30 = v1->mUnk_30 + 1;
}

void func_02060ee0(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_021123f4 = 0;
    func_02060de0();
    func_02060d5c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02060ccc, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02060ea4;
    v1->mUnk_14 = (s32(*)()) func_02060e88;
    func_0202c1a0(1);
}

void func_02060ea4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_021123f4;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_021123f4 = 0;
    }
}

void func_02060e88(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02060d28();
}

s32 func_02060de0(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02060de0Z *) ((u8 *) b4) = *(struct Unk02060de0Z *) ((u8 *) data_02084230);
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_02038554();
    func_0202e404(0, 1, 5, 4, (void *) ((s32) data_020bd024));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0x90 vs 0x84); 19 words differ (first +0x8)
void func_02060d5c(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk02060d5cZ *) ((u8 *) v1) = *(struct Unk02060d5cZ *) ((u8 *) data_02084268);
    }
    *(struct Unk02060d5cY *) ((u8 *) v1) = *(struct Unk02060d5cY *) ((u8 *) data_02084268);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_021123f8));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02112460));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_021124c8));
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02112530));
}

void func_02060d28(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_021123f8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02060ccc(void) {
    s32 (**v1)();
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
    }
    func_02019b4c(data_02112530);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x708);
    func_02060ab8();
    *v1 = (s32(*)()) func_020606c8;
}

// non-matching: size: 4 bytes smaller (0x210 vs 0x214); 35 words differ (first +0x68)
s32 func_02060ab8(void) {
    struct Unk02060ab8Y *v1;
    struct Unk020553c0Y *v2;
    s32 v3;
    struct Unk021139dc *v4;
    struct Unk020553c0Y *v5;
    struct Unk021139dc *v6;
    u16 v7;
    struct Unk021139dc *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    v1 = func_0202f368();
    v2 = func_0202b024(1, data_021124c8, 2, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x16;
    v1->mUnk_20 = func_0202b024(1, data_02112460, 0, -1, 2);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = 0x60;
    v1->mUnk_20->mUnk_0a = 0x15;
    v3 = 0;
    v1->mUnk_1c = func_0202b024(1, &data_021123f8, 1, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_0a = 0x14;
    do {
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        v5 = func_0202b024(1, data_02112460, 0, (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 3) >> 0x10), 0);
        v6 = func_0206eab8();
        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
        v7 = (u32) ((v6->mUnk_00 >> 0x10) * 0xffff) >> 0x10;
        v8 = func_0206eab8();
        v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
        v3++;
        v9 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 0x28) >> 0x10) + 0x10;
        v10 = v9 * ((s16 *) data_0207c53c)[v7 >> 4 << 1];
        v5->mUnk_06 = v10 / 0x1000 + 0x80;
        v11 = v9 * ((s16 *) data_0207c53c)[(v7 >> 4 << 1) + 1];
        v12 = v11 / 0x1000 + 0x60;
        v5->mUnk_08 = v12;
        v5->mUnk_0a = 0xf;
    } while (v3 < 0x10);
    return v12;
}
