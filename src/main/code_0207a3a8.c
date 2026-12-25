#include "main/code_0207a3a8.h"
#include "code_020066a0.h"
#include "code_020084c8.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207aba8.h"

// non-matching: frame, regs, sched: 19 words differ (first +0x4)
void func_0207ab34(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = a3;
    v2 = (u32) * (u16 *) ((u8 *) a1) >> 3;
    v3 = v1 + a8;
    v4 = a1 + 0xc + (a2 + v1 * v2);
    v5 = a0 + (a4 + a5 * a6);
    if (v1 >= v3) {
        return;
    }
    do {
        MI_CpuCopy8((void *) v4, (void *) v5, a7);
        v1++;
        v4 += v2;
        v5 += a6;
    } while (v1 < v3);
}

// non-matching: regs, order: 9 words differ (first +0x10)
void func_0207aab4(s32 a0, struct Unk0207a8f4 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0207aab4 *v5;
    s32 v6;

    v1 = a3;
    v2 = a1->mUnk_00 >> 3;
    v3 = v1 + a8;
    v4 = a7 << 1;
    v5 = &a1->mUnk_0c[a2 + v1 * v2];
    v6 = a0 + (a4 + a5 * a6 << 1);
    if (v1 >= v3) {
        return;
    }
    do {
        MIi_CpuCopy16(v5, (void *) v6, v4);
        v1++;
        v5 = (struct Unk0207aab4 *) ((u8 *) v5 + (v2 << 1));
        v6 += a6 << 1;
    } while (v1 < v3);
}

void func_0207aa4c(s32 a0, void *a1, struct Unk0207ae64 *a2, s32 *a3, struct Unk0207ae64B *a4, void *a5) {
    if (a3 != 0 && a1 != 0) {
        func_0207af10(a0, a3, a1, a5);
    }
    if (a2 != 0) {
        func_0207ae64(a0, a2, a4);
    }
    if (a1 == 0) {
        return;
    }
    func_0207ad98(a0, a1);
}

// non-matching: sched: 2 words differ (first +0x38)
void func_0207a9cc(s32 a0, struct Unk0207a9cc *a1, struct Unk0207ae64 *a2, s32 *a3, struct Unk0207ae64B *a4, void *a5,
                   s32 a6, s32 a7) {
    struct Unk0207ae64 *v1;

    v1 = a2;
    a2 = (struct Unk0207ae64 *) (a1->mUnk_04 != 0);
    func_0207acf8(a0, a1->mUnk_06, a2, a1->mUnk_00, a1->mUnk_02, a6, a7);
    func_0207aa4c(a0, a1, v1, a3, a4, a5);
}

void func_0207a8f4(u16 *a0, struct Unk0207a8f4 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 v1;

    v1 = a1->mUnk_06;
    switch (v1) {
        case 0:
            func_0207aba8(a0, (struct Unk0207aba8B *) a1, a2, a3, a4, a5, a6, a7, a8);
            break;
        case 1:
            func_0207ab34((s32) a0, (s32) a1, a2, a3, a4, a5, a6, a7, a8);
            break;
        case 2:
            func_0207aab4((s32) a0, a1, a2, a3, a4, a5, a6, a7, a8);
            break;
    }
}

// non-matching: regs, sched: 34 words differ (first +0x24)
void func_0207a688(struct Unk0207a688 *a0, struct Unk0207a688B *a1, u32 a2, s32 a3, struct Unk0207a688C *a4) {
    s32 v1;
    s32 v2;
    s32 v3;
    u32 v4;
    s32 v5;
    s32 v6;
    u16 v7;
    u16 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 (*v14)();
    u16 v15;
    s32 v16;

    v1 = a0->mUnk_00 & 0xc000c000;
    v2 = (u32) (v1 & 0xc0000000) >> 0x1e;
    v3 = (v1 & 0xc000) >> 0xe;
    v4 = (u32) (a0->mUnk_04 << 0x16) >> 0x16 << 0x10;
    a4->mUnk_10 = ((struct Unk02084d0c *) data_02084d0c)[v3].mUnk_00[v2];
    a4->mUnk_14 = ((struct Unk02084cf4 *) data_02084cf4)[v3].mUnk_00[v2];
    v5 = a1->mUnk_14;
    v6 = v4 >> 0x10;
    if (v5 == 0) {
        *(volatile s32 *) 0x40004a8 = (a2 >> 3) | (a1->mUnk_08 << 0x1a) | 0x40000000 | (a1->mUnk_00 << 0x14) |
                                      (a1->mUnk_04 << 0x17) | (a1->mUnk_10 << 0x1d);
        if (a1->mUnk_08 == 4) {
            v6 = (u16) (v6 >> 1);
        }
        a4->mUnk_00 = (v6 & (data_02084d2c[a1->mUnk_00] - 1)) << 0xf;
        a4->mUnk_04 = v6 >> a1->mUnk_00 << 0xf;
    } else {
        v7 = v3;
        v8 = v2;
        *(volatile s32 *) 0x40004a8 = (a1->mUnk_08 << 0x1a) | (u32) (a2 + (v6 << ((v5 & 0x700000) >> 0x14) + 5)) >> 3 |
                                      0x40000000 | (data_02084d4c[v7].mUnk_00[v8] << 0x14) |
                                      (data_02084d7c[v7].mUnk_00[v8] << 0x17) | (a1->mUnk_10 << 0x1d);
        a4->mUnk_00 = 0;
        a4->mUnk_04 = 0;
    }
    a4->mUnk_08 = a4->mUnk_00 + (a4->mUnk_10 << 0xc);
    a4->mUnk_0c = a4->mUnk_04 + (a4->mUnk_14 << 0xc);
    v9 = a0->mUnk_00;
    v10 = (u32) (v9 << 3) >> 0x1f;
    v11 = (u32) (v9 << 2) >> 0x1f;
    if (v10 != 0) {
        v12 = a4->mUnk_00;
        a4->mUnk_00 = a4->mUnk_08;
        a4->mUnk_08 = v12;
    }
    if (v11 != 0) {
        v13 = a4->mUnk_04;
        a4->mUnk_04 = a4->mUnk_0c;
        a4->mUnk_0c = v13;
    }
    v14 = data_021174e4;
    if (v14 != 0) {
        v14(a4, &a4->mUnk_04, &a4->mUnk_08, &a4->mUnk_0c, v10, v11);
    }
    v15 = (u32) (a0->mUnk_04 << 0x10) >> 0x1c;
    v16 = data_02084d24[(u32) (a0->mUnk_00 << 0x12) >> 0x1f];
    *(volatile s32 *) 0x40004ac = (u32) (a3 + (a1->mUnk_0c != 0 ? v15 << 9
                                               : v16 == 4       ? 0
                                                                : v15 << 5)) >>
                                  4 - (v16 == 2);
}

void func_0207a678(s32 a0) {
    data_021174e0 = a0;
}

void func_0207a664(void) {
    data_021174e8 = 0;
}

s32 func_0207a654(s32 a0) {
    data_020c2b30 = a0;
    return a0;
}

s32 func_0207a644(void) {
    return data_020c2b30;
}

// non-matching: frame, pool, regs, order: 86 words differ (first +0x0)
void func_0207a3a8(s32 a0, s32 a1, s32 a2, void *a3, struct Unk0207a688B *a4, s32 a5, s32 a6) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u8 b4[24];

    func_0207a688(a3, a4, a5, a6, (struct Unk0207a688C *) ((s32) b4));
    v1 = *(s32 *) ((u8 *) a3);
    v2 = v1 & 0x300;
    if (v2 != 0x100 && v2 != 0x300) {
        v2 |= v1 & 0x30000000;
    }
    if (v2 == 0x300) {
        v3 = v1 & 0xc000c000;
        v4 = (v3 & 0xc000) >> 0xe;
        v5 = *(s32 *) ((u8 *) &data_021174e0);
        v6 = (v4 << 3) + (s32) data_02084d0c;
        v7 = *(u16 *) ((u8 *) v6 + ((u32) (v3 & 0xc0000000) >> 0x1e << 1));
        v8 = *(u16 *) ((u8 *) data_02084cf4 + ((u32) (v3 & 0xc0000000) >> 0x1e << 1) + (v4 << 3));
        switch (v5) {
            case 0:
                break;
            default:
                v9 = *(s32 *) ((u8 *) &data_021174e8);
                break;
        }
        *(volatile s32 *) 0x4000470 = a0 + (v7 >> 1) << 0xc;
        v6 = v5 != 0 ? v9 + (a2 << 0xc) : a2 << 0xc;
        *(volatile s32 *) 0x4000470 = a1 + (v8 >> 1) << 0xc;
        *(volatile s32 *) 0x4000470 = v6;
    } else {
        v1 = *(s32 *) ((u8 *) &data_021174e0) != 0 ? *(s32 *) ((u8 *) &data_021174e8) + (a2 << 0xc) : a2 << 0xc;
        *(volatile s32 *) 0x4000470 = a0 << 0xc;
        *(volatile s32 *) 0x4000470 = a1 << 0xc;
        *(volatile s32 *) 0x4000470 = v1;
    }
    v10 = *(s32 *) ((u8 *) b4 + 0x14);
    *(volatile s32 *) 0x400046c = *(s32 *) ((u8 *) b4 + 0x10) << 0xc;
    *(volatile s32 *) 0x400046c = v10 << 0xc;
    *(volatile s32 *) 0x400046c = 0x1000;
    *(volatile s32 *) 0x4000500 = 1;
    *(volatile s32 *) 0x4000488 =
        (u16) (*(s32 *) ((u8 *) b4) << 8 >> 0x10) | (u16) (*(s32 *) ((u8 *) b4 + 0xc) << 8 >> 0x10) << 0x10;
    *(volatile s32 *) 0x4000490 = 0x10000;
    *(volatile s32 *) 0x4000488 =
        (u16) (*(s32 *) ((u8 *) b4 + 8) << 8 >> 0x10) | (u16) (*(s32 *) ((u8 *) b4 + 0xc) << 8 >> 0x10) << 0x10;
    *(volatile s32 *) 0x4000490 = 0x10040;
    *(volatile s32 *) 0x4000488 =
        (u16) (*(s32 *) ((u8 *) b4 + 8) << 8 >> 0x10) | (u16) (*(s32 *) ((u8 *) b4 + 4) << 8 >> 0x10) << 0x10;
    *(volatile s32 *) 0x4000490 = 0x40;
    *(volatile s32 *) 0x4000488 =
        (u16) (*(s32 *) ((u8 *) b4) << 8 >> 0x10) | (u16) (*(s32 *) ((u8 *) b4 + 4) << 8 >> 0x10) << 0x10;
    *(volatile s32 *) 0x4000490 = 0;
    *(volatile s32 *) 0x4000504 = 0;
    if (*(s32 *) ((u8 *) &data_021174e0) == 0) {
        return;
    }
    *(s32 *) ((u8 *) &data_021174e8) += *(s32 *) ((u8 *) &data_020c2b30);
}
