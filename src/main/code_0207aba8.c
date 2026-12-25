#include "main/code_0207aba8.h"
#include "cell_transfer_state.h"
#include "code_02000f2c.h"
#include "code_020010ac.h"
#include "code_02001230.h"
#include "code_02002bc8.h"
#include "code_02002c38.h"
#include "code_02002cac.h"
#include "code_02002d9c.h"
#include "code_020066a0.h"
#include "code_0200c800.h"
#include "code_02078f20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207b7cc.h"
#include "main/code_0207c4a0.h"

void func_0207b760(void) {
    struct Unk0202e848 *v1;

    v1 = data_021174f0;
    if (v1->mUnk_00->mUnk_14 == 0) {
        *(volatile s32 *) 0x4000440 = 0;
        *(volatile s32 *) 0x4000448 = 1;
        *(volatile s32 *) 0x4000440 = 1;
    } else {
        v1->mUnk_10 = 0;
        data_021174f0->mUnk_2c = 0;
        data_021174f0->mUnk_28 = 0;
    }
    data_021174f0 = 0;
}

// non-matching: order: 6 words differ (first +0x64)
void func_0207b690(struct Unk0207bd88X *a0) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    s32 (*v3)();
    s32 v4;
    s32 (*v5)();

    v1 = data_021174f0;
    v2 = v1->mUnk_00;
    if (v2->mUnk_10 == 0) {
        return;
    }
    v1->mUnk_30 = 1;
    v3 = v2->mUnk_18;
    if (v3 != 0) {
        v3(data_021174f0, a0);
    }
    if (data_021174f0->mUnk_30 != 0) {
        v4 = v2->mUnk_14;
        switch (v4) {
            case 0:
                func_0207ba54(v2, a0);
                break;
            case 1:
            case 2:
                func_0207bd88(v2, a0);
                break;
        }
    }
    v5 = v2->mUnk_1c;
    if (v5 == 0) {
        return;
    }
    v5(data_021174f0, a0);
}

// non-matching: regs, order: 19 words differ (first +0x10)
void func_0207b59c(struct Unk0207bd88X *a0, s32 a1) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    s32 (*v3)();
    s32 v4;
    struct Unk0207a390 *v5;
    s32 v6;
    s32 (*v7)();

    v1 = data_021174f0;
    v2 = v1->mUnk_00;
    if (v2->mUnk_10 == 0) {
        return;
    }
    v1->mUnk_30 = 1;
    v3 = v2->mUnk_18;
    if (v3 != 0) {
        v3(data_021174f0, a0, &data_021174f0);
    }
    if (data_021174f0->mUnk_30 != 0) {
        if (a1 != -1) {
            v4 = v2->mUnk_14;
            v5 = (struct Unk0207a390 *) NNSi_G2dGetCellTransferState(a1);
            v5->mUnk_20 = (v5->mUnk_20 & ~(1 << v4)) | (1 << v4);
        }
        v6 = v2->mUnk_14;
        switch (v6) {
            case 0:
                func_0207ba54(v2, a0);
                break;
            case 1:
            case 2:
                func_0207bd88(v2, a0);
                break;
        }
    }
    v7 = v2->mUnk_1c;
    if (v7 == 0) {
        return;
    }
    v7(data_021174f0, a0);
}

// non-matching: regs: 8 words differ (first +0x8)
struct Unk0207b544 *func_0207b544(u8 *a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = (s32) a0;
    v2 = 0;
    do {
        v3 = *(u16 *) ((u8 *) v1);
        if (a1 <= v3 && a2 <= *(u16 *) ((u8 *) v1 + 2)) {
            return (struct Unk0207b544 *) ((s32) a0 + v2 * 6);
        }
        v2++;
        v1 += 6;
    } while (v2 < 4);
    return (struct Unk0207b544 *) ((s32) a0 + 0x12);
}

void func_0207b500(struct Unk02084dac *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_00[*(volatile s32 *) 0x4000000 & 7];
    v2 = (*(volatile s32 *) 0x4000000 & 8) != 0;
    v3 = v2 != 0;
    if (v1 >= 8) {
        v1 -= 8;
    }
    GX_SetGraphicsMode(1, v1, v3);
}

void func_0207b4d8(struct Unk02084dac *a0) {
    s32 v1;

    v1 = a0->mUnk_00[*(volatile s32 *) 0x4001000 & 7];
    if (v1 >= 8) {
        v1 -= 8;
    }
    GXS_SetGraphicsMode(v1);
}

// non-matching: size, frame: 48 bytes larger (0x170 vs 0x140); 53 words differ (first +0x4)
void func_0207b398(s32 a0, struct Unk0207b398 *a1, struct Unk0207b398B *a2) {
    s32 v1;
    s32 (*v2)();
    s32 (*v3)();
    s32 (*v4)();
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    u16 *v10;
    s32 v11;
    s32 v12;

    v1 = a0 << 0xd;
    DC_FlushRange(a1->mUnk_0c, a1->mUnk_08);
    if (a0 <= 3) {
        v2 = (s32(*)()) GX_BeginLoadBGExtPltt;
        v3 = (s32(*)()) GX_EndLoadBGExtPltt;
        v4 = (s32(*)()) GX_LoadBGExtPltt;
    } else {
        v2 = (s32(*)()) func_02002cac;
        v3 = (s32(*)()) func_02002bec;
        v1 -= 0x8000;
        v4 = (s32(*)()) GXS_LoadBGExtPltt;
    }
    if (a2) {
        v5 = a1->mUnk_00;
        switch (v5) {
            case 3:
                v6 = 0x20;
                break;
            case 4:
                v6 = 0x200;
                break;
            default:
                v6 = 0;
                break;
        }
        v7 = a2->mUnk_00;
        v8 = 0;
        v9 = v7;
        if (v7 <= 0) {
            return;
        }
        do {
            v10 = a2->mUnk_04;
            v11 = (s32) a1->mUnk_0c;
            v12 = v10[v8];
            v2(v11, v8 << 1, v10);
            v4(v11 + v6 * v8, v1 + v6 * v12, v6);
            v3();
            v8++;
        } while (v8 < v9);
        return;
    }
    v2();
    v4(a1->mUnk_0c, v1, a1->mUnk_08);
    v3();
}

// non-matching: size, frame: 24 bytes larger (0xec vs 0xd4); 42 words differ (first +0x0)
void func_0207b2c4(s32 a0, struct Unk0207b2c4 *a1, struct Unk0207b2c4B *a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    DC_FlushRange((void *) a1->mUnk_0c, a1->mUnk_08);
    v1 = a0 <= 3 ? 0x5000000 : 0x5000400;
    if (a2) {
        v2 = a1->mUnk_00;
        switch (v2) {
            case 3:
                v3 = 0x20;
                break;
            case 4:
                v3 = 0x200;
                break;
            default:
                v3 = 0;
                break;
        }
        v4 = a2->mUnk_00;
        v5 = 0;
        if (v4 <= 0) {
            return;
        }
        do {
            MI_DmaCopy16(GXi_DmaId, (void *) (v3 * v5 + a1->mUnk_0c), (void *) (v1 + v3 * a2->mUnk_04[v5]), v3);
            v5++;
        } while (v5 < v4);
        return;
    }
    MI_DmaCopy16(GXi_DmaId, (void *) a1->mUnk_0c, (void *) v1, a1->mUnk_08);
}

s32 func_0207b298(s32 a0) {
    s32 v1;

    v1 = *(u16 *) ((u8 *) data_02084dbc + (a0 << 1));
    if (v1 == 0) {
        return a0;
    }
    if ((*(u16 *) ((u8 *) v1 + 0x4000000) & 0x2000) != 0) {
        a0 += 2;
    }
    return a0;
}

// non-matching: regs, order: 6 words differ (first +0x1c)
void func_0207b1f0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v1;
    s32 v2;
    s32 v3;
    u16 *v4;

    v1 = a0 & 3;
    v2 = 0;
    if (a0 <= 3) {
        v3 = GetBgExtPlttVramBanks();
        if (v3 != 0x20 && v3 != 0x10 && v3 != 0x60) {
            v2 = 1;
        }
        func_0207b500((struct Unk02084dac *) (&data_02084e24[v1]));
    } else {
        func_0207b4d8((struct Unk02084dac *) (&data_02084e24[v1]));
    }
    v4 = data_02084e5c[a0];
    *v4 = (*v4 & 0x43) | (u16) ((a1 << 0xe) | (a3 << 8) | (a4 << 2) | (v2 << 0xd) | (a2 << 7));
}

// non-matching: order: 2 words differ (first +0x28)
void func_0207b168(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u16 *v1;

    if (a0 <= 3) {
        func_0207b500((struct Unk02084dac *) (&data_02084dcc[a0 - 2]));
    } else {
        func_0207b4d8((struct Unk02084dac *) (&data_02084dcc[a0 - 6]));
    }
    v1 = data_02084e5c[a0];
    *v1 = (*v1 & 0x43) | (u16) ((a1 << 0xe) | (a3 << 8) | (a4 << 2) | (a2 << 0xd));
}

// non-matching: order: 2 words differ (first +0x28)
void func_0207b0e0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u16 *v1;

    if (a0 <= 3) {
        func_0207b500((struct Unk02084dac *) (&data_02084dac[a0 - 2]));
    } else {
        func_0207b4d8((struct Unk02084dac *) (&data_02084dac[a0 - 6]));
    }
    v1 = data_02084e5c[a0];
    *v1 = (*v1 & 0x43) | (u16) ((a1 << 0xe) | (a3 << 8) | (a4 << 2) | (a2 << 0xd));
}

void func_0207b094(s32 a0, struct Unk0207ae64 *a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    func_0207b1f0(a0, func_0207b544(data_02084e0c, a2, a3)->mUnk_04, (s32) a1, a4, a5);
}

void func_0207b048(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    func_0207b168(a0, func_0207b544(data_02084df4, a1, a2)->mUnk_04, data_021174ec, a3, a4);
}

void func_0207affc(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    func_0207b0e0(a0, func_0207b544(data_02084ddc, a1, a2)->mUnk_04, data_021174ec, a3, a4);
}

void func_0207afb0(s32 a0, s32 a1, void *a2, void *a3) {
    if (a1 != 0) {
        func_0207b398(func_0207b298(a0), a2, a3);
        return;
    }
    func_0207b2c4(a0, a2, a3);
}

void func_0207af10(s32 a0, s32 *a1, struct Unk0207af10B *a2, void *a3) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a2->mUnk_06;
    if (v1 == 0 && a2->mUnk_04 == 1) {
        v2 =
            a0 <= 3 ? (*(volatile s32 *) 0x4000000 & 0x40000000) != 0 : (*(volatile s32 *) 0x4001000 & 0x40000000) != 0;
        func_0207afb0(a0, v2, a1, a3);
        return;
    }
    v3 = *a1 != 3 && v1 != 1;
    func_0207afb0(a0, v3, a1, a3);
}

// non-matching: size, frame: 8 bytes larger (0xb4 vs 0xac); 27 words differ (first +0x0)
void func_0207ae64(s32 a0, struct Unk0207ae64 *a1, struct Unk0207ae64B *a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    void *v6;
    s32 v7;

    v1 = 0;
    if (a2) {
        v2 = a2->mUnk_02 * a2->mUnk_04;
        v3 = a1->mUnk_04 == 4 ? 0x40 : 0x20;
        v1 = v2 * v3;
    }
    DC_FlushRange(a1->mUnk_14, a1->mUnk_10);
    v4 = a1->mUnk_10;
    v5 = *data_02084e5c[a0];
    v6 = a1->mUnk_14;
    if (a0 > 3) {
        v7 = 0x6200000;
    }
    if (a0 <= 3) {
        v7 = ((u32) (*(volatile s32 *) 0x4000000 & 0x7000000) >> 0x18 << 0x10) + 0x6000000;
    }
    MI_DmaCopy16(GXi_DmaId, v6, (void *) (((v5 & 0x3c) >> 2 << 0xe) + v7 + v1), v4);
}

// non-matching: frame, regs, order: 27 words differ (first +0x14)
void func_0207ad98(s32 a0, struct Unk0207a8f4 *a1) {
    s32 v1;
    s32 v2;
    u16 *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 b20;
    s32 b24;

    v1 = *data_02084e5c[a0];
    if (a0 > 3) {
        v2 = 0x6200000;
    }
    if (a0 <= 3) {
        v2 = ((u32) (*(volatile s32 *) 0x4000000 & 0x38000000) >> 0x1b << 0x10) + 0x6000000;
    }
    v3 = (u16 *) (((v1 & 0x1f00) >> 8 << 0xb) + v2);
    v4 = a1->mUnk_00 >> 3;
    v5 = a1->mUnk_02 >> 3;
    func_0207c4a0(&b20, &b24, a0);
    v6 = b20;
    v7 = a1->mUnk_08;
    if (v6 <= v4) {
        v4 = v6;
    }
    v8 = b24;
    if (v8 <= v5) {
        v5 = v8;
    }
    DC_FlushRange(&a1->mUnk_0c[0], v7);
    func_0207a8f4(v3, a1, 0, 0, 0, 0, b20, v4, v5);
}

void func_0207acf8(s32 a0, s32 a1, struct Unk0207ae64 *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    switch (a1) {
        case 0:
            func_0207b094(a0, a2, a3, a4, a5, a6);
            break;
        case 1:
            func_0207b048(a0, a3, a4, a5, a6);
            break;
        case 2:
            func_0207affc(a0, a3, a4, a5, a6);
            break;
    }
}

// non-matching: regs: 8 words differ (first +0x90)
void func_0207aba8(u16 *a0, struct Unk0207aba8B *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    u16 *v1;
    s32 v2;
    u32 v3;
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

    v1 = &a1->mUnk_0c;
    v2 = a3 + a8;
    v3 = a1->mUnk_00;
    a4 = a4;
    v4 = v2;
    v5 = a5;
    v6 = a2 + a7;
    v7 = v3 >> 3;
    if (a3 >= v2) {
        return;
    }
    v8 = v7 << 5;
    v9 = a6 << 5;
    do {
        v10 = a2;
        v11 = a4;
        if (a2 < v6) {
            v12 = a3 / 0x20 * v8;
            v13 = v5 / 0x20 * v9;
            v14 = v5;
            do {
                a0[v11 % 0x20 + ((v14 % 0x20 << 5) + (v13 + (v11 / 0x20 << 0xa)))] =
                    v1[v10 % 0x20 + ((a3 % 0x20 << 5) + (v12 + (v10 / 0x20 << 0xa)))];
                v10++;
                v11++;
            } while (v10 < v6);
        }
        a3++;
        v15 = v4;
        v5++;
    } while (a3 < v15);
}
