#include "main/code_0201d884.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d068.h"
#include "main/code_020222d8.h"
#include "main/code_02025e9c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0201e490(void) {
    struct Unk020d3328 *v1;
    s32 (**v2)();

    v1 = func_020197fc();
    v2 = func_0202f368();
    if (v1->mUnk_1c != 0) {
        return;
    }
    func_0201e130(1);
    *v2 = (s32(*)()) func_0201e150;
}

// non-matching: size: 16 bytes smaller (0x330 vs 0x340); 29 words differ (first +0x24)
void func_0201e150(void) {
    struct Unk020d3328 *v1;
    struct Unk0201e150X *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    struct Unk021139dc *v18;

    func_0206e764();
    v1 = func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 > 5) {
        return;
    }
    switch (v3) {
        case 0:
            func_0202ed64();
            func_0202bab0(4, 1);
            func_0202bab0(1, 1);
            func_0202f318(1);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            v2->mUnk_24 = 0;
            break;
        case 1:
            if (func_0202cab4() != 0) {
                return;
            }
            v2->mUnk_28 = func_0202b024(1, func_020383a4(), v2->mUnk_24, -1, 1);
            func_0202b014(v2->mUnk_28, 0x80, 0x60, 0);
            v2->mUnk_28->mUnk_0e = 0;
            v4 = v2->mUnk_28;
            v4->mUnk_0c = v4->mUnk_0e;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v5 = v2->mUnk_1c;
            if (v5 <= 9) {
                v6 = v2->mUnk_28;
                v6->mUnk_0c = v6->mUnk_0c + 0x200;
                v7 = v2->mUnk_28;
                v7->mUnk_0e = v7->mUnk_0c;
                return;
            }
            if (v5 <= 0xb) {
                v8 = v2->mUnk_28;
                v8->mUnk_0c = v8->mUnk_0c - 0x100;
                v9 = v2->mUnk_28;
                v9->mUnk_0e = v9->mUnk_0c;
                return;
            }
            v2->mUnk_28->mUnk_0e = 0x1000;
            v10 = v2->mUnk_28;
            v10->mUnk_0c = v10->mUnk_0e;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            func_0202ec14(0xd);
            break;
        case 3:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c < 9) {
                return;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 4:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v11 = v2->mUnk_1c;
            if (v11 <= 4) {
                v12 = v2->mUnk_28;
                v12->mUnk_0c = v12->mUnk_0c + 0x100;
                v13 = v2->mUnk_28;
                v13->mUnk_0e = v13->mUnk_0c;
                return;
            }
            if (v11 <= 0xb) {
                v14 = v2->mUnk_28;
                v14->mUnk_0c = v14->mUnk_0c - 0x200;
                v15 = v2->mUnk_28;
                v15->mUnk_0e = v15->mUnk_0c;
                return;
            }
            v2->mUnk_28->mUnk_0e = 0;
            v16 = v2->mUnk_28;
            v16->mUnk_0c = v16->mUnk_0e;
            v2->mUnk_1c = 0;
            v2->mUnk_24 = v2->mUnk_24 + 1;
            v17 = v2->mUnk_24;
            if (v17 > 2) {
                v2->mUnk_20 = v2->mUnk_20 + 1;
            } else {
                v2->mUnk_28->mUnk_18 = v17;
                v2->mUnk_20 = 2;
            }
            break;
        case 5:
            func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_28));
            func_0202bab0(4, 0);
            func_0202bab0(1, 0);
            func_0202f318(0);
            if (v1->mUnk_16 == 4) {
                func_0202edb0(2);
            } else {
                v18 = func_0206eab8();
                v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
                func_0202edb0((u16) ((u16) (v18->mUnk_00 >> 0x10 >> 0xe) + 3));
            }
            v2->mUnk_10 = 1;
            v2->mUnk_20 = 0x63;
            func_0201e130(0);
            break;
    }
}

s32 func_0201e140(void) {
    return data_020d3ae4;
}

void func_0201e130(s32 a0) {
    data_020d3ae4 = a0;
}

void func_0201e07c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d379c = 0;
    func_0201df2c();
    func_0201de94();
    func_0201de04();
    if (func_020197fc()->mUnk_16 == 3) {
        func_0201dd98();
    }
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564(func_0201d884, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0201e03c;
    v1->mUnk_14 = (s32(*)()) func_0201dfd0;
    func_0202c1a0(1);
    func_0202edb0(7);
}

void func_0201e03c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    if (data_020d379c == 0) {
        return;
    }
    func_0202ed64();
    v1->mUnk_1c = data_020d379c;
    v1->mUnk_00 = (s32(*)()) func_0202f834;
}

void func_0201dfd0(void) {
    s32 v4;
    struct Unk020d34c4 *v3;
    s32 (*v2)();
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    v2 = v1->mUnk_17c;
    if (v2 != 0) {
        v2();
        v1->mUnk_17c = 0;
    }
    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v3 = &data_020d380c;
    v4 = 0;
    do {
        func_0202e5e0(v3);
        v4++;
        v3++;
    } while (v4 < 7);
    func_0202e5e0((struct Unk020d34c4 *) data_020d37a4);
}

s32 func_0201df2c(void) {
    s32 v1;

    if (func_020197fc()->mUnk_17c == 0) {
        func_0202c490();
        func_0202c3c4();
    }
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_((vu16 *) 0x4000050, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1800;
    G2x_SetBlendAlpha_((vu16 *) 0x4001050, 0, 8, 7, 0xc);
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0x9c vs 0x98); 13 words differ (first +0x14)
void func_0201de94(void) {
    struct Unk02080cd0 *v1;
    struct Unk02019338 *v2;
    s32 v3;
    struct Unk02019338 b0;
    u8 b28[28];
    u8 b56[32];

    v1 = &data_02080cd0;
    v2 = &b0;
    for (v3 = 5; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    if (func_020197fc()->mUnk_16 == 1) {
        func_02019338(&b0);
        func_0202e4c4(&b0, 0);
    } else {
        func_0202274c((struct Unk0202274c *) b28, func_020197fc()->mUnk_04);
        func_0202e4c4(b28, 0);
    }
    *(vu16 *) 0x5000000 = 0x7fdc;
    func_0202e4c4(b56, 0);
}

// non-matching: size: 8 bytes larger (0x98 vs 0x90); 23 words differ (first +0x8)
void func_0201de04(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u8 b4[284];

    v1 = (s32) b4;
    for (v2 = 0x11; v2 != 0; v2--) {
        *(struct Unk0201de04Z *) ((u8 *) v1) = *(struct Unk0201de04Z *) ((u8 *) data_02080d24);
    }
    *(struct Unk0201de04Y *) ((u8 *) v1) = *(struct Unk0201de04Y *) ((u8 *) data_02080d24);
    v3 = (s32) &data_020d380c;
    v4 = (s32) b4;
    v5 = 0;
    do {
        func_0202e0b8((struct Unk020226d0 *) v4, (struct Unk020d34c4 *) v3);
        v5++;
        v3 += 0x68;
        v4 += 0x28;
    } while (v5 < 7);
    func_0202e404(1, 2, 0, 3, (void *) ((s32) data_020a9e14));
    func_0202e38c(3);
}

// non-matching: size: 4 bytes larger (0x70 vs 0x6c); 14 words differ (first +0x8)
void func_0201dd98(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];

    v1 = (s32) b0;
    for (v2 = 5; v2 != 0; v2--) {
        *(struct Unk0201dd98Z *) ((u8 *) v1) = *(struct Unk0201dd98Z *) ((u8 *) data_02080c80);
    }
    if (func_020226d0((struct Unk020226d0 *) ((s32) b0), *(s32 *) ((u8 *) func_020197fc())) != 0) {
        func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) data_020d37a4));
        return;
    }
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_020d37a4));
}

// non-matching: size: 4 bytes smaller (0x510 vs 0x514); 146 words differ (first +0xc)
s32 func_0201d884(void) {
    struct Unk021139ac *v1;
    struct Unk0201d700Z *v2;
    struct Unk020d3328 *v3;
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
    s32 v26;
    s32 v27;

    v1 = func_0206e764();
    v2 = func_0202f368();
    v3 = func_020197fc();
    v4 = v2->mUnk_20;
    if (v4 <= 0x63) {
        if (v4 < 0x63) {
            v5 = v4 + 2;
            switch (v5) {
                case 2:
                    if (*(s32 *) ((u8 *) v3 + 0x17c) != 0 &&
                        (func_020195ac(*(s32 *) ((u8 *) v3 + 0x10))->mUnk_04 == 0x38 ||
                         func_020195ac(*(s32 *) ((u8 *) v3 + 0x10))->mUnk_04 == 0x43)) {
                        func_0202afa0(0x2000, 0, 0x10);
                    }
                    func_0201d700(v2);
                    if ((*(struct Unk0201d884Z **) ((u8 *) v3 + 0x24))->mUnk_14 != 5) {
                        func_0201cfa4(data_020d38dc);
                    }
                    func_0201d674();
                    v2->mUnk_24 = func_02019290();
                    v6 = v2->mUnk_20 - 1;
                    v2->mUnk_20 = v6;
                    return v6;
                case 1:
                    v7 = func_0202cab4();
                    if (v7 != 0) {
                        return v7;
                    }
                    v2->mUnk_1c = v2->mUnk_1c + 1;
                    v8 = v2->mUnk_1c;
                    if (v8 <= 0x1e) {
                        return v8;
                    }
                    v9 = 0;
                    v2->mUnk_1c = v9;
                    v10 = 0;
                    do {
                        v2->mUnk_2c[v9 + 5] = func_0202b024(1, data_020d3874, -1, v9, 0);
                        func_0202b014(v2->mUnk_2c[v9 + 5], 0x80, 0x60, v10);
                        v9++;
                    } while (v9 < 6);
                    v11 = v2->mUnk_20 - 1;
                    v2->mUnk_20 = v11;
                    return v11;
                case 0:
                    v12 = func_0202bdf4(v2->mUnk_50);
                    if (v12 != 1) {
                        return v12;
                    }
                    func_0202bea8(v2->mUnk_30, 0x2000);
                    func_0202bea8(v2->mUnk_34, 0x2000);
                    func_0202ec14(5);
                    v2->mUnk_20 = 1;
                    return 1;
                case 3:
                    v13 = func_0202bdf4(v2->mUnk_30);
                    if (v13 != 1) {
                        return v13;
                    }
                    if (v2->mUnk_1c == 0) {
                        func_0202ec14(8);
                        for (v14 = 0; v14 < 6; v14++) {
                            func_0202be24(3, v2->mUnk_2c[v14 + 5]);
                        }
                    }
                    v2->mUnk_1c = v2->mUnk_1c + 1;
                    v15 = v2->mUnk_1c;
                    if (v15 <= 0xc) {
                        return v15;
                    }
                    func_0201d61c(v2->mUnk_24);
                    if (v2->mUnk_24 > 0x63) {
                        v2->mUnk_54 = func_0202b024(4, data_020d39ac, -1, 1, 0);
                        func_0202b014(v2->mUnk_54, 0x80, 0x78, 0x1e);
                    }
                    v2->mUnk_1c = 0;
                    v16 = v2->mUnk_20 + 1;
                    v2->mUnk_20 = v16;
                    return v16;
                case 4:
                    v17 = func_0202bdf4(v2->mUnk_54);
                    if (v17 != 1) {
                        return v17;
                    }
                    v18 = v2->mUnk_24;
                    if (v18 > 9) {
                        v19 = 0;
                        if (v18 < 0x64) {
                            v19 = v18 / 0xa;
                        }
                        v2->mUnk_58 = func_0202b024(4, data_020d39ac, -1, v19, 0);
                        func_0202b014(v2->mUnk_58, 0x9c, 0x78, 0x1e);
                    }
                    v20 = v2->mUnk_20 + 1;
                    v2->mUnk_20 = v20;
                    return v20;
                case 5:
                    v21 = func_0202bdf4(v2->mUnk_58);
                    if (v21 != 1) {
                        return v21;
                    }
                    v2->mUnk_5c = func_0202b024(4, data_020d39ac, -1, v2->mUnk_24 % 0xa, 0);
                    func_0202b014(v2->mUnk_5c, 0xb8, 0x78, 0x1e);
                    v22 = v2->mUnk_20 + 1;
                    v2->mUnk_20 = v22;
                    return v22;
                case 6:
                    v23 = func_0202bdf4(v2->mUnk_5c);
                    if (v23 != 1) {
                        return v23;
                    }
                    func_0202f564((s32(*)()) func_0201d068, 0x10);
                    v24 = v2->mUnk_20 + 1;
                    v2->mUnk_20 = v24;
                    return v24;
                case 7:
                    v2->mUnk_1c = v2->mUnk_1c + 1;
                    if (v2->mUnk_1c >= 0x474) {
                        func_0202ec14(2);
                        v2->mUnk_28 = (s32(*)()) func_02026298;
                        v2->mUnk_20 = 0x63;
                    }
                    v25 = v1->mUnk_04;
                    if (v25 != 1) {
                        return v25;
                    }
                    func_0202ec14(2);
                    v2->mUnk_28 = (s32(*)()) func_02026298;
                    v2->mUnk_20 = 0x63;
                    return 0x63;
                default:
                    return v5;
            }
        } else {
            func_0202be24(3, v2->mUnk_30);
            func_0202be24(3, v2->mUnk_34);
            func_0202bea8(v2->mUnk_30, 0x2000);
            func_0202bea8(v2->mUnk_34, 0x2000);
            v2->mUnk_1c = 0;
            v26 = v2->mUnk_20 + 1;
            v2->mUnk_20 = v26;
            return v26;
        }
    } else {
        if (v4 != 0x64) {
            return (s32) v3;
        }
        if (func_0202bdcc(v2->mUnk_30) == 6 && v2->mUnk_1c == 0) {
            func_0202ec14(6);
            v2->mUnk_1c = 1;
        }
        v27 = func_0202bdf4(v2->mUnk_30);
        if (v27 != 1) {
            return v27;
        }
        data_020d379c = v2->mUnk_28;
        v5 = v2->mUnk_20 + 1;
        v2->mUnk_20 = v5;
    }
    return v5;
}
