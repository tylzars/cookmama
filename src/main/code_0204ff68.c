#include "main/code_0204ff68.h"
#include "code_020084c8.h"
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
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204f49c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02050a1c(void) {
    struct Unk0203058cZ *v1;
    s32 v2;
    struct Unk02050a1cZ *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    if (func_0202bdf4(((struct Unk02050a1cX *) data_021108c4)[v1->mUnk_24].mUnk_00) == 0) {
        return;
    }
    v2 = v1->mUnk_24 * 0x14;
    v3 = *(struct Unk02050a1cZ **) ((u8 *) data_021108c4 + v2);
    v4 = v3->mUnk_06;
    v5 = v3->mUnk_08;
    func_0202b1a0((struct Unk0206dd7c **) ((u8 *) data_021108c4 + v2));
    v6 = v1->mUnk_24 * 0x14;
    v6 = *(s32 *) ((u8 *) data_021108d0 + v6) == 0 ? 5 : 1;
    ((struct Unk02050a1cX *) data_021108c4)[v1->mUnk_24].mUnk_00 = func_0202b024(3, data_021109cc, v6, -1, 0);
    func_0202b014(((struct Unk02050a1cX *) data_021108c4)[v1->mUnk_24].mUnk_00, v4, v5, 1);
    v1->mUnk_10 = 1;
}

void func_0205094c(void) {
    struct Unk0205094cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210b878B *v5;
    s32 v6;
    struct Unk021108c4 *v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    v3 = v1->mUnk_30;
    if (v3 == v2) {
        v5 = data_021108b8;
        if (v5->mUnk_01 - 1 <= v5->mUnk_00) {
            v5->mUnk_04 = 2;
        }
        v4 = 0;
    } else if (v3 >= v2 / 2) {
        v4 = 1;
        data_021108b8->mUnk_04 = v4;
    } else {
        v4 = 2;
        data_021108b8->mUnk_04 = 1;
    }
    func_0203773c(v4);
    v6 = 0;
    if (v1->mUnk_2c > 0) {
        v7 = data_021108c4;
        do {
            v6++;
            if ((v7->mUnk_10 & 1) == 0) {
                v7->mUnk_00->mUnk_1a = 0x1f;
            }
            v7++;
        } while (v6 < v1->mUnk_2c);
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02050918;
}

void func_02050918(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02050870(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 2) {
        v2 = 1;
    }
    data_021105e8 = v2;
    func_0205078c();
    func_020506d0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02050584, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02050834;
    func_0202c1a0(1);
}

void func_02050834(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x17; v1++) {
        ((s32 *) data_021105ec)[v1] = 0;
    }
    func_0205069c();
}

s32 func_0205078c(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0205078cZ *) ((u8 *) b4) = *(struct Unk0205078cZ *) ((u8 *) data_020836ac);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020babc8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xd4 vs 0xbc); 26 words differ (first +0x0)
void func_020506d0(void) {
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
        v1->mUnk_00 = data_020836e4.mUnk_00;
    }
    func_020379c8((struct Unk020379c8 *) b80, 0x18, data_021105e8 + 0xa);
    func_0202e0b8(&b0, &data_02110648);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_021106b0);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_02110718);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_02110780);
    func_0202e0b8((struct Unk020226d0 *) b160, &data_021107e8);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_02110850);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0205069c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02110648;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 4 bytes larger (0x11c vs 0x118); 13 words differ (first +0xb8)
void func_02050584(void) {
    struct Unk02050584Y *v1;
    struct Unk021139dc *v2;
    struct Unk021139dc *v3;
    s32 v4;
    struct Unk02050584Z *v5;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_28 = -1;
    v1->mUnk_36 = 0;
    if (data_021105e8 == 0) {
        v2 = func_0206eab8();
        v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
        v1->mUnk_34 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 5) >> 0x10) + 3;
    } else {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v1->mUnk_34 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 3) >> 0x10) + 2;
    }
    v4 = 0;
    v1->mUnk_30 = v1->mUnk_34 + 5;
    v1->mUnk_32 = v4;
    do {
        v5 = &v1->mUnk_00[v4];
        v4++;
        *(u16 *) ((u8 *) v5 + 0x38) = 0;
    } while (v4 < 0xd);
    func_0205054c();
    func_02050234();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(1);
    func_02038394(0x640);
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_02050560;
}

void func_02050560(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() == 0) {
        *v1 = (s32(*)()) func_0204ff68;
    }
}

s32 func_0205054c(void) {
    return func_02019b4c(data_02110850);
}

// non-matching: regs: 25 words differ (first +0x13c)
void func_02050234(void) {
    struct Unk02050234Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021106b0, 0, -1, 0);
    (*(struct Unk02050234X *) data_021105ec).mUnk_38 = v2;
    func_0202b014(v2, 0x5d, 0x60, (s16) (v1->mUnk_34 + 0x13));
    for (v3 = 0; v3 < 4; v3++) {
        v4 = v3 + 1;
        (*(struct Unk02050234X *) data_021105ec).mUnk_00[v4] = func_0202b024(1, &data_021106b0, 2, -1, 2);
        (*(struct Unk02050234X *) data_021105ec).mUnk_00[v4]->mUnk_10 = v3 * 0xffff / 4;
    }
    func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_04, 0x5d, 0x61, 0x12);
    func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_08, 0x5c, 0x60, 0x11);
    func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_0c, 0x5d, 0x5f, 0x10);
    func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_10, 0x5e, 0x60, 0xf);
    v5 = func_0202b024(1, &data_02110648, 2, -1, 0);
    (*(struct Unk02050234X *) data_021105ec).mUnk_34 = v5;
    func_0202b014(v5, 0x14, 0xb6, 0x10);
    v6 = 0;
    if (v1->mUnk_34 > 0) {
        v7 = 0x32;
        do {
            v8 = v6 + 5;
            (*(struct Unk02050234X *) data_021105ec).mUnk_00[v8] = func_0202b024(1, &data_02110718, 1, -1, 0);
            func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_00[v8], 0xe6, (s16) v7,
                          (s16) (v1->mUnk_34 + 0x10 - v6));
            v6++;
            v7 += 0xf;
        } while (v6 < v1->mUnk_34);
    }
    v9 = func_0202b024(1, &data_02110648, 1, -1, 0);
    (*(struct Unk02050234X *) data_021105ec).mUnk_58 = v9;
    func_0202b014(v9, 0xe6, 0x64, (s16) (v1->mUnk_34 + 0x17));
    v10 = func_0202b024(1, &data_02110648, 0, -1, 0);
    (*(struct Unk02050234X *) data_021105ec).mUnk_00[0] = v10;
    func_0202b014(v10, 0xb4, 0xa, (s16) (v1->mUnk_34 + 0x16));
    v11 = 0;
    do {
        v12 = v11 + 0x12;
        (*(struct Unk02050234X *) data_021105ec).mUnk_00[v12] = func_0202b024(1, &data_02110648, -1, 8, 0);
        v11++;
        (*(struct Unk02050234X *) data_021105ec).mUnk_00[v12]->mUnk_06 = -0x32;
    } while (v11 < 4);
    for (v13 = 0; v13 < 3; v13++) {
        v14 = v13 + 0xf;
        (*(struct Unk02050234X *) data_021105ec).mUnk_00[v14] = func_0202b024(1, &data_02110780, -1, 6, 0);
        func_0202b014((*(struct Unk02050234X *) data_021105ec).mUnk_00[v14], -0x32, 0x60, 1);
    }
    func_0204f804();
}

// non-matching: size, frame: 12 bytes larger (0x2d8 vs 0x2cc); 76 words differ (first +0x4)
void func_0204ff68(void) {
    struct Unk0204ff68Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0204ff68W *v14;
    s32 v15;
    s32 v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (func_02038374() == 2) {
        func_0203773c(2);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0204f9f4;
        return;
    }
    if ((v1->mUnk_24 & 2) != 0 && func_0204faf0(0, 0, 4, 8, 0x36) != 0) {
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        v4 = v1->mUnk_34;
        for (v5 = 0; v5 < v4; v5++) {
            if (func_0204faf0(v5 + 5, v4, 1, 0x24, 0) != 0) {
                return;
            }
            v4 = v1->mUnk_34;
        }
    }
    if ((v1->mUnk_24 & 1) != 0) {
        v6 = 0;
        v7 = 0x21;
        v8 = 0;
        v9 = 0;
        v10 = &v1->mUnk_24;
        v11 = 1;
        do {
            v12 = v6 + 1;
            if (v1->mUnk_38[v12] == 0 && v3->mUnk_04 == 1) {
                v13 = v2->mUnk_00;
                if (data_020bab28[v6].mUnk_00 <= v13) {
                    v14 = &data_020bab28[v6];
                    if (v13 <= v14->mUnk_04) {
                        v15 = v2->mUnk_02;
                        if (v14->mUnk_02 <= v15 && v15 <= v14->mUnk_06) {
                            func_0202bfe4((*(struct Unk0204ff68S *) data_021105ec).mUnk_00[v12], v9);
                            v1->mUnk_36 = v1->mUnk_36 + 1;
                            v1->mUnk_32 = v1->mUnk_32 + 1;
                            (*(struct Unk0204ff68S *) data_021105ec).mUnk_00[v12]->mUnk_0a = 0x10 - v1->mUnk_36;
                            func_0202ec14(0x21);
                            (*(struct Unk0204ff68S *) data_021105ec).mUnk_00[v6 + 0x12]->mUnk_06 = -0x32;
                            if (v1->mUnk_32 == 4) {
                                *v10 = *v10 | 2;
                                v1->mUnk_32 = v8;
                                func_0204f804();
                            }
                            v1->mUnk_38[v12] = v11;
                        }
                    }
                }
            }
            v6++;
        } while (v6 < 4);
    }
    if (v3->mUnk_04 != 1) {
        return;
    }
    v16 = v3->mUnk_00;
    v17 = (*(struct Unk0204ff68S *) data_021105ec).mUnk_34;
    v18 = v17->mUnk_06;
    if (v18 - 0x19 > v16) {
        return;
    }
    if (v16 > v18 + 0x19) {
        return;
    }
    v19 = v17->mUnk_08;
    v20 = v3->mUnk_02;
    if (v19 - 0xf > v20) {
        return;
    }
    if (v20 > v19 + 0xf) {
        return;
    }
    func_0202c03c(v17, 3);
    if ((v1->mUnk_24 & 4) != 0) {
        (*(struct Unk0204ff68S *) data_021105ec).mUnk_48->mUnk_06 = -0x32;
    }
    func_0202ec14(0x38);
    v21 = (v1->mUnk_24 & 4) != 0 ? 0 : 2;
    func_0203773c(v21);
    func_02038384(0);
    v1->mUnk_24 = v1->mUnk_24 | 8;
    v1->mUnk_00 = (s32(*)()) func_0204f9f4;
}
