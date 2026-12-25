#include "main/code_0204d404.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204c744.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0204ddb8(void) {
    struct Unk0204ddb8Z *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = v1->mUnk_1c;
    if (v2 % 3 != 0) {
        return;
    }
    v3 = data_0211031c.mUnk_00[v1->mUnk_1e];
    v3->mUnk_1a = v3->mUnk_1a - 1;
    if (data_020ba808[data_021102c8].mUnk_00 == 1) {
        v4 = data_0211031c.mUnk_00[v1->mUnk_1e + 3];
        v4->mUnk_1a = v4->mUnk_1a - 1;
    }
    if (data_0211031c.mUnk_00[v1->mUnk_1e]->mUnk_1a == 0) {
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 8 bytes smaller (0x20c vs 0x214); 36 words differ (first +0x14)
void func_0204dba4(void) {
    struct Unk0204dba4Z *v1;
    s32 v2;
    struct Unk021102cc *v3;
    struct Unk0207c53c *v4;
    struct Unk0211031c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    u16 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    u16 v13;
    s32 v14;
    s32 v15;
    struct Unk0210bc6c *v16;
    s32 v17;

    v1 = func_0202f368();
    v2 = v1->mUnk_26;
    if (v2 < 0) {
        v2 = -v2;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 < 0x14) {
        v3 = data_021102cc;
        v4 = data_0207c53c;
        v5 = &data_0211031c;
        for (v6 = 0; v6 < 0xa; v6++) {
            v3[v6].mUnk_06 = v3[v6].mUnk_06 + 2;
            if (v1->mUnk_24 == 0) {
                v7 = v3[v6].mUnk_04;
                v8 = v7 - v2 * 0x64;
                if (v8 >= 0) {
                    v9 = v8;
                } else {
                    v9 = 0xffff - v7;
                }
                v3[v6].mUnk_04 = v9;
                v10 = (s16) v3[v6].mUnk_06 * (s16) v4->mUnk_00[(v3[v6].mUnk_04 >> 4 << 1) + 1];
                v3[v6].mUnk_00->mUnk_06 = v10 / 0x1000 + 0x80;
                v11 = (s16) v3[v6].mUnk_06 * (s16) * (s16 *) ((u8 *) v4 + (v3[v6].mUnk_04 >> 4 << 2));
                v3[v6].mUnk_00->mUnk_08 = v11 / 0x1000 + 0x60;
            } else {
                v12 = v2 * 0x64 + v3[v6].mUnk_04;
                if (v12 <= 0xffff) {
                    v13 = v12;
                } else {
                    v13 = v12 + 0xffff0001;
                }
                v3[v6].mUnk_04 = v13;
                v14 = (s16) v3[v6].mUnk_06 * (s16) v4->mUnk_00[(v3[v6].mUnk_04 >> 4 << 1) + 1];
                v3[v6].mUnk_00->mUnk_06 = v14 / 0x1000 + 0x80;
                v15 = (s16) v3[v6].mUnk_06 * (s16) * (s16 *) ((u8 *) v4 + (v3[v6].mUnk_04 >> 4 << 2));
                v3[v6].mUnk_00->mUnk_08 = v15 / 0x1000 + 0x60;
            }
            if (v1->mUnk_2c == 0) {
                v16 = v3[v6].mUnk_00;
                v17 = v6 + 0x12;
                func_0202b014(v5->mUnk_00[v17], v16->mUnk_06, v16->mUnk_08, (s16) (v16->mUnk_0a + 1));
                v5->mUnk_00[v17]->mUnk_10 = v3[v6].mUnk_04;
            }
        }
        return;
    }
    v1->mUnk_10 = 1;
}

// non-matching: size: 8 bytes smaller (0x170 vs 0x178); 33 words differ (first +0x8)
s32 func_0204da2c(void) {
    struct Unk02032464Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0211031c *v4;
    s32 v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;
    struct Unk021139dc *v8;
    s32 v9;
    struct Unk021139dc *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    s16 v13;
    s16 v14;
    s32 v15;

    v1 = func_0202f368();
    v2 = v1->mUnk_32;
    v3 = 0;
    if (v2 < 0) {
        return v2;
    }
    v4 = &data_0211031c;
    do {
        v5 = v3 + 7;
        if (func_0202bdf4(v4->mUnk_00[v5]) != 0) {
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            if ((u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                v7 = func_0206eab8();
                v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
                func_0202bfe4(v4->mUnk_00[v5], (u16) (v7->mUnk_00 >> 0x10 >> 0xf));
                do {
                    v8 = func_0206eab8();
                    v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
                    v9 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 0x8c) >> 0x10) + 0x3a;
                    v10 = func_0206eab8();
                    v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
                    v11 = (u32) ((v10->mUnk_00 >> 0x10) * 0x8c) >> 0x10;
                    v4->mUnk_00[v5]->mUnk_06 = v9;
                    v4->mUnk_00[v5]->mUnk_08 = (u16) v11 + 0x1a;
                    v12 = v4->mUnk_00[v5];
                    v13 = v12->mUnk_08 - 0x60;
                    v14 = v12->mUnk_06 - 0x80;
                } while (v14 * v14 + v13 * v13 > 0x1081);
            }
        }
        v15 = v1->mUnk_32;
        v3++;
    } while (v3 <= v15);
    return v15;
}

void func_0204d9e8(void) {
    struct Unk0204d9e8Z *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (v1->mUnk_30 == 0) {
        func_0204da2c();
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204d90c(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk0210b878B *v4;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_021100c8 = v2;
    v3 = v2->mUnk_14;
    if (v3 >= 6) {
        v3 = 5;
    }
    data_021100d0 = v3;
    if (v2->mUnk_16 == 4) {
        data_021100d0 = 3;
    }
    v4 = &v2->mUnk_30;
    data_021100cc = v4;
    v4->mUnk_01 = 7;
    func_0204d828();
    func_0204d77c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0204d630, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204d8d0;
    func_0202c1a0(1);
}

void func_0204d8d0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0xb; v1++) {
        (*(struct Unk021100fc *) data_021100fc).mUnk_00[v1] = 0;
    }
    func_0204d748();
}

s32 func_0204d828(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0204d828Z *) ((u8 *) b4) = *(struct Unk0204d828Z *) ((u8 *) data_020834b8);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020ba508));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xc4 vs 0xac); 24 words differ (first +0x0)
void func_0204d77c(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020834f0.mUnk_00;
    }
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_020ba4d0[data_021100d0].mUnk_00);
    func_0202e0b8(&b0, &data_02110128);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_02110190);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_021101f8);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_02110260);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0204d748(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02110128;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0204d630(void) {
    s32 v4;
    struct Unk021100d4 *v5;
    struct Unk0204d630Z *v1;
    s32 v3;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    func_0204d5ec();
    func_0204d404();
    v3 = ((struct Unk020ba4cc *) data_020ba4cc)[data_021100d0].mUnk_00;
    v4 = 0;
    if (v3 > 0) {
        v5 = (struct Unk021100d4 *) data_021100d4;
        do {
            v5->mUnk_0c = 0;
            v5->mUnk_0e = 0;
            v5->mUnk_10 = 0;
            v5->mUnk_00 = 0;
            v4++;
            v5->mUnk_0a = 0;
            v5++;
        } while (v4 < v3);
    }
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    v1->mUnk_30 = 0;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    if (v2->mUnk_16 != 4) {
        func_02038394(data_020ba4d4[data_021100d0].mUnk_00);
    } else {
        func_02038394(0x1324);
    }
    func_0206d550(0x2d, ((struct Unk020ba4ce *) data_020ba4ce)[data_021100d0].mUnk_00);
    v1->mUnk_00 = (s32(*)()) func_0204d600;
}

void func_0204d600(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0204cec4;
}

s32 func_0204d5ec(void) {
    return func_02019b4c(data_02110260);
}

// non-matching: regs, order: 30 words differ (first +0x40)
void func_0204d404(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    func_0202f368();
    v1 = 0;
    v2 = ((struct Unk0204d404Z *) data_020ba4cc)[data_021100d0].mUnk_00;
    v3 = (s16) (0x60 - (v2 - 1) * 0x19);
    if (v2 > 0) {
        v4 = 0;
        v5 = 0;
        v6 = 0x10;
        do {
            v7 = v1 + 8;
            (*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v7] = func_0202b024(1, &data_02110190, v4, -1, v4);
            func_0202b014((*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v7], 0x80, (s16) v3, (s16) (0x14 - v1 * 2));
            (*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v1] = func_0202b024(1, &data_02110190, v6, -1, v5);
            func_0202b014((*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v1], 0x80, (s16) v3, (s16) (0x13 - v1 * 2));
            v1++;
            v3 += 0x28;
        } while (v1 < ((struct Unk0204d404Z *) data_020ba4cc)[data_021100d0].mUnk_00);
    }
    v8 = func_0202b024(1, &data_02110128, 0, -1, 0);
    (*(struct Unk0204d404Y *) data_021100fc).mUnk_28 = v8;
    func_0202b014(v8, 0x80, 0x60, 0x1e);
    v9 = 0;
    v10 = 1;
    do {
        if (v9 % 2 == 0) {
            v11 = 0;
        } else {
            v11 = 0x10;
        }
        v12 = v9 + 2;
        (*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v12] = func_0202b024(1, &data_02110128, 1, -1, v11);
        func_0202b014((*(struct Unk0204d404Y *) data_021100fc).mUnk_00[v12], -0x64, 0x60, 0x1e);
        v9++;
    } while (v9 < 6);
}
