#include "main/code_02049618.h"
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
#include "main/code_0203058c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02048c94.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0204a1a0(void) {
    s32 (**v1)();
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;

    v1 = func_0202f368();
    func_0206e764();
    v2 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_d0;
    v3 = v2->mUnk_08;
    if (v3 > 0x29) {
        v2->mUnk_08 = v3 - 5;
        v4 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_04;
        v4->mUnk_08 = v4->mUnk_08 - 5;
    }
    v5 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00;
    v6 = v5->mUnk_08;
    if (v6 > -0x1e) {
        v5->mUnk_08 = v6 - 0xa;
        if ((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00->mUnk_08 > -0x1e) {
            return;
        }
        func_0202ec14(0x24);
        return;
    }
    v5->mUnk_08 = -0x64;
    (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00->mUnk_0a = 0;
    *v1 = (s32(*)()) func_02049e3c;
}

void func_02049f80(void) {
    struct Unk02049f80Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 *v6;
    s32 v7;
    struct Unk0210bc6c *v8;

    v1 = func_0202f368();
    if (v1->mUnk_28 == 0) {
        if (func_0202bdf4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_108) == 0) {
            return;
        }
        v2 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100;
        if (v2->mUnk_08 < 0) {
            v3 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_108;
            func_0202b014(v2, (s16) (v3->mUnk_06 - 0x14), v3->mUnk_08,
                          (s16) ((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00->mUnk_0a - 1));
        }
        v4 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100;
        v4->mUnk_08 = v4->mUnk_08 + 4;
        if ((*v1->mUnk_24 & 4) != 0) {
            v5 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00;
            if ((*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 < v5->mUnk_08) {
                return;
            }
            func_0202c03c(v5, 4);
            (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 = -0x32;
            v1->mUnk_10 = 1;
            return;
        }
        if ((*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 < 0x47) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) data_0210fbe0);
        if (v1->mUnk_2c == 0) {
            (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00->mUnk_08 = 0x47;
            v6 = v1->mUnk_24;
            *v6 = *v6 | 0x800;
            (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 = -0x32;
            v7 = *v1->mUnk_30;
            if (v7 == 0) {
                func_0202ec14(0x26);
            } else if (v7 == 1) {
                func_0202ec14(0x27);
            } else {
                func_0202ec14(0x28);
            }
            func_0202ec14(0x29);
            v1->mUnk_10 = 1;
            return;
        }
        func_0202bfe4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_100, 0);
        v1->mUnk_28 = 1;
        return;
    }
    if ((*v1->mUnk_24 & 4) != 0) {
        v8 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00;
        if ((*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 < v8->mUnk_08) {
            return;
        }
        func_0202c03c(v8, 4);
        (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 = -0x32;
        v1->mUnk_10 = 1;
        return;
    }
    if (func_0202bdf4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_100) == 0) {
        return;
    }
    func_0202c03c((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00, 4);
    (*(struct Unk0210fad8 *) data_0210fad8).mUnk_100->mUnk_08 = -0x32;
    v1->mUnk_10 = 1;
}

void func_02049e3c(void) {
    struct Unk0203058cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    struct Unk0210bc6c *v7;
    s32 v8;

    v1 = func_0202f368();
    func_0206e764();
    v2 = v1->mUnk_24;
    if ((v2 & 4) == 0) {
        if ((v2 & 0x800) != 0) {
            for (v3 = 0; v3 <= 1; v3++) {
                v4 = v3 + 0x2e;
                if (func_0202bdf4(data_0210fad8[v4]) != 0) {
                    v5 = func_0206eab8();
                    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                    if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((v1->mUnk_24 & 1) != 0) {
                            func_0202bfe4(data_0210fad8[v4], 6);
                        } else {
                            func_0202bfe4(data_0210fad8[v4], 7);
                        }
                        v6 = func_0206eab8();
                        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                        data_0210fad8[v4]->mUnk_06 = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        v7 = data_0210fad8[0];
        v8 = v7->mUnk_08;
        if (v8 < 0xfa) {
            v7->mUnk_08 = v8 + 2;
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02049d90(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    for (v2 = 0; v2 < 0x16; v2++) {
        data_0210f8a8.mUnk_00[v2] = 0;
    }
    func_02049c94();
    func_02049c14();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02049bb8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02049d00;
    func_0202c1a0(1);
}

void func_02049d00(void) {
    s32 v3;
    struct Unk020d34c4 *v4;
    s32 v5;
    struct Unk020d3328 *v1;
    struct Unk020d34c4 *v2;

    v1 = func_020197fc();
    func_0202dd48();
    if (v1->mUnk_16 == 1) {
        func_0202b148(4);
        func_0202b220(0x2000);
        v2 = &data_0210f900;
        v3 = 0;
        do {
            if (v3 != 1) {
                func_0202e5e0(v2);
            }
            v3++;
            v2++;
        } while (v3 < 4);
        v1->mUnk_17c = (s32(*)()) func_0204953c;
        return;
    }
    func_0202b0f0();
    v4 = &data_0210f900;
    v5 = 0;
    do {
        func_0202e5e0(v4);
        v5++;
        v4++;
    } while (v5 < 4);
}

s32 func_02049c94(void) {
    s32 v1;
    struct Unk02049c94Y b0;

    b0.mUnk_00 = data_02083198.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b0, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_02049c14(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020831b4.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210f900);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210f968);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210f9d0);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210fa38);
    func_020383bc(0);
    func_0202e38c(3);
}

// non-matching: size: 4 bytes larger (0x60 vs 0x5c); 7 words differ (first +0x28)
void func_02049bb8(void) {
    struct Unk02049bb8Y *v1;
    s32 v2;
    struct Unk02049bb8Z *v3;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_28 = v2;
    v1->mUnk_2c = 1;
    v1->mUnk_56 = v2;
    v1->mUnk_58 = v2;
    v1->mUnk_5a = v2;
    do {
        v3 = &v1->mUnk_00[v2];
        v2++;
        *(s16 *) ((u8 *) v3 + 0x2e) = -1;
    } while (v2 < 0x14);
    func_02049b1c();
    func_02049a00();
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_02049b30;
}

void func_02049b30(void) {
    s32 v2;
    s32 (**v1)();
    s32 v3;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    v2 = 0;
    v3 = 0x10;
    do {
        func_0206d8e0(v2, &data_0210f968, 0xf0, v3, v2);
        v2++;
        v3 += 0x20;
    } while (v2 < 6);
    func_0206d8e0(6, &data_0210f968, 0x10, 0x10, 6);
    *v1 = (s32(*)()) func_02049618;
}

s32 func_02049b1c(void) {
    return func_02019b4c(data_0210fa38);
}

void func_02049a00(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    func_0202f368();
    v1 = func_0202b024(1, &data_0210f900, 0, -1, 0);
    data_0210f8a8.mUnk_50 = v1;
    func_0202b014(v1, 0x80, 0x60, 0x18);
    for (v2 = 1; v2 < 0x14; v2++) {
        data_0210f8a8.mUnk_00[v2] = func_0202b024(1, &data_0210f968, 7, -1, 0x2000);
        func_0202b014(data_0210f8a8.mUnk_00[v2], -0x64, 0x10, 0x17);
    }
    v3 = func_0202b024(1, &data_0210f968, 0xc, -1, 0x2000);
    data_0210f8a8.mUnk_00[0] = v3;
    func_0202b014(v3, 0x80, 0x60, 0x17);
    v4 = func_0202b024(1, &data_0210f968, 0xd, -1, 0);
    data_0210f8a8.mUnk_54 = v4;
    func_0202b014(v4, 0x1e, 0xa0, 0x17);
}

void func_02049618(void) {
    struct Unk02049618Z *v1;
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
    struct Unk021139dc *v12;
    s32 v13;
    s32 v14;
    struct Unk02049618X *v15;
    s32 v16;
    s32 v17;
    s32 v18;

    v1 = func_0202f368();
    func_0206e770();
    if (func_0202ac30(data_0210f8a8.mUnk_54, 0) != 0) {
        func_0202ec14(1);
        func_0202c03c(data_0210f8a8.mUnk_54, 0xe);
        func_0203773c(v1->mUnk_2c >= 2 ? 0 : 2);
        v1->mUnk_00 = (s32(*)()) func_02049560;
        return;
    }
    v2 = v1->mUnk_24;
    if ((v2 & 4) != 0) {
        if (v1->mUnk_2c < 0x14) {
            v1->mUnk_24 = v2 & 0xfffb;
        } else {
            v1->mUnk_28 = v1->mUnk_28 + 1;
            if (v1->mUnk_28 >= 0x1e) {
                v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
                v1->mUnk_28 = 0;
            }
        }
    }
    v3 = func_0206d7c8();
    if (v3 == 6 && v1->mUnk_5a == 0 && (v1->mUnk_24 & 4) == 0) {
        v4 = v1->mUnk_2c;
        if (v4 == 0) {
            func_0202ec14(4);
            return;
        }
        if (v4 >= 0x14) {
            v5 = 0;
            v6 = 0x10;
            do {
                func_0206d8e0(v5, &data_0210f968, 0xf0, v6, v5);
                v5++;
                v6 += 0x20;
            } while (v5 < 5);
            if (v1->mUnk_58 < 4) {
                func_0206d8e0(5, &data_0210f968, 0xf0, 0xb0, 5);
            }
        }
        v1->mUnk_2c = v1->mUnk_2c - 1;
        data_0210f8a8.mUnk_00[v1->mUnk_2c]->mUnk_06 = -0x64;
        if (v1->mUnk_2e[v1->mUnk_2c] == 5) {
            if (v1->mUnk_58 >= 4) {
                func_0206d8e0(5, &data_0210f968, 0xf0, 0xb0, 5);
            }
            v1->mUnk_58 = v1->mUnk_58 - 1;
        }
        func_0202ec14(0x15);
        v1->mUnk_56 = v1->mUnk_56 - (v1->mUnk_2e[v1->mUnk_2c] != 5 ? 3 : 0xa);
        return;
    }
    if (v1->mUnk_2c >= 0x14) {
        return;
    }
    v7 = 0;
    v8 = 0xa;
    v9 = 0;
    v10 = 0;
    v11 = 5;
    do {
        if (v3 == v7) {
            func_0202ec14(0x19);
            func_0202c03c(data_0210f8a8.mUnk_00[v1->mUnk_2c], v7 + 7);
            if (v7 != 5) {
                v12 = func_0206eab8();
                v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
                v13 = v1->mUnk_2c;
                func_0202b014(data_0210f8a8.mUnk_00[v13],
                              (s16) ((u16) ((u32) ((v12->mUnk_00 >> 0x10) * 0xa) >> 0x10) + 0x7b), v10,
                              (s16) (0x17 - v13));
            } else {
                v14 = v1->mUnk_2c;
                func_0202b014(data_0210f8a8.mUnk_00[v14], 0x80, v9, (s16) (0x17 - v14));
            }
            v15 = (struct Unk02049618X *) func_0202f564((s32(*)()) func_02049594, 0x15);
            v16 = v7 != 5 ? 3 : 0xa;
            v15->mUnk_1e = 0x60 - v1->mUnk_56 - v16;
            v15->mUnk_1c = v1->mUnk_2c;
            v15->mUnk_20 = &v1->mUnk_5a;
            v15->mUnk_24 = &v1->mUnk_24;
            v1->mUnk_5a = v1->mUnk_5a + 1;
            v1->mUnk_56 = v1->mUnk_56 + v16;
            v1->mUnk_2e[v1->mUnk_2c] = v7;
            v1->mUnk_2c = v1->mUnk_2c + 1;
            if (v7 == 5 && (v17 = v1->mUnk_58) < 4) {
                v1->mUnk_58 = v17 + 1;
                if (v1->mUnk_58 >= 4) {
                    func_0206d788(v11);
                }
            }
        }
        v7++;
    } while (v7 < 6);
    if (v1->mUnk_2c < 0x14) {
        return;
    }
    for (v18 = 0; v18 < 6; v18++) {
        if (v18 != 5 || v1->mUnk_58 < 4) {
            func_0206d788(v18);
        }
    }
}
