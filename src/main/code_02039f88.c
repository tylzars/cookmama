#include "main/code_02039f88.h"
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
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02053080.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0203abe4(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210cfbc;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0203aba0(void) {
    struct Unk0203aba0Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    func_020537c4(v1->mUnk_32, 0, 0x12);
    func_020537c4(v1->mUnk_44, 0, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0203a6f4;
}

s32 func_0203ab9c(s32 a0) {
    return a0;
}

// non-matching: size: 4 bytes smaller (0x150 vs 0x154); 43 words differ (first +0x40)
void func_0203aa48(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    func_0202f368();
    v1 = func_0202b024(1, &data_0210cfbc, 0, -1, 0);
    data_0210cf34.mUnk_84 = v1;
    func_0202b014(v1, 0x80, 0x60, 0xa);
    for (v2 = 0; v2 < 8; v2++) {
        v3 = ((struct Unk0203aa48Z *) data_020b6eac)[v2].mUnk_00;
        v4 = ((struct Unk0203aa48Z *) data_020b6eac)[v2].mUnk_02;
        data_0210cf34.mUnk_00[v2] = func_0202b024(1, &data_0210cfbc, v2 + 1, -1, 0);
        func_0202b014(data_0210cf34.mUnk_00[v2], (s16) (v3 + 0x80), (s16) (v4 + 0x60), 9);
    }
    v5 = 0;
    v6 = 0xa;
    do {
        v7 = v5 + 8;
        data_0210cf34.mUnk_00[v7] = func_0202b024(1, &data_0210cfbc, v6, -1, 0);
        func_0202b014(data_0210cf34.mUnk_00[v7], (s16) (data_020b6ecc[v5].mUnk_00 + 0x80),
                      (s16) (data_020b6ecc[v5].mUnk_02 + 0x60), 8);
        v5++;
        v6 += 3;
    } while (v5 < 9);
}

// non-matching: size, frame: 68 bytes larger (0x398 vs 0x354); 139 words differ (first +0x4)
void func_0203a6f4(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk020b6ef0 *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0202f35c *v11;
    s32 v12;
    s32 v13;
    struct Unk021139dc *v14;
    u32 v15;
    struct Unk021139dc *v16;
    struct Unk021139dc *v17;
    struct Unk0210ceb4 *v18;
    s32 v19;
    s32 v20;
    s32 v21;

    v1 = (s32) func_0202f368();
    func_0206e770();
    if (func_02038374() == 2 || (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ceb0) + 0x16) != 4 &&
                                 *(s16 *) ((u8 *) v1 + 0x30) >= *(s16 *) ((u8 *) v1 + 0x2e))) {
        func_0203a4ac();
        return;
    }
    for (v2 = 0; v2 < 9; v2++) {
        v3 = v2 + 8;
        if (func_0202ac30((void *) (*(s32 *) ((u8 *) &data_0210cf34 + (v3 << 2))), 0) != 0) {
            if (*(s16 *) ((u8 *) v1 + (v2 << 1) + 0x32) < 3) {
                v4 = v1 + 0x32;
                *(u16 *) ((u8 *) v4 + (v2 << 1)) = *(s16 *) ((u8 *) v4 + (v2 << 1)) + 1;
                v5 = *(s16 *) ((u8 *) v1 + (v2 << 1) + 0x32);
                if (v5 >= 3) {
                    *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210cf34 + (v3 << 2)) + 6) = -0x32;
                    func_0202ec14(0x6e);
                    return;
                }
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210cf34 + (v3 << 2))), v2 * 3 + 0xa + v5);
                func_0202ec14(0x6e);
                return;
            }
        }
    }
    if ((*(s32 *) ((u8 *) v1 + 0x24) & 1) == 0) {
        v6 = &data_020b6ef0;
        v7 = 0;
        do {
            if (func_0202ac30((void *) (*(s32 *) ((u8 *) &data_0210cf34 + (v7 << 2))), 0) != 0 &&
                *(s16 *) ((u8 *) v1 + (v7 << 1) + 0x44) == 0) {
                v8 = 1;
                for (v9 = 0; v9 < 5; v9++) {
                    v10 = *(s16 *) ((u8 *) v6 + (v9 << 1));
                    if (v10 != -1) {
                        if (*(s16 *) ((u8 *) v1 + (v10 << 1) + 0x32) < 3) {
                            v8 = 0;
                            break;
                        }
                    } else {
                        break;
                    }
                }
                if (v8 == 1) {
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210cf34 + (v7 << 2)) + 0xa) = 6;
                    *(u16 *) ((u8 *) v1 + 0x2c) = v7;
                    *(u16 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x2c) << 1) + 0x44) = 1;
                    v11 = func_0202f564((s32(*)()) func_0203a624, 0x15);
                    *(u16 *) ((u8 *) v11 + 0x24) = 6;
                    *(u16 *) ((u8 *) v11 + 0x26) = *(s16 *) ((u8 *) v1 + 0x2c);
                    func_0202ec14(0x6f);
                    v12 = v7 << 1;
                    v13 = 0;
                    do {
                        v14 = func_0206eab8();
                        *(s32 *) ((u8 *) v14) =
                            *(s32 *) ((u8 *) v14 + 4) * *(s32 *) ((u8 *) v14) + *(s32 *) ((u8 *) v14 + 8);
                        v15 = (u32) (((u32) * (s32 *) ((u8 *) v14) >> 0x10) * 0x14) >> 0x10 << 0x10;
                        v16 = func_0206eab8();
                        *(s32 *) ((u8 *) v16) =
                            *(s32 *) ((u8 *) v16 + 4) * *(s32 *) ((u8 *) v16) + *(s32 *) ((u8 *) v16 + 8);
                        func_0202b014(
                            (struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210cf34 + (v13 + 0x11 + (v7 << 1) << 2))),
                            (s16) (*(s16 *) ((u8 *) data_020b6eac + (v7 << 2)) + 0x76 + (v15 >> 0x10)),
                            (s16) (*(s16 *) ((u8 *) data_020b6eac + (v7 << 2) + 2) + 0x56 +
                                   (u16) ((u32) (((u32) * (s32 *) ((u8 *) v16) >> 0x10) * 0x14) >> 0x10)),
                            3);
                        *(s32 *) ((u8 *) data_0210ceb4 + (v12 << 3)) = 1;
                        v17 = func_0206eab8();
                        v13++;
                        v18 = &((struct Unk0210ceb4 *) data_0210ceb4)[v12];
                        v12++;
                        *(s32 *) ((u8 *) v17) =
                            *(s32 *) ((u8 *) v17 + 4) * *(s32 *) ((u8 *) v17) + *(s32 *) ((u8 *) v17 + 8);
                        *(u16 *) ((u8 *) v18 + 4) = (u16) ((u32) * (s32 *) ((u8 *) v17) >> 0x10 >> 0xf) + 2;
                    } while (v13 < 2);
                    break;
                }
            }
            v7++;
            v6++;
        } while (v7 < 8);
    }
    func_0203a678();
    v19 = 1;
    v20 = 0;
    do {
        v21 = *(s16 *) ((u8 *) v1 + (v20 << 1) + 0x44);
        v20++;
        if (v21 == 0) {
            v19 = 0;
        }
    } while (v20 < 8);
    if (v19 == 1) {
        *(s32(**)())((u8 *) v1) = (s32(*)()) func_0203a518;
    }
}

void func_0203a678(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    func_0202f368();
    for (v1 = 0; v1 < 0x10; v1++) {
        if (((struct Unk0210ceb4 *) data_0210ceb4)[v1].mUnk_00 == 1) {
            v2 = v1 + 0x11;
            v3 = data_0210cf34.mUnk_00[v2];
            v3->mUnk_08 = v3->mUnk_08 + ((struct Unk0210ceb4 *) data_0210ceb4)[v1].mUnk_04;
            v4 = data_0210cf34.mUnk_00[v2];
            if (v4->mUnk_08 >= 0xc0) {
                v4->mUnk_08 = 0xfa;
                ((struct Unk0210ceb4 *) data_0210ceb4)[v1].mUnk_00 = 0;
            }
        }
    }
}

void func_0203a624(void) {
    struct Unk0203a624Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202f368();
    v2 = data_0210cf34.mUnk_00[v1->mUnk_26];
    v2->mUnk_08 = v2->mUnk_08 + v1->mUnk_24;
    v3 = data_0210cf34.mUnk_00[v1->mUnk_26];
    if (v3->mUnk_08 >= 0xc0) {
        v3->mUnk_08 = 0xfa;
        v1->mUnk_10 = 1;
    }
}

void func_0203a4ac(void) {
    struct Unk0203a4acZ *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_30;
    v3 = v2 >= v1->mUnk_2e ? 0 : v2 > 1 ? 1 : 2;
    v4 = data_0210ceb0;
    if (v4->mUnk_16 == 4) {
        v4->mUnk_30.mUnk_02 = v2;
        data_0210ceb0->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0203a474;
}

void func_0203a474(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    func_0203a678();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: size, frame: 8 bytes smaller (0x26c vs 0x274); 71 words differ (first +0x0)
void func_0203a200(void) {
    struct Unk02008cf8B *v1;
    s16 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk021139dc *v7;
    s32 v8;
    struct Unk021139dc *v9;
    s32 v10;
    struct Unk0203a200X *v11;
    s32 v12;

    v1 = func_0202f368();
    v2 = 0;
    v3 = func_020197fc()->mUnk_14;
    if (v3 >= 0x11) {
        v3 = 0x10;
    }
    v4 = 0;
    data_0210cc2c.mUnk_00 = data_020b63b0[v3].mUnk_00;
    v5 = data_0210cc2c.mUnk_00;
    data_0210cc28 = v3;
    if (v5 > 0) {
        do {
            data_0210cc2c.mUnk_02[v4] = data_020b63b0[data_0210cc28].mUnk_02[v4];
            v6 = (s16) data_0210cc2c.mUnk_02[v4];
            if (v6 == 0 || v6 == 3) {
                v7 = func_0206eab8();
                v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
                data_0210cc2c.mUnk_02[v4] =
                    (s16) data_0210cc2c.mUnk_02[v4] + (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 3) >> 0x10);
            }
            v8 = (s16) data_0210cc2c.mUnk_02[v4];
            if (v8 == 7 || v8 == 9) {
                v9 = func_0206eab8();
                v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
                data_0210cc2c.mUnk_02[v4] = (s16) data_0210cc2c.mUnk_02[v4] + (u16) (v9->mUnk_00 >> 0x10 >> 0xf);
            }
            v10 = data_020b6438[(s16) data_0210cc2c.mUnk_02[v4]].mUnk_00;
            v4++;
            v2 += v10;
        } while (v4 < data_0210cc2c.mUnk_00);
    }
    func_0203a0ec();
    func_0203a06c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(v2);
    func_020380f0(0);
    v11 = (struct Unk0203a200X *) func_0202f564((s32(*)()) func_0203a1d0, 0x10);
    v12 = 0;
    v11->mUnk_30 = v12;
    v11->mUnk_3c = v12;
    v11->mUnk_3a = -1;
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203a194;
    if (data_0210cc2c.mUnk_00 > 0) {
        do {
            func_0206d914(v12, &data_0210cd10, data_020b6104[v12].mUnk_00, data_020b6104[v12].mUnk_02,
                          (s16) data_0210cc2c.mUnk_02[v12] + 0x1d);
            v12++;
        } while (v12 < data_0210cc2c.mUnk_00);
    }
    func_02019b4c(data_0210cde0);
    func_0202c1a0(1);
}

void func_0203a1d0(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02039f88;
}

void func_0203a194(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x1b; v1++) {
        data_0210cc3c[v1] = 0;
    }
    func_0203a038();
}

s32 func_0203a0ec(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0203a0ecZ *) ((u8 *) b4) = *(struct Unk0203a0ecZ *) ((u8 *) data_0208234c);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b6d2c));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_0203a06c(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082384.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210cca8);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210cd10);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210cd78);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210cde0);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203a038(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210cca8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_02039f88(void) {
    struct Unk02039f88Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    func_0206e770();
    v2 = func_0206d7c8();
    v3 = 0;
    v4 = data_0210cc2c.mUnk_00;
    if (v4 > 0) {
        do {
            if (v3 == v2) {
                v1->mUnk_3a = v3;
                func_0202ec14(0xc);
                data_0210cc20 = &((struct Unk020b6438 *) data_020b6438)[(s16) data_0210cc2e[v3]];
                func_02039ef0();
                v1->mUnk_00 = (s32(*)()) func_02039e84;
                return;
            }
            v3++;
        } while (v3 < v4);
    }
    if (func_02038374() != 2) {
        return;
    }
    func_02038f70();
}
