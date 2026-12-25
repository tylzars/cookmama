#include "main/code_02056b40.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02057754(void) {
    struct Unk02057754Y *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    switch (v2) {
        case 0:
            v3 = 2;
            break;
        case 1:
        case 2:
            v3 = 0x12;
            break;
        default:
            v3 = 0x1c;
            break;
    }
    v1->mUnk_1c = func_0202b024(1, &data_02111844, v3, -1, 0);
    v1->mUnk_1c->mUnk_0a = 0xa;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = func_0202b024(1, &data_02111844, 9, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x28;
    v1->mUnk_20->mUnk_08 = 0xa8;
    v1->mUnk_20->mUnk_0a = 0xb;
}

void func_02057724(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02057280;
}

// non-matching: size, frame: 36 bytes larger (0x4c8 vs 0x4a4); 111 words differ (first +0x4)
void func_02057280(void) {
    void *v1;
    struct Unk0211399c *v2;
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
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    u16 v26;
    s32 v27;
    u16 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = 0;
    if (func_0202ac30((void *) (*(s32 *) ((u8 *) v1 + 0x20)), v3) != 0) {
        func_0202ec14(1);
        func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x20)), 0xa);
        v3 = 1;
    } else if (*(u16 *) ((u8 *) v2 + 4) == 1) {
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = *(u16 *) ((u8 *) v2);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = *(u16 *) ((u8 *) v2 + 2);
        if (*(s32 *) ((u8 *) v1 + 0x24) == 0) {
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0x1a) = 0x1f;
            *(u16 *) ((u8 *) v1 + 0x28) = *(u16 *) ((u8 *) v2);
            *(u16 *) ((u8 *) v1 + 0x2a) = *(u16 *) ((u8 *) v2 + 2);
            if (func_02057128(*(u16 *) ((u8 *) v1 + 0x28), *(u16 *) ((u8 *) v1 + 0x2a)) == 0) {
                *(s32 *) ((u8 *) v1 + 0x24) = 1;
                func_02056fac(*(u16 *) ((u8 *) v1 + 0x28), *(u16 *) ((u8 *) v1 + 0x2a));
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02111840) + (*(s32 *) ((u8 *) v1 + 0x2c) << 2)) =
                    *(u16 *) ((u8 *) v1 + 0x28);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02111840) + (*(s32 *) ((u8 *) v1 + 0x2c) << 2) + 2) =
                    *(u16 *) ((u8 *) v1 + 0x2a);
                (*(s32 *) ((u8 *) v1 + 0x2c))++;
                v4 = *(s32 *) ((u8 *) v1 + 0x2c);
                if (v4 % 0x1e == 0) {
                    v5 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
                    switch (v5) {
                        case 0:
                            v6 = 2;
                            break;
                        case 1:
                        case 2:
                            v6 = 0x12;
                            break;
                        default:
                            v6 = 0x1c;
                            break;
                    }
                    v7 = *(s32 *) ((u8 *) v1 + 0x2c);
                    func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), v6 + v7 / 0x1e);
                }
                if (*(s32 *) ((u8 *) v1 + 0x2c) >= 0xb4) {
                    v3 = 1;
                }
                func_0202ec14(0x50);
                *(s32 *) ((u8 *) v1 + 0x34) = 1;
            }
        } else {
            v8 = *(u16 *) ((u8 *) v2 + 2);
            v9 = *(u16 *) ((u8 *) v1 + 0x2a);
            if (v9 < v8 + 4 && v9 > v8 - 4) {
                v10 = *(u16 *) ((u8 *) v2);
                v11 = *(u16 *) ((u8 *) v1 + 0x28);
                if (v11 >= v10 + 4 || v11 <= v10 - 4) {
                    goto l125;
                }
                (*(s32 *) ((u8 *) v1 + 0x34))++;
                if (*(s32 *) ((u8 *) v1 + 0x34) > 0x10) {
                    func_0202ebc4(0x50);
                    *(s32 *) ((u8 *) v1 + 0x34) = 0;
                }
            } else {
            l125:;
                v12 = v8 - v9;
                v13 = *(u16 *) ((u8 *) v2) - *(u16 *) ((u8 *) v1 + 0x28);
                v14 = v13 * v13 + v12 * v12;
                v15 = FX_Atan2Idx(v12, v13);
                v16 = 0;
                if (v14 > 0) {
                    v17 = v15 >> 4 << 1;
                    v18 = *(s16 *) ((u8 *) data_0207c53c + (v17 + 1 << 1));
                    v19 = v16;
                    v20 = *(s16 *) ((u8 *) data_0207c53c + (v17 << 1));
                    v21 = 1;
                    v22 = 0x1c;
                    v23 = 0x12;
                    v24 = 2;
                    do {
                        v25 = v16 * v18;
                        v26 = *(u16 *) ((u8 *) v1 + 0x28) + v25 / 0x1000;
                        v27 = v16 * v20;
                        v28 = *(u16 *) ((u8 *) v1 + 0x2a) + v27 / 0x1000;
                        if (func_02057128(v26, v28) == 1) {
                            func_0202ebc4(0x50);
                            *(s32 *) ((u8 *) v1 + 0x34) = v19;
                        } else {
                            if (*(s32 *) ((u8 *) v1 + 0x34) == 0) {
                                func_0202ec14(0x50);
                                *(s32 *) ((u8 *) v1 + 0x34) = v21;
                            }
                            func_02056fac(v26, v28);
                            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02111840) + (*(s32 *) ((u8 *) v1 + 0x2c) << 2)) =
                                v26;
                            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02111840) + (*(s32 *) ((u8 *) v1 + 0x2c) << 2) +
                                      2) = v28;
                            (*(s32 *) ((u8 *) v1 + 0x2c))++;
                            v29 = *(s32 *) ((u8 *) v1 + 0x2c);
                            if (v29 % 0x1e == 0) {
                                v30 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
                                switch (v30) {
                                    case 0:
                                        v31 = v24;
                                        break;
                                    case 1:
                                    case 2:
                                        v31 = v23;
                                        break;
                                    default:
                                        v31 = v22;
                                        break;
                                }
                                v32 = *(s32 *) ((u8 *) v1 + 0x2c);
                                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), v31 + v32 / 0x1e);
                            }
                            if (*(s32 *) ((u8 *) v1 + 0x2c) >= 0xb4) {
                                v3 = 1;
                                break;
                            }
                        }
                        v16 += 4;
                    } while (v14 > v16 * v16);
                }
                *(u16 *) ((u8 *) v1 + 0x28) = *(u16 *) ((u8 *) v2);
                *(u16 *) ((u8 *) v1 + 0x2a) = *(u16 *) ((u8 *) v2 + 2);
            }
        }
    } else {
        func_0202ebc4(0x50);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0x1a) = 0;
        *(s32 *) ((u8 *) v1 + 0x24) = 0;
    }
    if (func_02038374() != 2 && v3 != 1) {
        return;
    }
    if (*(s32 *) ((u8 *) v1 + 0x2c) >= 0xb4) {
        v33 = *(s32 *) ((u8 *) v1 + 0x1c);
        *(u16 *) ((u8 *) v33 + 4) |= 0x40;
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 0);
    }
    func_02038384(0);
    func_0202ebc4(0x50);
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_020570a8;
}

// non-matching: size: 4 bytes larger (0x15c vs 0x158); 62 words differ (first +0x8)
s32 func_02057128(s32 a0, s32 a1) {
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
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;

    v1 = *(s32 *) ((u8 *) func_0202f368() + 0x2c);
    v2 = 0;
    if (v1 > 0) {
        v3 = *(s32 *) ((u8 *) &data_02111840);
        v4 = v2 + 1;
        do {
            v5 = *(u16 *) ((u8 *) v3 + (v2 << 2));
            v6 = 0;
            if (a0 >= v5 - 2 && a0 <= v5 + 2) {
                v6 = v4;
            }
            v7 = *(u16 *) ((u8 *) v3 + (v2 << 2) + 2);
            if (a1 >= v7 - 2 && a1 <= v7 + 2) {
                v6++;
            }
            if (v6 == 2) {
                return 1;
            }
            v2++;
        } while (v2 < v1);
    }
    v8 = a1 - 0x75;
    v9 = a0 - 0x80;
    if (*(s16 *) ((u8 *) func_020197fc() + 0x14) == 3) {
        v10 = 0x4c;
        v11 = 0x24;
    } else {
        v10 = 0x5c;
        v11 = 0x2c;
    }
    v12 = a0 - 0x80;
    v13 = a1 - 0x75;
    v14 = v10 * *(s16 *) ((u8 *) data_0207c53c + ((FX_Atan2Idx(v8 * (v10 / v11), v9) >> 4 << 1) + 1 << 1));
    v15 = v11 * *(s16 *) ((u8 *) data_0207c53c + (FX_Atan2Idx(v13, v12) >> 4 << 2));
    v16 = v15 / 0x1000;
    v17 = v14 / 0x1000;
    return v12 * v12 + v13 * v13 >= v17 * v17 + v16 * v16;
}

void func_020570a8(void) {
    struct Unk020570a8Z *v1;

    v1 = func_0202f368();
    if (v1->mUnk_30 == 0) {
        if (v1->mUnk_2c != 0) {
            func_02019818(0);
        } else {
            func_02019818(2);
        }
        v1->mUnk_30 = v1->mUnk_30 + 1;
    }
    if (func_02019808() != 3) {
        return;
    }
    data_0211183c = (s32(*)()) func_02019c34;
    func_020197fc()->mUnk_17c = (s32(*)()) func_02056f88;
    v1->mUnk_10 = 1;
}

void func_02056fac(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    struct Unk0210c0bc *v3;
    struct Unk0210c0bc *v4;

    v1 = func_020197fc()->mUnk_14;
    switch (v1) {
        case 0:
            v2 = 2;
            break;
        case 1:
        case 2:
            v2 = 4;
            break;
        default:
            v2 = 6;
            break;
    }
    v3 = func_0202b024(2, &data_02111844, 0, -1, 0x2000);
    v3->mUnk_06 = a0 - 8;
    v3->mUnk_08 = a1 - 8;
    v3->mUnk_0a = 0x19;
    func_0202b464(v3, 0x20, 0x40, 0x10, 0x10);
    v3->mUnk_24->mUnk_18 = v2;
    v4 = func_0202b024(2, &data_02111844, 0, -1, 0x2000);
    v4->mUnk_06 = a0 - 8;
    v4->mUnk_08 = a1 - 8;
    v4->mUnk_0a = 0x14;
    func_0202b464(v4, 0x30, 0x40, 0x10, 0x10);
    v4->mUnk_24->mUnk_18 = v2;
}

void func_02056f88(void) {
    func_0202b284(0x2000);
    func_0202e5e0(&data_02111844);
}

void func_02056ee0(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02111698 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0xf;
    }
    func_02056e00();
    func_02056d48();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02056c6c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02056ea4;
    v1->mUnk_14 = (s32(*)()) func_02056e88;
    func_0202c1a0(1);
}

void func_02056ea4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111698;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111698 = 0;
    }
}

void func_02056e88(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02056d14();
}

s32 func_02056e00(void) {
    s32 v1;
    struct Unk02056e00Y b4;

    b4.mUnk_00 = data_02083cb0.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 16 bytes larger (0xc8 vs 0xb8); 25 words differ (first +0x8)
void func_02056d48(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s8 v5;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk02056d48Z *) ((u8 *) v1) = *(struct Unk02056d48Z *) ((u8 *) data_02083ccc);
    }
    *(struct Unk02056d48Y *) ((u8 *) v1) = *(struct Unk02056d48Y *) ((u8 *) data_02083ccc);
    v3 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
    v4 = *(s32 *) ((u8 *) b40 + 8);
    if (v3 >= 2) {
        v3 = 0;
    }
    v5 = v3 + 0x30;
    *(u8 *) ((u8 *) v4 + 0x16) = v5;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b40 + 0xc) + 0x16) = v5;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b40 + 0x14) + 0x16) = v5;
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0211169c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02111704));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0211176c));
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_021117d4));
}

void func_02056d14(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0211169c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02056c6c(void) {
    s32 (**v1)();
    s32 v2;
    struct Unk02056c6cZ *v3;

    v1 = func_0202f368();
    func_02019b4c(data_021117d4);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x5dc);
    }
    func_0206d550(0xa, 5);
    func_02056b40();
    for (v2 = 1; v2 < 5; v2++) {
        v3 = (struct Unk02056c6cZ *) func_0202f564((s32(*)()) func_0205632c, 0x11);
        v3->mUnk_24 = v1;
        v3->mUnk_28 = v2;
    }
    *v1 = (s32(*)()) func_02056afc;
}

void func_02056b40(void) {
    struct Unk02056b40Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_0211169c, 2, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x38;
    v1->mUnk_1c->mUnk_08 = 0x78;
    v1->mUnk_1c->mUnk_0a = 0xf;
    v1->mUnk_20 = func_0202b024(1, &data_0211169c, 3, -1, 0);
    v1->mUnk_20->mUnk_06 = 0xc8;
    v1->mUnk_20->mUnk_08 = 0x78;
    v1->mUnk_20->mUnk_0a = 0xf;
    v1->mUnk_24 = func_0202b024(1, data_02111704, 0, -1, 0);
    v1->mUnk_24->mUnk_06 = 0xe0;
    v1->mUnk_24->mUnk_08 = 0x60;
    v1->mUnk_24->mUnk_0a = 0x14;
    v1->mUnk_28 = func_0202b024(1, data_0211176c, 0, -1, 0);
    v1->mUnk_28->mUnk_06 = 0x80;
    v1->mUnk_28->mUnk_08 = 0x60;
    v1->mUnk_28->mUnk_0a = 0x32;
}
