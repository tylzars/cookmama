#include "main/code_0204b3a0.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"

// non-matching: size, frame: 20 bytes larger (0xfc vs 0xe8); 36 words differ (first +0x0)
void func_0204b978(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];
    u8 b200[40];
    u8 b240[40];

    v1 = (s32) b0;
    for (v2 = 0x11; v2 != 0; v2--) {
        *(struct Unk0204b978Z *) ((u8 *) v1) = *(struct Unk0204b978Z *) ((u8 *) data_020832c8);
    }
    v3 = *(s16 *) ((u8 *) &data_0210faa0);
    *(struct Unk0204b978Y *) ((u8 *) v1) = *(struct Unk0204b978Y *) ((u8 *) data_020832c8);
    func_020379c8((struct Unk020379c8 *) ((s32) b40), 0x18, v3 + 0xa);
    func_020379c8((struct Unk020379c8 *) ((s32) b120), 0x18, *(s16 *) ((u8 *) &data_0210faa0));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210fbe8));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210fc50));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210fcb8));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_0210fd20));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b200), (struct Unk020d34c4 *) ((s32) data_0210fdf0));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b240), (struct Unk020d34c4 *) ((s32) data_0210fe58));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b160), (struct Unk020d34c4 *) ((s32) data_0210fd88));
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0204b944(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210fbe8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

// non-matching: size: 4 bytes larger (0x94 vs 0x90); 10 words differ (first +0x54)
void func_0204b8b4(void) {
    struct Unk0204b8b4Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    func_0204b79c();
    func_0204b3a0();
    func_02034394(&data_0210fbe8, data_0210fe58);
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = v2;
    v1->mUnk_32 = 2;
    v1->mUnk_34 = v1->mUnk_32;
    v1->mUnk_36 = v2;
    v1->mUnk_38 = 0xb;
    v1->mUnk_3a = v2;
    v1->mUnk_3c = 1;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210fab0 + v3) = 0;
    } while (v2 < 0x14);
    v1->mUnk_00 = (s32(*)()) func_0204b890;
}

void func_0204b890(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() == 0) {
        *v1 = (s32(*)()) func_0204a7e4;
    }
}

struct Unk0210bc6c *func_0204b79c(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210fe58);
    v2 = func_0202b024(4, data_0210fd88, 0, -1, 0);
    (*(struct Unk0204b79cZ *) data_0210fad8).mUnk_b0 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210fd88, 1, -1, 0);
    (*(struct Unk0204b79cZ *) data_0210fad8).mUnk_b4 = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210fd88, -1, 0, 0);
    (*(struct Unk0204b79cZ *) data_0210fad8).mUnk_0c = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    (*(struct Unk0204b79cZ *) data_0210fad8).mUnk_08 = v5;
    return func_0202b014(v5, 0x14, 0xa8, 0);
}

// non-matching: regs, order: 52 words differ (first +0x234)
void func_0204b3a0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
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
    struct Unk0210bc6c *v19;
    struct Unk0210bc6c *v20;
    struct Unk0210bc6c *v21;

    v1 = func_0202b024(1, data_0210fc50, 1, -1, 1);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_00[0] = v1;
    func_0202b014(v1, 0x80, -0x32, 0xd);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_00[0]->mUnk_0c = 0x800;
    v2 = func_0202b024(1, &data_0210fbe8, 2, -1, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_d0 = v2;
    func_0202b014(v2, 0x81, 0x47, 0x14);
    v3 = func_0202b024(1, &data_0210fbe8, 5, -1, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_04 = v3;
    func_0202b014(v3, 0x80, 0x47, 0x13);
    v4 = func_0202b024(1, data_0210fd20, -1, 2, 2);
    v5 = 0;
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_104 = v4;
    v4->mUnk_06 = -0x32;
    v6 = 0xb;
    do {
        v7 = v5 + 0x2e;
        (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_00[v7] = func_0202b024(1, &data_0210fbe8, -1, 6, 0);
        func_0202b014((*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_00[v7], -0x32, 0x47, 0xb);
        v5++;
    } while (v5 < 6);
    v8 = func_0202b024(1, data_0210fd20, 3, -1, 0);
    v9 = (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_00[0];
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_100 = v8;
    func_0202b014(v8, 0x80, -0x32, (s16) (v9->mUnk_0a - 1));
    v10 = func_0202b024(1, &data_0210fbe8, 1, -1, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_f8 = v10;
    func_0202b014(v10, 0xb4, 0xb3, 0xd);
    v11 = func_0202b024(1, &data_0210fbe8, 0, -1, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_fc = v11;
    func_0202b014(v11, 0x98, 0xb4, 0xc);
    v12 = func_0202b024(1, &data_0210fbe8, 9, -1, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_10c = v12;
    func_0202b014(v12, -0x32, 0x9f, 9);
    v13 = func_0202b024(1, &data_0210fbe8, -1, 8, 0x10);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_d4 = v13;
    func_0202b014(v13, 0x74, 0x77, 2);
    v14 = func_0202b024(1, &data_0210fbe8, -1, 8, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_d8 = v14;
    func_0202b014(v14, 0x8e, 0x77, 2);
    v15 = func_0202b024(1, &data_0210fbe8, -1, 0xb, 0x10);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_dc = v15;
    func_0202b014(v15, 0x60, 0x63, 0x16);
    v16 = func_0202b024(1, &data_0210fbe8, -1, 0xb, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_e0 = v16;
    func_0202b014(v16, 0xa2, 0x63, 0x16);
    v17 = func_0202b024(1, &data_0210fbe8, -1, 8, 0x10);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_e4 = v17;
    func_0202b014(v17, 0x74, 0x54, 0x16);
    v18 = func_0202b024(1, &data_0210fbe8, -1, 0xb, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_e8 = v18;
    func_0202b014(v18, 0x8e, 0x54, 0x16);
    v19 = func_0202b024(1, &data_0210fbe8, -1, 0xd, 0x10);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_ec = v19;
    func_0202b014(v19, 0x74, 0x6c, 0x16);
    v20 = func_0202b024(1, &data_0210fbe8, -1, 0xd, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_f0 = v20;
    func_0202b014(v20, 0x8e, 0x6c, 0x16);
    v21 = func_0202b024(1, data_0210fcb8, 0, 0, 0);
    (*(struct Unk0204b3a0Y *) data_0210fad8).mUnk_f4 = v21;
    v21->mUnk_06 = -0x32;
}
