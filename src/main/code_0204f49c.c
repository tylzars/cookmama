#include "main/code_0204f49c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"
#include "main/code_0204f2b8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: frame, regs, order: 38 words differ (first +0x2c)
s32 func_0204faf0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v1;
    s32 v2;
    struct Unk0204faf0Z *v3;
    struct Unk0211399c *v4;
    s32 v5;
    s32 v6;
    struct Unk0204faf0X *v7;
    struct Unk0204faf0W *v8;
    s16 v9;
    s16 v10;
    s32 v11;
    s32 v12;
    u16 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    struct Unk021139dc *v19;
    u16 v20;
    struct Unk021139dc *v21;
    u16 v22;
    s32 v23;
    struct Unk0204faf0X *v24;
    struct Unk0204faf0W *v25;
    s16 v26;
    s16 v27;
    s32 v28;

    v1 = a1;
    v2 = a2;
    v3 = func_0202f368();
    v4 = func_0206e770();
    v5 = 0;
    if (v3->mUnk_28 == -1 && func_0202ac30((*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0], v5) != 0) {
        v3->mUnk_28 = a0;
        v3->mUnk_52 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_06;
        v3->mUnk_54 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_08;
        v3->mUnk_56 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a;
        func_0202ec14(0xb);
    }
    if (v3->mUnk_28 == a0) {
        if (v4->mUnk_04 == 1) {
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_06 = v4->mUnk_00;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_08 = v4->mUnk_02;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a = 0;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_48->mUnk_06 = -0x32;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_4c->mUnk_06 = -0x32;
            return 1;
        }
        v6 = a3 * a3;
        v7 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0];
        v8 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_38;
        v9 = v7->mUnk_08 - v8->mUnk_08;
        v10 = v7->mUnk_06 - v8->mUnk_06;
        if (v10 * v10 + v9 * v9 < v6) {
            if ((v3->mUnk_24 & 1) == 0) {
                for (v11 = 0; v11 < v3->mUnk_34; v11++) {
                    if (func_0204f98c((*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0],
                                      (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[v11 + 5], 0) != 0 &&
                        a0 != v11 + 5) {
                        v5 = 1;
                        break;
                    }
                }
            }
            if (v5 == 1) {
                v12 = a3 << 1;
                v13 = v12;
                v14 = 0;
                v15 = 0;
                v16 = 0;
                v17 = 1;
                do {
                    v18 = 1;
                    v19 = func_0206eab8();
                    v19->mUnk_00 = v19->mUnk_04 * v19->mUnk_00 + v19->mUnk_08;
                    if ((u16) v12 == 0) {
                        v20 = v19->mUnk_00 >> 0x10;
                    } else {
                        v20 = (u32) ((v19->mUnk_00 >> 0x10) * v13) >> 0x10;
                    }
                    (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_06 =
                        (*(struct Unk0204faf0S *) data_021105ec).mUnk_38->mUnk_06 - a3 + v20;
                    v21 = func_0206eab8();
                    v21->mUnk_00 = v21->mUnk_04 * v21->mUnk_00 + v21->mUnk_08;
                    if ((u16) v12 == 0) {
                        v22 = v21->mUnk_00 >> 0x10;
                    } else {
                        v22 = (u32) ((v21->mUnk_00 >> 0x10) * v13) >> 0x10;
                    }
                    v23 = 0;
                    (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_08 =
                        (*(struct Unk0204faf0S *) data_021105ec).mUnk_38->mUnk_08 - a3 + v22;
                    if (v3->mUnk_34 > 0) {
                        do {
                            if (func_0204f98c((*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0],
                                              (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[v23 + 5], 0) != 0 &&
                                a0 != v23 + 5) {
                                v18 = 0;
                                break;
                            }
                            v23++;
                        } while (v23 < v3->mUnk_34);
                    }
                    v24 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0];
                    v25 = (*(struct Unk0204faf0S *) data_021105ec).mUnk_38;
                    v26 = v24->mUnk_08 - v25->mUnk_08;
                    v27 = v24->mUnk_06 - v25->mUnk_06;
                    if (v27 * v27 + v26 * v26 < v6 && v18 == 1) {
                        break;
                    }
                    v28 = v14 + 1;
                    v14 = v28;
                } while (v28 < 0x2710);
                if (v14 == 0x2710) {
                    v3->mUnk_28 = -1;
                    func_0204f804();
                    (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_06 = v3->mUnk_52;
                    (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_08 = v3->mUnk_54;
                    (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a = v3->mUnk_56;
                    return 0;
                }
            }
            if (v3->mUnk_38[a0] == 0) {
                v3->mUnk_32 = v3->mUnk_32 + 1;
                v3->mUnk_36 = v3->mUnk_36 + 1;
            }
            if (v3->mUnk_32 >= v1) {
                v3->mUnk_24 = v3->mUnk_24 | v2;
                v3->mUnk_32 = 0;
            }
            if (a4 != 0) {
                func_0202ec14(a4);
            }
            if (a0 == 0) {
                (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a = 3;
            } else {
                (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a = 0x10;
            }
            v3->mUnk_38[a0] = 1;
        } else {
            v7->mUnk_06 = v3->mUnk_52;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_08 = v3->mUnk_54;
            (*(struct Unk0204faf0S *) data_021105ec).mUnk_00[a0]->mUnk_0a = v3->mUnk_56;
        }
        v3->mUnk_28 = -1;
        func_0204f804();
    }
    return 0;
}

void func_0204f9f4(void) {
    struct Unk0203058cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;

    v1 = func_0202f368();
    func_0206e764();
    v2 = v1->mUnk_24;
    if ((v2 & 8) != 0 && (v2 & 4) != 0) {
        for (v3 = 0; v3 < 3; v3++) {
            v4 = v3 + 0xf;
            if (func_0202bdf4(data_021105ec[v4]) != 0) {
                v5 = func_0206eab8();
                v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                    func_0202bfe4(data_021105ec[v4], 6);
                    v6 = func_0206eab8();
                    v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                    data_021105ec[v4]->mUnk_06 = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0204f98c(void *a0, void *a1, s32 a2) {
    struct Unk0202add4 b0;
    u8 b8[12];

    func_0202ae20(a0, &b0);
    func_0202ae20(a1, (struct Unk0202add4 *) b8);
    b0.mUnk_00 = b0.mUnk_00 + a2;
    b0.mUnk_04 = b0.mUnk_04 - a2;
    b0.mUnk_02 = b0.mUnk_02 + a2;
    b0.mUnk_06 = b0.mUnk_06 - a2;
    return func_0202add4(&b0, (struct Unk0202add4 *) b8);
}

void func_0204f804(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = ((struct Unk0204f804W *) func_0202f368())->mUnk_24;
    if ((v1 & 1) == 0) {
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 0xe6, 0x1e, 1);
        return;
    }
    if ((v1 & 2) == 0) {
        func_0202bfe4((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 8);
        func_0202bfe4((*(struct Unk0204f804X *) data_021105ec).mUnk_4c, 8);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 0xa0, 0x5f, 1);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_4c, 0x5c, 0x91, 1);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_50, 0x20, 0x5f, 1);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_54, 0x5c, 0x13, 1);
        return;
    }
    if ((v1 & 4) == 0) {
        v2 = 2;
        do {
            v3 = v2 + 0x12;
            v2++;
            (*(struct Unk0204f804X *) data_021105ec).mUnk_00[v3]->mUnk_06 = -0x32;
        } while (v2 < 4);
        func_0202bfe4((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 2);
        func_0202bfe4((*(struct Unk0204f804X *) data_021105ec).mUnk_4c, 0xa);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 0xb4, 0, 1);
        func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_4c, 0x82, 0x3c, 1);
        return;
    }
    (*(struct Unk0204f804X *) data_021105ec).mUnk_4c->mUnk_06 = -0x32;
    func_0202bfe4((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 8);
    func_0202b014((*(struct Unk0204f804X *) data_021105ec).mUnk_48, 0x14, 0xa2, 1);
}

void func_0204f73c(void) {
    struct Unk0204f73cZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v1->mUnk_30 = 1;
    v3 = v2->mUnk_14;
    if (v3 >= 0xd) {
        v3 = 0xc;
    }
    data_021102c8 = v3;
    if (v3 == 2) {
        data_021102c8 = 1;
    }
    func_0204f588();
    func_0204f49c();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0204f3d4, 0x10)->mUnk_30 = v1->mUnk_30;
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204f700;
    func_0202c1a0(1);
}

void func_0204f700(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x31; v1++) {
        data_0211031c.mUnk_00[v1] = 0;
    }
    func_0204f468();
}

// non-matching: size, frame: 4 bytes larger (0x17c vs 0x178); 31 words differ (first +0x0)
s32 func_0204f588(void) {
    struct Unk02083590 *v1;
    struct Unk0204f588Z *v2;
    struct Unk02043db4Z *v3;
    s32 v4;
    s32 v5;
    struct Unk0204f588Z b4;
    u8 b32[28];
    u8 b60[32];

    v1 = &data_02083590;
    v2 = &b4;
    v3 = func_0202f368();
    for (v4 = 5; v4 != 0; v4--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    if (v3->mUnk_30 == 0) {
        v1 = (struct Unk02083590 *) 0x2;
    } else {
        v1 = 0;
    }
    OS_SPrintf((char *) (b4.mUnk_00.mUnk_04 + 0x12), (char *) data_020ba858, (s32) v1);
    OS_SPrintf((char *) (b4.mUnk_00.mUnk_08 + 0x12), (char *) data_020ba868, (s32) v1);
    OS_SPrintf((char *) (b4.mUnk_00.mUnk_0c + 0x12), (char *) data_020ba878, (s32) v1);
    func_0202c490();
    func_0202c3c4();
    if (data_021102c8 != 0xb) {
        func_0202e4c4(&b4, 0);
    } else {
        func_0202e4c4(b60, 0);
    }
    if (v3->mUnk_30 == 0 || data_021102c8 == 0xb) {
        func_0202e4c4(b32, 0);
    }
    func_02038554();
    func_0202e404(0, 1, 5, 8, data_020ba888);
    if (v3->mUnk_30 != 0 && data_021102c8 != 0xb) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    } else {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    }
    v5 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v5;
    return v5;
}

// non-matching: size, frame: 20 bytes larger (0x100 vs 0xec); 37 words differ (first +0x0)
void func_0204f49c(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];

    func_0202f368();
    v1 = (s32) b0;
    for (v2 = 0xc; v2 != 0; v2--) {
        *(struct Unk0204f49cZ *) ((u8 *) v1) = *(struct Unk0204f49cZ *) ((u8 *) data_020835e4);
    }
    *(struct Unk0204f49cY *) ((u8 *) v1) = *(struct Unk0204f49cY *) ((u8 *) data_020835e4);
    func_020379c8((struct Unk020379c8 *) ((s32) b0), 0x18, *(s32 *) ((u8 *) &data_021102c8) + 0xa);
    if (*(s32 *) ((u8 *) &data_021102c8) == 0xb) {
        func_020379c8((struct Unk020379c8 *) ((s32) b40), 0x15, 0);
    } else {
        func_020379c8((struct Unk020379c8 *) ((s32) b40), 0x15, 1);
    }
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_021103e0));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02110448));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_02110518));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b160), (struct Unk020d34c4 *) ((s32) data_02110580));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_021104b0));
    func_020383bc(0);
    func_0202e38c(3);
}
