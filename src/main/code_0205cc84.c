#include "main/code_0205cc84.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_0205b34c.h"
#include "main/code_0205bfd4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size, frame: 52 bytes smaller (0x158 vs 0x18c); 34 words differ (first +0x0)
void func_0205d760(void) {
    struct Unk0205d760Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_48;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x70) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0xb0) {
            return;
        }
        if (v5 > 0xc0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 > v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x88) {
                func_0202bfe4(v1->mUnk_34, 3);
                func_0202ec14(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 7;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size, frame: 52 bytes smaller (0x158 vs 0x18c); 34 words differ (first +0x0)
void func_0205d5d4(void) {
    struct Unk0205d448Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_48;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x90) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 > v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x68) {
                func_0202bfe4(v1->mUnk_34, 4);
                func_0202ec14(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mUnk_00;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 8;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size, frame: 52 bytes smaller (0x158 vs 0x18c); 34 words differ (first +0x0)
void func_0205d448(void) {
    struct Unk0205d448Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_48;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 > 0x60) {
            return;
        }
        if (v4 < 0x50) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 < v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 >= 0x88) {
                func_0202bfe4(v1->mUnk_34, 5);
                func_0202ec14(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mUnk_00;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 9;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

// non-matching: size, frame: 52 bytes smaller (0x170 vs 0x1a4); 34 words differ (first +0x0)
void func_0205d2a4(void) {
    struct Unk0205d2a4Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_48;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x66) {
            return;
        }
        if (v4 > 0x96) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 > 0x78) {
            return;
        }
        if (v5 < 0x68) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 < v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x66 && v7 <= 0x96) {
            if (v6 >= 0xa0) {
                func_0202bfe4(v1->mUnk_34, 7);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (v1->mUnk_4e == 0x18) {
        func_0202ec14(0x42);
    }
    if (func_0202bdf4(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_10 = 1;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d184(void) {
    struct Unk0205d184X *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (v1->mUnk_48 == 0) {
        if (v1->mUnk_4e == 0x1e) {
            v1->mUnk_4e = 0;
            v1->mUnk_48 = 1;
        }
        return;
    }
    v2 = v1->mUnk_4e * 0xa8;
    v1->mUnk_34->mUnk_06 = 0x88 - v2 / 0x1e;
    if (v1->mUnk_4e != 0x1e) {
        return;
    }
    func_0206ce88();
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    func_0202bda4(v1->mUnk_34);
    func_0202c03c(v1->mUnk_34, 0);
    v1->mUnk_34->mUnk_1a = 0;
    v1->mUnk_34->mUnk_06 = 0x88;
    func_0202bda4(v1->mUnk_38);
    func_0202c03c(v1->mUnk_38, 4);
    v1->mUnk_38->mUnk_1a = 0;
    v1->mUnk_40 = v1->mUnk_40 + 1;
    if (v1->mUnk_40 < 5 || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_44 = 0;
        return;
    }
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d178(void) {
    func_0202f368();
}

void func_0205d0fc(void) {
    struct Unk0205d0fcY *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, data_02111fd4, 2, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0xa0;
    v1->mUnk_1c->mUnk_08 = 0x88;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = 0;
    v1->mUnk_14 = (s32(*)()) func_0205cf14;
    v1->mUnk_00 = (s32(*)()) func_0205cf24;
}

// non-matching: regs, order: 14 words differ (first +0x17c)
void func_0205cf24(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 != 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = 2;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 5) {
            func_0202c03c(v1->mUnk_1c, 0);
            v1->mUnk_1c->mUnk_06 = 0x88;
            v1->mUnk_1c->mUnk_08 = 0x70;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 6) {
            func_0202c03c(v1->mUnk_1c, 1);
            v1->mUnk_1c->mUnk_06 = 0x88;
            v1->mUnk_1c->mUnk_08 = 0xa0;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 7) {
            func_0202c03c(v1->mUnk_1c, 2);
            v1->mUnk_1c->mUnk_06 = 0x80;
            v1->mUnk_1c->mUnk_08 = 0x88;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 8) {
            func_0202c03c(v1->mUnk_1c, 3);
            v1->mUnk_1c->mUnk_06 = 0x70;
            v1->mUnk_1c->mUnk_08 = 0x88;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 != 9) {
            return;
        }
        func_0202c03c(v1->mUnk_1c, 0);
        v1->mUnk_1c->mUnk_06 = 0x7e;
        v1->mUnk_1c->mUnk_08 = 0x88;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = (s16) ((struct Unk0205cf24X *) data_0207c53c)[v3 + ((u32) (v3 >> 4) >> 0x1b) >> 9].mUnk_00 * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_0205cf14(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

void func_0205ce80(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02111e2c = 0;
    func_0205cd64();
    func_0205ccfc();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205cc84, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0205ce44;
    v1->mUnk_14 = (s32(*)()) func_0205ce28;
    func_0202c1a0(1);
}

void func_0205ce44(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111e2c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111e2c = 0;
    }
}

void func_0205ce28(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205ccc8();
}

s32 func_0205cd64(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0205cd64Z *) ((u8 *) b4) = *(struct Unk0205cd64Z *) ((u8 *) data_02083fe8);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 2, (void *) ((s32) data_020bc7f0));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x80 vs 0x68); 21 words differ (first +0x0)
void func_0205ccfc(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];

    v1 = &b0;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_02084020.mUnk_00;
    }
    func_0202e0b8(&b0, &data_02111e30);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_02111e98);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02111f00);
}

void func_0205ccc8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111e30;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0205cc84(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_02019b4c(data_02111f00);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x258);
    func_0205cba8();
    *v1 = (s32(*)()) func_0205cb64;
}
