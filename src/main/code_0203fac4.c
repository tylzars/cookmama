#include "main/code_0203fac4.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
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
#include "main/code_0203e208.h"
#include "main/code_0203f31c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02040258(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: frame, regs, order: 43 words differ (first +0x0)
s32 func_0204017c(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = *(s32 *) ((u8 *) &data_0210e058) == 0 ? 0x30 : 0x24;
    v2 = a0 - *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210e0b4 + 0x48) + 6);
    v3 = a1 - 0x3b;
    v4 = v1 * *(s16 *) ((u8 *) data_0207c53c + ((FX_Atan2Idx((a1 - 0x3b) * (v1 / 0x18), v2) >> 4 << 1) + 1 << 1));
    v5 = (s16) * (s16 *) ((u8 *) data_0207c53c + (FX_Atan2Idx(v3, v2) >> 4 << 2)) * 0x18 / 0x1000;
    v6 = v4 / 0x1000;
    return v2 * v2 + v3 * v3 < v6 * v6 + v5 * v5;
}

void func_020400ec(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_0203fff4();
    func_0203ff3c();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203fecc, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_020400b0;
    func_0202c1a0(1);
}

void func_020400b0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x23; v1++) {
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v1] = 0;
    }
    func_0203ff08();
}

s32 func_0203fff4(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0203fff4Z *) ((u8 *) b4) = *(struct Unk0203fff4Z *) ((u8 *) data_02082808);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    *(volatile s32 *) 0x4000018 = 0x1bf;
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b7aa8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 16 bytes larger (0xc8 vs 0xb8); 29 words differ (first +0x0)
void func_0203ff3c(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020379c8 *v4;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];

    v1 = (s32) b0;
    for (v2 = 0xc; v2 != 0; v2--) {
        *(struct Unk0203ff3cZ *) ((u8 *) v1) = *(struct Unk0203ff3cZ *) ((u8 *) data_02082840);
    }
    *(struct Unk0203ff3cY *) ((u8 *) v1) = *(struct Unk0203ff3cY *) ((u8 *) data_02082840);
    v3 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
    v4 = (struct Unk020379c8 *) ((s32) b80);
    if (v3 >= 2) {
        v3 = 1;
    }
    func_020379c8(v4, 0x18, v3 + 0xa);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210de50));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210deb8));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210df20));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_0210df88));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b160), (struct Unk020d34c4 *) ((s32) data_0210dff0));
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203ff08(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210de50;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0203fecc(void) {
    struct Unk0203feccZ *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2a = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    func_0203fe88();
    func_0203fac4();
    v1->mUnk_00 = (s32(*)()) func_0203fe9c;
}

void func_0203fe9c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x2c);
    *v1 = (s32(*)()) func_0203f31c;
}

s32 func_0203fe88(void) {
    return func_02019b4c(data_0210dff0);
}

// non-matching: size: 4 bytes smaller (0x3c0 vs 0x3c4); 101 words differ (first +0x158)
void func_0203fac4(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    for (v1 = 0; v1 < 0xa; v1++) {
        v2 = v1 + 0xb;
        (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_00[v2] = func_0202b024(1, &data_0210de50, -1, 6, 0);
        func_0202b014((*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_00[v2], -0x32, 0x4c, 1);
    }
    v3 = func_0202b024(1, &data_0210de50, -1, 8, 0x10);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_64 = v3;
    func_0202b014(v3, 0xb5, 0x77, 2);
    v4 = func_0202b024(1, &data_0210de50, -1, 8, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_68 = v4;
    func_0202b014(v4, 0xcf, 0x77, 2);
    v5 = func_0202b024(1, &data_0210de50, -1, 0xb, 0x10);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_6c = v5;
    func_0202b014(v5, 0xa1, 0x63, 0x16);
    v6 = func_0202b024(1, &data_0210de50, -1, 0xb, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_70 = v6;
    func_0202b014(v6, 0xe3, 0x63, 0x16);
    v7 = func_0202b024(1, &data_0210de50, -1, 8, 0x10);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_74 = v7;
    func_0202b014(v7, 0xb5, 0x54, 0x16);
    v8 = func_0202b024(1, &data_0210de50, -1, 0xb, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_78 = v8;
    func_0202b014(v8, 0xcf, 0x54, 0x16);
    v9 = func_0202b024(1, &data_0210de50, -1, 0xd, 0x10);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_7c = v9;
    func_0202b014(v9, 0xb5, 0x6c, 0x16);
    v10 = func_0202b024(1, &data_0210de50, -1, 0xd, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_80 = v10;
    func_0202b014(v10, 0xcf, 0x6c, 0x16);
    v11 = func_0202b024(1, data_0210deb8, 5, -1, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_84 = v11;
    func_0202b014(v11, 0x80, 0x60, 0x19);
    v12 = func_0202b024(1, data_0210deb8, 4, -1, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_88 = v12;
    func_0202b014(v12, 0x80, 0x60, 0x16);
    v13 = func_0202b024(1, data_0210deb8, 0, -1, 2);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_28 = v13;
    func_0202b014(v13, 0xc1, 0x4c, 0x14);
    v14 = func_0202b024(1, data_0210deb8, 7, -1, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_54 = v14;
    func_0202b014(v14, 0xc1, 0x11, 0x14);
    v15 = func_0202b024(1, data_0210deb8, 6, -1, 0);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_5c = v15;
    func_0202b014(v15, 0xc1, 0x11, 0x12);
    v16 = func_0202b024(1, data_0210deb8, 3, -1, 9);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_58 = v16;
    func_0202b014(v16, 0xc1, 0x4c, 0x12);
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_58->mUnk_0c = 0;
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_58->mUnk_0e = 0;
    v17 = func_0202b024(1, data_0210df20, 1, -1, 2);
    v18 = (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_28;
    (*(struct Unk0203fac4Y *) data_0210ddc4).mUnk_60 = v17;
    func_0202b014(v17, v18->mUnk_06, v18->mUnk_08, (s16) (v18->mUnk_0a - 1));
    func_0206dd6c(0xc1, 0x14);
}
