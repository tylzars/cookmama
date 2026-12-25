#include "main/code_020312f0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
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
#include "main/code_0203058c.h"
#include "main/code_0203089c.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 12 bytes smaller (0x1f8 vs 0x204); 21 words differ (first +0x80)
void func_02031ac0(void) {
    struct Unk02031ac0Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk02031ac0Z *v6;
    struct Unk02031ac0Z *v7;
    struct Unk0206dd7c *v8;
    struct Unk0206dd7c *v9;
    s32 v10;
    struct Unk02031ac0Z *v11;
    struct Unk02031ac0Z *v12;
    struct Unk0206dd7c *v13;
    struct Unk0206dd7c *v14;
    s32 *v15;
    s32 *v16;
    s32 v17;
    s32 *v18;
    s32 v19;
    s16 *v20;

    v1 = func_0202f368();
    v2 = v1->mUnk_30;
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v3 = v1->mUnk_28;
    v4 = v2 + 0x32;
    if (v3 <= 8) {
        return;
    }
    if (data_020b061c[data_0210b54c].mUnk_00 == 1) {
        if (v3 < 0xd) {
            v10 = 0;
            v11 = *(struct Unk02031ac0Z **) ((u8 *) data_0210b584 + 0xe0);
            v11->mUnk_0c = v11->mUnk_0c + 0x64;
            v12 = *(struct Unk02031ac0Z **) ((u8 *) data_0210b584 + 0xe0);
            v12->mUnk_0e = v12->mUnk_0e + 0x64;
            do {
                v13 = data_0210b584[v10];
                v13->mUnk_0c = v13->mUnk_0c + 0x190;
                v14 = data_0210b584[v10];
                v10++;
                v14->mUnk_0e = v14->mUnk_0e + 0x190;
            } while (v10 < 0x1a);
        } else if (v3 < 0x11) {
            v5 = 0;
            v6 = *(struct Unk02031ac0Z **) ((u8 *) data_0210b584 + 0xe0);
            v6->mUnk_0c = v6->mUnk_0c - 0x64;
            v7 = *(struct Unk02031ac0Z **) ((u8 *) data_0210b584 + 0xe0);
            v7->mUnk_0e = v7->mUnk_0e - 0x64;
            do {
                v8 = data_0210b584[v5];
                v8->mUnk_0c = v8->mUnk_0c - 0x190;
                v9 = data_0210b584[v5];
                v5++;
                v9->mUnk_0e = v9->mUnk_0e - 0x190;
            } while (v5 < 0x1a);
        }
    }
    if (v1->mUnk_28 < 0x11) {
        return;
    }
    if (data_0210b584[v1->mUnk_32]->mUnk_1a == 0) {
        v15 = v1->mUnk_2c;
        *v15 = *v15 + 0x19;
    } else {
        v16 = v1->mUnk_2c;
        *v16 = *v16 + 1;
    }
    data_0210b584[v1->mUnk_32]->mUnk_1a = 0x14;
    v17 = 0;
    data_0210b550[v1->mUnk_32] = 0x10;
    do {
        if ((s16) data_0210b550[v17] > 0) {
            data_0210b550[v17] = (s16) data_0210b550[v17] - 1;
            if ((s16) data_0210b550[v17] == 0) {
                data_0210b584[v17]->mUnk_1a = 0;
            }
        }
        v17++;
    } while (v17 < 0x1a);
    v18 = v1->mUnk_2c;
    v19 = v1->mUnk_38;
    if (*v18 > v19) {
        *v18 = v19;
    }
    func_0202b1a0(&data_0210b584[v4]);
    v20 = v1->mUnk_34;
    *v20 = *v20 - 1;
    v1->mUnk_10 = 1;
}

void func_02031a8c(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02031a00(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02031918();
    func_02031878();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020317b8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_020319c0;
    func_0202c1a0(1);
}

void func_020319c0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x43; v1++) {
        ((s32 *) data_0210b1cc)[v1] = 0;
    }
    func_02034174();
    func_02031844();
}

s32 func_02031918(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02031918Z *) ((u8 *) b4) = *(struct Unk02031918Z *) ((u8 *) data_02081b68);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b05e4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xb8 vs 0xa0); 25 words differ (first +0x0)
void func_02031878(void) {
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
        v1->mUnk_00 = data_02081ba0.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210b2d8);
    func_0202e0b8((struct Unk020226d0 *) b40, (struct Unk020d34c4 *) data_0210b340);
    func_0202e0b8((struct Unk020226d0 *) b80, (struct Unk020d34c4 *) data_0210b3a8);
    func_0202e0b8((struct Unk020226d0 *) b160, &data_0210b478);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_0210b4e0);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210b410);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02031844(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210b2d8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 4 bytes larger (0x90 vs 0x8c); 10 words differ (first +0x50)
void func_020317b8(void) {
    struct Unk020317b8Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    func_02031694();
    func_020312f0();
    func_02034394(&data_0210b2d8, data_0210b4e0);
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = 2;
    v1->mUnk_32 = v1->mUnk_30;
    v1->mUnk_34 = v2;
    v1->mUnk_36 = 7;
    v1->mUnk_38 = v2;
    v1->mUnk_3a = 1;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210b1a4 + v3) = 0;
    } while (v2 < 0x14);
    v1->mUnk_00 = (s32(*)()) func_02031788;
}

void func_02031788(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x35);
    *v1 = (s32(*)()) func_0203089c;
}

struct Unk0210bc6c *func_02031694(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210b4e0);
    v2 = func_0202b024(4, data_0210b410, 0, -1, 0);
    (*(struct Unk02031694Z *) data_0210b1cc).mUnk_b0 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210b410, 1, -1, 0);
    (*(struct Unk02031694Z *) data_0210b1cc).mUnk_b4 = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210b410, -1, 0, 0);
    (*(struct Unk02031694Z *) data_0210b1cc).mUnk_0c = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    (*(struct Unk02031694Z *) data_0210b1cc).mUnk_08 = v5;
    return func_0202b014(v5, 0x14, 0xa8, 0);
}

// non-matching: regs, order: 45 words differ (first +0x208)
void func_020312f0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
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

    v1 = func_0202b024(1, data_0210b340, 1, -1, 1);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_00[0] = v1;
    func_0202b014(v1, 0x80, -0x32, 3);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_00[0]->mUnk_0c = 0x800;
    v2 = func_0202b024(1, data_0210b3a8, 6, -1, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_d0 = v2;
    func_0202b014(v2, 0x81, 0x47, 0xa);
    v3 = func_0202b024(1, data_0210b3a8, 7, -1, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_04 = v3;
    func_0202b014(v3, 0x81, 0x47, 9);
    for (v4 = 0; v4 < 6; v4++) {
        v5 = v4 + 0x2e;
        (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_00[v5] = func_0202b024(1, &data_0210b2d8, -1, 6, 0);
        func_0202b014((*(struct Unk020312f0Y *) data_0210b1cc).mUnk_00[v5], -0x32, 0x47, 1);
    }
    v6 = func_0202b024(1, data_0210b3a8, 3, -1, 0);
    v7 = (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_00[0];
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_100 = v6;
    func_0202b014(v6, 0x80, -0x32, (s16) (v7->mUnk_0a - 1));
    v8 = func_0202b024(1, &data_0210b2d8, 1, -1, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_f8 = v8;
    func_0202b014(v8, 0xb4, 0xb3, 3);
    v9 = func_0202b024(1, &data_0210b2d8, 0, -1, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_fc = v9;
    func_0202b014(v9, 0x98, 0xb4, 2);
    v10 = func_0202b024(1, &data_0210b2d8, 9, -1, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_108 = v10;
    func_0202b014(v10, -0x32, 0x9f, 1);
    v11 = func_0202b024(1, &data_0210b2d8, -1, 8, 0x10);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_d4 = v11;
    func_0202b014(v11, 0x74, 0x77, 2);
    v12 = func_0202b024(1, &data_0210b2d8, -1, 8, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_d8 = v12;
    func_0202b014(v12, 0x8e, 0x77, 2);
    v13 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0x10);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_dc = v13;
    func_0202b014(v13, 0x60, 0x63, 0xc);
    v14 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_e0 = v14;
    func_0202b014(v14, 0xa2, 0x63, 0xc);
    v15 = func_0202b024(1, &data_0210b2d8, -1, 8, 0x10);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_e4 = v15;
    func_0202b014(v15, 0x74, 0x54, 0xc);
    v16 = func_0202b024(1, &data_0210b2d8, -1, 0xb, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_e8 = v16;
    func_0202b014(v16, 0x8e, 0x54, 0xc);
    v17 = func_0202b024(1, &data_0210b2d8, -1, 0xd, 0x10);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_ec = v17;
    func_0202b014(v17, 0x74, 0x6c, 0xc);
    v18 = func_0202b024(1, &data_0210b2d8, -1, 0xd, 0);
    (*(struct Unk020312f0Y *) data_0210b1cc).mUnk_f0 = v18;
    func_0202b014(v18, 0x8e, 0x6c, 0xc);
}
