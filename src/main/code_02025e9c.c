#include "main/code_02025e9c.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02024c68.h"
#include "main/code_02025208.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 4 bytes smaller (0x370 vs 0x374); 20 words differ (first +0x20)
void func_020265b8(void) {
    struct Unk020265b8Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;

    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                v1->mUnk_38 = func_0202b024(1, &data_020d4c78, -1, 0, 1);
                func_0202b014(v1->mUnk_38, 0x80, 0x60, 0x1f);
                v1->mUnk_38->mUnk_0e = 0;
                v3 = v1->mUnk_38;
                v3->mUnk_0c = v3->mUnk_0e;
                func_0202bc4c(v1->mUnk_38, 0x1a);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v4 = v1->mUnk_1c - v1->mUnk_28;
                if (v4 <= 9) {
                    v5 = v1->mUnk_38;
                    v5->mUnk_0c = v5->mUnk_0c + 0x200;
                    v6 = v1->mUnk_38;
                    v6->mUnk_0e = v6->mUnk_0c;
                    if (v1->mUnk_1c - v1->mUnk_28 != 4) {
                        return;
                    }
                    func_0202ec14(0x15);
                    return;
                }
                if (v4 <= 0xb) {
                    v7 = v1->mUnk_38;
                    v7->mUnk_0c = v7->mUnk_0c - 0x100;
                    v8 = v1->mUnk_38;
                    v8->mUnk_0e = v8->mUnk_0c;
                    return;
                }
                v1->mUnk_38->mUnk_0e = 0x1000;
                v9 = v1->mUnk_38;
                v9->mUnk_0c = v9->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v10 = v1->mUnk_1c - v1->mUnk_28;
                if (v10 <= 2) {
                    v11 = v1->mUnk_38;
                    v11->mUnk_0c = v11->mUnk_0c + 0x100;
                    v12 = v1->mUnk_38;
                    v12->mUnk_0e = v12->mUnk_0c;
                    return;
                }
                if (v10 <= 9) {
                    v13 = v1->mUnk_38;
                    v13->mUnk_0c = v13->mUnk_0c - 0x200;
                    v14 = v1->mUnk_38;
                    v14->mUnk_0e = v14->mUnk_0c;
                    if (v1->mUnk_1c - v1->mUnk_28 != 4) {
                        return;
                    }
                    func_0202ec14(0x16);
                    return;
                }
                v1->mUnk_38->mUnk_0e = 0;
                v15 = v1->mUnk_38;
                v15->mUnk_0c = v15->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                break;
            case 3:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                if (v1->mUnk_1c > 0x708) {
                    v1->mUnk_1c = 0;
                    v1->mUnk_20 = 2;
                    v1->mUnk_24 = -1;
                }
                if (func_0202ac30(v1->mUnk_38, 0) != 0) {
                    func_0202bda4(v1->mUnk_38);
                    func_0202c03c(v1->mUnk_38, 0x2b);
                    func_0202ec14(2);
                    v1->mUnk_1c = 0;
                    v1->mUnk_20 = 2;
                    v1->mUnk_24 = 1;
                }
                if (v1->mUnk_2c == 0) {
                    v16 = v1->mUnk_38;
                    v16->mUnk_0c = v16->mUnk_0c + 0x1f;
                    v17 = v1->mUnk_38;
                    v17->mUnk_0e = v17->mUnk_0c;
                    v1->mUnk_30 = v1->mUnk_30 + 1;
                    if (v1->mUnk_30 > 0xa) {
                        v1->mUnk_30 = 0;
                        v1->mUnk_2c = 1;
                    }
                    return;
                }
                v18 = v1->mUnk_38;
                v18->mUnk_0c = v18->mUnk_0c - 0x1f;
                v19 = v1->mUnk_38;
                v19->mUnk_0e = v19->mUnk_0c;
                v1->mUnk_30 = v1->mUnk_30 + 1;
                if (v1->mUnk_30 > 0xa) {
                    v1->mUnk_30 = 0;
                    v1->mUnk_2c = 0;
                }
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_38));
        data_020d4c68 = v1->mUnk_24;
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 4 bytes smaller (0x18c vs 0x190); 19 words differ (first +0x20)
void func_02026428(void) {
    struct Unk02026428Z *v1;
    s32 v2;

    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                v1->mUnk_38 = func_0202b024(1, &data_020d4c78, 1, -1, 0);
                func_0202b014(v1->mUnk_38, 0x80, 0x60, 0x1f);
                func_0202bc4c(v1->mUnk_38, 0);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                func_0202bc4c(v1->mUnk_38, v1->mUnk_1c);
                if (v1->mUnk_1c <= 0x20) {
                    return;
                }
                func_0202bc4c(v1->mUnk_38, 0x1f);
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c - 1;
                func_0202bc4c(v1->mUnk_38, v1->mUnk_1c << 1);
                if (v1->mUnk_1c <= 0x20) {
                    return;
                }
                func_0202bc4c(v1->mUnk_38, 0);
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                break;
            case 3:
                if (data_020d4c70 == 1) {
                    v1->mUnk_20 = 0x63;
                }
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_38));
        func_0202b1a0((struct Unk0206dd7c **) v1->mUnk_3c);
        data_020d4c68 = v1->mUnk_24;
        v1->mUnk_10 = 1;
    }
}

s32 func_020263d4(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    func_020193f4();
    func_02019758(v1);
    func_0202f7e0();
    func_0202f7e0();
    func_0201955c(v1);
    if (func_020194b8() == 0x4c) {
        v1 = 1;
    }
    v2 = func_0201943c();
    if (v2 == func_020193f4()) {
        v1 += 2;
    }
    return v1;
}

void func_02026298(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_020d4578 = 0;
    data_020d4598 = 0;
    data_020d45a4 = 0;
    data_020d4580 = 0;
    data_020d4594 = 0;
    data_020d4590 = 0;
    if (v2->mUnk_16 == 3) {
        if (data_020d457c != 0) {
            func_0202304c(2);
        } else {
            func_0202304c(1);
        }
    } else {
        v2->mUnk_16 = 1;
        func_0202304c(0);
    }
    func_020261ac();
    func_02026068(0);
    func_02025f88();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_02025a3c, 0x10);
    func_0202f564((s32(*)()) func_02025e9c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02026264;
    v1->mUnk_14 = (s32(*)()) func_02026220;
    func_0202c1a0(1);
    func_0202edb0(1);
}

void func_02026264(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d4578;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_02026220(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d471c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 0xd);
    func_02025f18();
}

void func_020261ac(void) {
    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
}

// non-matching: size: 8 bytes larger (0x14c vs 0x144); 20 words differ (first +0x8)
s32 func_02026068(s32 a0) {
    s32 v1;
    s32 v2;
    u8 b0[28];
    u8 b28[28];
    u8 b56[28];
    u8 b84[32];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk02026068Z *) ((u8 *) v1) = *(struct Unk02026068Z *) ((u8 *) data_0208132c);
    }
    switch (a0) {
        default:
            return a0;
        case 0:
            if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 3) {
                func_0202e4c4((void *) ((s32) b0), 0);
            } else {
                func_0202e4c4((void *) ((s32) b28), 0);
            }
            func_0202e4c4((void *) ((s32) b56), 0);
            func_0202e4c4((void *) ((s32) b84), 0);
            *(s32 *) ((u8 *) &data_020d4584) = 0;
            return (s32) &data_020d4584;
        case 1:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 3) {
                func_0202e4c4((void *) ((s32) b0), 0);
            } else {
                func_0202e4c4((void *) ((s32) b28), 0);
            }
            *(volatile s32 *) 0x4000018 = 0;
            *(s32 *) ((u8 *) &data_020d4584) = 0;
            return (s32) &data_020d4584;
        case 2:
            func_02026018();
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x400001c = 0;
            *(s32 *) ((u8 *) &data_020d4584) = 1;
            return (s32) &data_020d4584;
    }
}

void func_02026018(void) {
    struct Unk0202274c *v1;
    struct Unk0202274c b0;

    v1 = &b0;
    v1->mUnk_00 = data_020812e8.mUnk_00;
    func_0202274c(v1, data_020d457c);
    func_0202e4c4(&b0, 0);
}

// non-matching: size: 8 bytes larger (0x98 vs 0x90); 23 words differ (first +0x8)
void func_02025f88(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u8 b4[524];

    v1 = (s32) b4;
    for (v2 = 0x20; v2 != 0; v2--) {
        *(struct Unk02025f88Z *) ((u8 *) v1) = *(struct Unk02025f88Z *) ((u8 *) data_0208139c);
    }
    *(struct Unk02025f88Y *) ((u8 *) v1) = *(struct Unk02025f88Y *) ((u8 *) data_0208139c);
    v3 = (s32) &data_020d471c;
    v4 = (s32) b4;
    v5 = 0;
    do {
        func_0202e0b8((struct Unk020226d0 *) v4, (struct Unk020d34c4 *) v3);
        v5++;
        v3 += 0x68;
        v4 += 0x28;
    } while (v5 < 0xd);
    func_0202e404(1, 2, 5, 3, (void *) ((s32) data_020aed74));
    func_0202e38c(3);
}

void func_02025f2c(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02081304.mUnk_00;
    func_020226d0(v1, data_020d45a4);
    func_0202e0b8(&b0, &data_020d464c);
}

void func_02025f18(void) {
    func_0202e5e0(&data_020d464c);
}

void func_02025e9c(void) {
    struct Unk0201c740Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = -v1->mUnk_1c;
    *(volatile s32 *) 0x400101c = 0x1ff & (v2 / 4);
    if (data_020d4584 != 0) {
        return;
    }
    v3 = v1->mUnk_1c;
    *(volatile s32 *) 0x400001c = 0x1ff & (v3 / 4);
}
