#include "main/code_0203d760.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203c170.h"
#include "main/code_0203cd94.h"
#include "main/code_0203cf70.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: regs: 13 words differ (first +0x1c)
void func_0203e074(void) {
    struct Unk0203e074Z *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0203e074X *v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    v3 = ((struct Unk0203e074X *) data_0210db54)[v2].mUnk_00;
    v4 = &((struct Unk0203e074X *) data_0210db54)[v2];
    v3->mUnk_08 = v3->mUnk_08 - 5;
    if (((struct Unk0203e074X *) data_0210db54)[v2].mUnk_00->mUnk_08 >= -0x1e) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) v4);
    if (v2 == 0) {
        v4->mUnk_00 = func_0202b024(1, &data_0210dc10, 4, -1, 0);
        if (((struct Unk0203e074W *) data_020b77b0)[data_0210db50].mUnk_00 == 2) {
            func_0202b014(v4->mUnk_00, 0x80, 0x42, 2);
        } else {
            func_0202b014(v4->mUnk_00, 0x80, 0x60, 2);
        }
    } else {
        v4->mUnk_00 = func_0202b024(1, &data_0210dc10, 0x24, -1, 0);
        func_0202b014(v4->mUnk_00, 0x80, 0x7e, 2);
    }
    v5 = ((struct Unk0203e074W *) data_020b77b0)[data_0210db50].mUnk_00;
    if ((v5 == 2 && v1->mUnk_28 >= v1->mUnk_26 - 1) || (v5 == 1 && v1->mUnk_28 >= v1->mUnk_26)) {
        v4->mUnk_00->mUnk_06 = -0x32;
    }
    ((struct Unk0203e074V *) data_0210db58)[v2].mUnk_00 = 0;
    ((struct Unk0203e074U *) data_0210db5c)[v2].mUnk_00 = 0;
    v1->mUnk_10 = 1;
}

void func_0203e040(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: size: 12 bytes larger (0x298 vs 0x28c); 69 words differ (first +0x8c)
void func_0203ddb4(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s16 v4;
    s16 v5;
    s32 v6;
    s32 v7;
    struct Unk0203ddb4X *v8;
    s32 v9;
    s32 v10;
    struct Unk0203ddb4W *v11;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0210d518 = v2;
    if (v2->mUnk_16 != 4) {
        v3 = v2->mUnk_14;
        if (v3 >= 2) {
            v3 = 1;
        }
        data_0210d514 = v3;
    } else {
        data_0210d514 = 0;
    }
    v2->mUnk_30.mUnk_01 = 3;
    func_0203dcd0();
    func_0203dc18();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0203d9f0();
    v4 = 0;
    v5 = 0;
    do {
        v6 = v4 << 1;
        v4++;
        *(u16 *) ((u8 *) data_0210d51c + v6) = v5;
    } while (v4 < 0x12);
    v7 = -0x32;
    v8 = &data_0210d7f0;
    v9 = -1;
    do {
        v8->mUnk_04 = v5 % 3;
        v8->mUnk_00 = -1;
        v8->mUnk_02 = -1;
        v10 = v5 + 0xc;
        ((s32 *) &data_0210d540)[v10] = (s32) func_0202b024(1, &data_0210d6b8, v8->mUnk_04 << 1, -1, 0);
        if (v5 < 0xc) {
            data_0210d51c[v5] = 1;
            v8->mUnk_06 = v5;
            func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210d540)[v10], (s16) (v5 / 6 * 0x16 + 0xdc),
                          (s16) (v5 % 6 * 0x14 + 0x28), 2);
        } else {
            func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210d540)[v10], (s16) (v5 / 6 * 0x16 + 0xdc), v7, 2);
        }
        v8++;
        v5++;
    } while (v5 < 0x24);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(1);
    func_0206d550(0x1d, 3);
    func_020380f0(0);
    v11 = (struct Unk0203ddb4W *) func_0202f564((s32(*)()) func_0203da40, 0x10);
    v11->mUnk_6a = 0;
    v11->mUnk_68 = 0;
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203dd78;
    func_0202c1a0(1);
}

void func_0203dd78(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x44; v1++) {
        data_0210d540.mUnk_00[v1] = 0;
    }
    func_0203dbe4();
}

s32 func_0203dcd0(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0203dcd0Z *) ((u8 *) b4) = *(struct Unk0203dcd0Z *) ((u8 *) data_02082630);
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_02038554();
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b74f0));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xd0 vs 0xb8); 26 words differ (first +0x0)
void func_0203dc18(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082668.mUnk_00;
    }
    if (data_0210d514 == 0) {
        func_020379c8((struct Unk020379c8 *) b40, 0x18, 0xb);
    } else {
        func_020379c8((struct Unk020379c8 *) b40, 0x18, 0xa);
    }
    func_0202e0b8(&b0, &data_0210d650);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210d6b8);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210d720);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210d788);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203dbe4(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210d650;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

// non-matching: size, frame: 12 bytes larger (0x1b0 vs 0x1a4); 51 words differ (first +0x4)
void func_0203da40(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk0210d7f0 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk021139dc *v9;
    s32 v10;

    v1 = (s32) func_0202f368();
    *(u16 *) ((u8 *) v1 + 0x24) = 0;
    *(u16 *) ((u8 *) v1 + 0x26) = 0;
    *(u16 *) ((u8 *) v1 + 0x2c) = 0;
    *(u16 *) ((u8 *) v1 + 0x28) = 0;
    *(u16 *) ((u8 *) v1 + 0x2e) = 0;
    v2 = *(s32 *) ((u8 *) &data_0210d518);
    if (*(s16 *) ((u8 *) v2 + 0x16) == 4) {
        *(u16 *) ((u8 *) v1 + 0x2a) = *(u8 *) ((u8 *) v2 + 0x30) + 1;
        v3 = *(u8 *) ((u8 *) *(s32 *) ((u8 *) &data_0210d518) + 0x30);
        if (v3 == 0) {
            *(u16 *) ((u8 *) v1 + 0x30) = 7;
        } else {
            *(u16 *) ((u8 *) v1 + 0x30) = 9;
        }
    } else {
        *(u16 *) ((u8 *) v1 + 0x2a) = 1;
        *(u16 *) ((u8 *) v1 + 0x30) = 3;
    }
    v4 = (struct Unk0210d7f0 *) (&data_0210d7f0);
    v5 = 0;
    if (*(s16 *) ((u8 *) v1 + 0x2a) > 3) {
        *(u16 *) ((u8 *) v1 + 0x2a) = 3;
        if (*(s16 *) ((u8 *) v1 + 0x2a) > 3) {
            *(u16 *) ((u8 *) v1 + 0x2a) = 3;
        }
    }
    do {
        *(s16 *) ((u8 *) v4) = -1;
        *(s16 *) ((u8 *) v4 + 2) = -1;
        *(s32 *) ((u8 *) v4 + 8) = 0;
        *(s32 *) ((u8 *) v4 + 0xc) = 0;
        *(s32 *) ((u8 *) v4 + 0x14) = 0;
        v5++;
        *(s32 *) ((u8 *) v4 + 0x10) = 0;
        v4++;
    } while (v5 < 0x24);
    func_02038394((s16) ((s16) * (s16 *) ((u8 *) v1 + 0x2a) * 0x4b0));
    func_02038384(1);
    for (v6 = 0; v6 < *(s16 *) ((u8 *) v1 + 0x2a); v6++) {
        v7 = 0;
        v8 = v1 + (v6 << 3);
        do {
            *(s16 *) ((u8 *) v8 + (v7 << 1) + 0x4a) = -1;
            v9 = func_0206eab8();
            *(s32 *) ((u8 *) v9) = *(s32 *) ((u8 *) v9 + 4) * *(s32 *) ((u8 *) v9) + *(s32 *) ((u8 *) v9 + 8);
            v10 = v8 + (v7 << 1);
            v7++;
            *(u16 *) ((u8 *) v10 + 0x32) = (u32) (((u32) * (s32 *) ((u8 *) v9) >> 0x10) * 3) >> 0x10;
        } while (v7 < 4);
        *(u16 *) ((u8 *) v1 + (v6 << 1) + 0x62) = 0;
    }
    func_0203d810();
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_0203da04;
}

void func_0203da04(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    data_0210d540.mUnk_10c->mUnk_08 = 0xb0;
    *v1 = (s32(*)()) func_0203d760;
}

void func_0203d9f0(void) {
    func_02019b4c(data_0210d788);
}

// non-matching: regs: 11 words differ (first +0xd4)
void func_0203d810(void) {
    struct Unk0203d810Y *v1;
    s32 v2;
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
    s32 v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;

    v1 = func_0202f368();
    v2 = v1->mUnk_2a;
    v3 = 0;
    if (v2 > 0) {
        v4 = 0;
        v5 = 0;
        v6 = 4;
        do {
            v7 = v3 + 0x3c;
            data_0210d540.mUnk_00[v7] = func_0202b024(1, &data_0210d650, 0, -1, 0);
            v8 = v3 == 0 ? 0 : v3 == 1 ? -0x3c : 0x3c;
            func_0202b014(data_0210d540.mUnk_00[v7], (s16) (v8 + 0x78), 0x64, v6);
            v2 = v1->mUnk_2a;
            v3++;
        } while (v3 < v2);
    }
    v9 = 0;
    if (v2 > 0) {
        v10 = 0;
        v11 = -1;
        do {
            v12 = 0;
            v13 = v9 + 0x3c;
            do {
                v14 = v12 + 0x30 + v9 * 4;
                data_0210d540.mUnk_00[v14] =
                    func_0202b024(1, &data_0210d6b8, v1->mUnk_32[v9].mUnk_00[v12] << 1, v11, 0x8008);
                func_0202b014(data_0210d540.mUnk_00[v14], data_0210d540.mUnk_00[v13]->mUnk_06,
                              (s16) (0x78 - v12 * 0x14), 1);
                v12++;
            } while (v12 < 4);
            v9++;
        } while (v9 < v1->mUnk_2a);
    }
    v15 = func_0202b024(1, &data_0210d650, 1, -1, 0);
    data_0210d540.mUnk_108 = v15;
    func_0202b014(v15, 0xf2, 0x60, 0x14);
    v16 = func_0202b024(1, &data_0210d650, 4, -1, 0);
    data_0210d540.mUnk_10c = v16;
    func_0202b014(v16, 0x80, 0xc8, 0xa);
}

// non-matching: order: 1 word differs (first +0x50)
void func_0203d760(void) {
    struct Unk0203d760Y *v1;
    struct Unk021139ac *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_0206e764();
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    for (v3 = 0; v3 < v1->mUnk_2a << 2; v3++) {
        func_0202b1a0((struct Unk0206dd7c **) (&((u8 *) &data_0210d540)[v3 + 0x30]));
    }
    (*(struct Unk0203d760Z **) ((u8 *) &data_0210d540 + 0x10c))->mUnk_08 = 0xc8;
    func_02038384(0);
    func_0202ebc4(0xe);
    func_0202ebc4(0xf);
    func_0202ebc4(0x10);
    v1->mUnk_00 = (s32(*)()) func_0203cf70;
}
