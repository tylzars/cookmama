#include "main/code_0205febc.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0205e5cc.h"
#include "main/code_0205f254.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 8 bytes smaller (0x108 vs 0x110); 9 words differ (first +0x54)
void func_020609a8(void) {
    void *v1;
    struct Unk021139dc *v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    *(s32 *) ((u8 *) v1 + 0x1c) = (s32) func_0202b024(1, (void *) ((s32) &data_021123f8), 0, 0, 2);
    v2 = func_0206eab8();
    *(s32 *) ((u8 *) v2) = *(s32 *) ((u8 *) v2 + 4) * *(s32 *) ((u8 *) v2) + *(s32 *) ((u8 *) v2 + 8);
    *(s32 *) ((u8 *) v1 + 0x24) = (u16) ((u32) * (s32 *) ((u8 *) v2) >> 0x10 >> 1) << 1;
    v3 = -*(s16 *) ((u8 *) data_0207c53c + (*(s32 *) ((u8 *) v1 + 0x24) >> 4 << 2)) * 0x28;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = v3 / 0x1000 + 0x80;
    v4 = (s16) * (s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x24) >> 4 << 1) + 1 << 1)) * 0x28;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = v4 / 0x1000 + 0x60;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0xa) = 6;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0x10) = *(s32 *) ((u8 *) v1 + 0x24);
    func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 0x400);
    *(s32 *) ((u8 *) v1) = (s32) func_020608a4;
}

void func_020608a4(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    (*(s32 *) ((u8 *) v1 + 0x30))++;
    v2 = *(s32 *) ((u8 *) v1 + 0x30);
    if (v2 <= 0x3c) {
        v3 = v2 * 0x12;
        v4 = v3 / 0x3c + 0x28;
        v5 = v4 * -*(s16 *) ((u8 *) data_0207c53c + (*(s32 *) ((u8 *) v1 + 0x24) >> 4 << 2));
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = v5 / 0x1000 + 0x80;
        v6 = v4 * *(s16 *) ((u8 *) data_0207c53c + ((*(s32 *) ((u8 *) v1 + 0x24) >> 4 << 1) + 1 << 1));
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = v6 / 0x1000 + 0x60;
        return;
    }
    v7 = *(s32 *) ((u8 *) v1 + 0x20);
    (*(s32 *) ((u8 *) v7 + 0x2c))++;
    func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 1);
    func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 0x400);
    *(s32 *) ((u8 *) v1 + 0x24) = 0;
    *(s32 *) ((u8 *) v1 + 0x30) = *(s32 *) ((u8 *) v1 + 0x24);
    *(s32 *) ((u8 *) v1) = (s32) func_02060778;
}

void func_02060778(void) {
    struct Unk02060778X *v1;
    struct Unk0211399c *v2;
    struct Unk02060778Z *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk02060778Y *v9;
    struct Unk02060778Y *v10;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_20->mUnk_28 == 0) {
        v1->mUnk_2c = 0;
        v1->mUnk_24 = 0;
        return;
    }
    v3 = v1->mUnk_1c;
    v4 = v3->mUnk_06 - v2->mUnk_00;
    v5 = v3->mUnk_08 - v2->mUnk_02;
    if (v4 * v4 + v5 * v5 > 0x10) {
        v6 = FX_Atan2Idx(v5, v4);
        if (v1->mUnk_2c == 0) {
            v1->mUnk_2c = 1;
        } else {
            v7 = v6 - v1->mUnk_28;
            if (v7 > 0x8000) {
                v1->mUnk_24 = v1->mUnk_24 + (v7 - 0x10000);
            } else if (v7 < -0x8000) {
                v1->mUnk_24 = v1->mUnk_24 + (v7 + 0x10000);
            } else {
                v1->mUnk_24 = v1->mUnk_24 + v7;
            }
        }
        v8 = v1->mUnk_24;
        if (v8 < 0) {
            v8 = -v8;
        }
        if (v8 > 0xe000) {
            func_0202ec14(0x6d);
            v9 = v1->mUnk_20;
            v9->mUnk_2c = v9->mUnk_2c - 1;
            v10 = v1->mUnk_20;
            v10->mUnk_30 = v10->mUnk_30 + 1;
            v1->mUnk_00 = (s32(*)()) func_0206070c;
        }
        v1->mUnk_28 = v6;
        return;
    }
    v1->mUnk_2c = 0;
    v1->mUnk_24 = 0;
}

void func_0206070c(void) {
    struct Unk0206070cY *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v2 = v1->mUnk_30;
    if (v2 <= 0x1e) {
        v3 = v2 * 0x1f;
        v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x1e;
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_020606c8(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202ec14(0x2d);
    func_0206dd48(0x80, 0x60);
    *v1 = (s32(*)()) func_02060390;
}

// non-matching: size, frame: 28 bytes larger (0x354 vs 0x338); 70 words differ (first +0x4)
void func_02060390(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk021139ac *v4;
    struct Unk0211399c *v5;
    struct Unk0211399c *v6;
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

    v1 = (s32) func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x20);
    v3 = 0;
    *(u16 *) ((u8 *) v2 + 0x10) += 0x24;
    if (*(s32 *) ((u8 *) v1 + 0x28) == 0) {
        v4 = func_0206e764();
        if (*(u16 *) ((u8 *) func_0206e764() + 4) == 1) {
            func_0206dc78(6);
            func_0202b284(0x1000);
            *(u16 *) ((u8 *) v1 + 0x24) = *(u16 *) ((u8 *) v4);
            *(u16 *) ((u8 *) v1 + 0x26) = *(u16 *) ((u8 *) v4 + 2);
            func_02060260();
            *(s32 *) ((u8 *) v1 + 0x3c) = 1;
            *(s32 *) ((u8 *) v1 + 0x38) = 0;
            (*(s32 *) ((u8 *) v1 + 0x28))++;
            func_0202ec14(0x1c);
        } else if (*(s32 *) ((u8 *) v1 + 0x3c) != 0 && ((*(s32 *) ((u8 *) v1 + 0x38))++) > 0x3c) {
            func_0202b284(0x1000);
            *(s32 *) ((u8 *) v1 + 0x3c) = 0;
            *(s32 *) ((u8 *) v1 + 0x38) = 0;
        }
    } else {
        v5 = func_0206e770();
        v6 = v5;
        if (*(u16 *) ((u8 *) v5 + 4) == 1) {
            v7 = *(u16 *) ((u8 *) v1 + 0x26);
            v8 = *(u16 *) ((u8 *) v6 + 2);
            if (v7 < v8 + 2 && v7 > v8 - 2) {
                v9 = *(u16 *) ((u8 *) v1 + 0x24);
                v10 = *(u16 *) ((u8 *) v6);
                if (v9 >= v10 + 2 || v9 <= v10 - 2) {
                    goto l76;
                }
            } else {
            l76:;
                v11 = v8 - v7;
                v12 = *(u16 *) ((u8 *) v6) - *(u16 *) ((u8 *) v1 + 0x24);
                v13 = v12 * v12 + v11 * v11;
                v14 = FX_Atan2Idx(v11, v12);
                v15 = *(u16 *) ((u8 *) v1 + 0x24);
                v16 = *(u16 *) ((u8 *) v1 + 0x26);
                v17 = 0;
                if (v13 > 0) {
                    v18 = v14 >> 4 << 1;
                    v19 = *(s16 *) ((u8 *) data_0207c53c + (v18 + 1 << 1));
                    v20 = *(s16 *) ((u8 *) data_0207c53c + (v18 << 1));
                    v21 = v1 + 0x3c;
                    do {
                        v22 = v17 * v19;
                        v23 = v17 * v20;
                        *(u16 *) ((u8 *) v1 + 0x24) = v15 + v22 / 0x1000;
                        *(u16 *) ((u8 *) v1 + 0x26) = v16 + v23 / 0x1000;
                        func_02060260();
                        (*(s32 *) ((u8 *) v21))++;
                        if (*(s32 *) ((u8 *) v1 + 0x3c) > 0x80) {
                            *(s32 *) ((u8 *) v1 + 0x28) = 0;
                            break;
                        }
                        v17 += 2;
                    } while (v13 > v17 * v17);
                }
                *(u16 *) ((u8 *) v1 + 0x24) = *(u16 *) ((u8 *) v6);
                *(u16 *) ((u8 *) v1 + 0x26) = *(u16 *) ((u8 *) v6 + 2);
            }
        } else {
            *(s32 *) ((u8 *) v1 + 0x28) = 0;
        }
        if (*(s32 *) ((u8 *) v1 + 0x28) == 0) {
            func_0202ebc4(0x1c);
        }
    }
    if (*(s32 *) ((u8 *) v1 + 0x2c) < 0xa && func_0203834c() < 0x654) {
        (*(s32 *) ((u8 *) v1 + 0x34))++;
        if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 4) {
            if (*(s32 *) ((u8 *) v1 + 0x34) ==
                *(s32 *) ((u8 *) data_020bce10 + (*(u8 *) ((u8 *) func_020197fc() + 0x30) << 2))) {
                v3 = 1;
            }
        } else if (*(s32 *) ((u8 *) v1 + 0x34) == 0x3c) {
            v3 = 1;
        }
        if (v3 == 1) {
            *(s32 *) ((u8 *) v1 + 0x34) = 0;
            *(s32 *) ((u8 *) func_0202f564((s32(*)()) func_020609a8, 0x11) + 0x20) = v1;
        }
    }
    if (func_02038374() != 2 && *(s32 *) ((u8 *) v1 + 0x2c) < 0xa) {
        return;
    }
    func_0202b284(0x1000);
    *(s32 *) ((u8 *) v1 + 0x34) = 0;
    if (*(s32 *) ((u8 *) v1 + 0x2c) >= 0xa) {
        func_0202ec14(0x2f);
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x1c)), 2);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0xa) = 2;
    }
    func_02038384(0);
    func_0202ebc4(0x1c);
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_020602a8;
}

void func_020602a8(void) {
    struct Unk020602a8Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            if (v1->mUnk_2c == 0) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_2c;
            if (v3 >= 0xa) {
                func_02019818(2);
            } else if (v3 == 0) {
                func_02019818(0);
            } else if (v3 <= 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_021123f4 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02060260(void) {
    struct Unk02060260Z *v1;
    struct Unk02059208X *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021123f8, 0, -1, 0x1000);
    v2->mUnk_06 = v1->mUnk_24;
    v2->mUnk_08 = v1->mUnk_26;
}

void func_02060194(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02112250 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0x28;
        data_0211224c = 0;
    } else {
        v3 = v2->mUnk_14;
        data_0211224c = v3;
        if (v3 >= 2) {
            data_0211224c = 0;
        }
    }
    func_020600b4();
    func_0205fffc();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205febc, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02060158;
    v1->mUnk_14 = (s32(*)()) func_0206013c;
    func_0202c1a0(1);
}

void func_02060158(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112250;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112250 = 0;
    }
}

void func_0206013c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205ffc8();
}

s32 func_020600b4(void) {
    s32 v1;
    struct Unk020600b4Y b4;

    b4.mUnk_00 = data_0208419c.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_((vu16 *) 0x4000050, 0, 0xc, 0, 0);
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0xc4 vs 0xb8); 28 words differ (first +0x8)
void func_0205fffc(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk0205fffcZ *) ((u8 *) v1) = *(struct Unk0205fffcZ *) ((u8 *) data_020841b8);
    }
    *(struct Unk0205fffcY *) ((u8 *) v1) = *(struct Unk0205fffcY *) ((u8 *) data_020841b8);
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b80 + 8) + 0x16) = *(s32 *) ((u8 *) &data_0211224c) + 0x30;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b80 + 0xc) + 0x16) = *(s32 *) ((u8 *) &data_0211224c) + 0x30;
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) b80 + 0x14) + 0x16) = *(s32 *) ((u8 *) &data_0211224c) + 0x30;
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02112254));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_021122bc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_02112324));
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_0211238c));
}

void func_0205ffc8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112254;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

// non-matching: size, frame: 20 bytes larger (0x120 vs 0x10c); 46 words differ (first +0x0)
void func_0205febc(void) {
    struct Unk0205febcZ *v1;
    s32 v2;
    struct Unk021139dc *v3;
    s32 (**v4)();
    s32 v5;

    v1 = func_0202f368();
    func_02019b4c(data_0211238c);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x960);
    }
    if (data_0211224c == 1) {
        v1->mUnk_40 = 0xa;
    } else {
        v1->mUnk_40 = 0x14;
    }
    func_0206d550(0x1e, v1->mUnk_40);
    func_0205fde8();
    v2 = 0;
    do {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v4 = &v1->mUnk_00[v2];
        v2++;
        *(s32 *) ((u8 *) v4 + 0x1c) = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x12c) >> 0x10);
    } while (v2 < 4);
    v1->mUnk_44 = 0;
    for (v5 = 1; v5 < 4; v5++) {
        if (*(s32 *) ((u8 *) v1 + (v1->mUnk_44 << 2) + 0x1c) < *(s32 *) ((u8 *) v1 + (v5 << 2) + 0x1c)) {
            v1->mUnk_44 = v5;
        }
    }
    v1->mUnk_00[0] = (s32(*)()) func_0205f21c;
}
