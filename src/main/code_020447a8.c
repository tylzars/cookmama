#include "main/code_020447a8.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_020453e0(void) {
    func_0202b284(0x2000);
    func_0202e5e0(&data_0210f03c);
}

void func_02045354(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02045270();
    func_020451f0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02045158, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02045318;
    func_0202c1a0(1);
}

void func_02045318(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0xcb; v1++) {
        ((s32 *) &data_0210ebfc)[v1] = 0;
    }
    func_020451bc();
}

s32 func_02045270(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02045270Z *) ((u8 *) b4) = *(struct Unk02045270Z *) ((u8 *) data_02082da8);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b8a04));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 16 bytes larger (0x90 vs 0x80); 24 words differ (first +0x8)
void func_020451f0(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk020451f0Z *) ((u8 *) v1) = *(struct Unk020451f0Z *) ((u8 *) data_02082de0);
    }
    *(struct Unk020451f0Y *) ((u8 *) v1) = *(struct Unk020451f0Y *) ((u8 *) data_02082de0);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210eac4));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210eb2c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210eb94));
    func_020383bc(0);
    func_02037fd8((u8 *) ((s32) data_0210eb94));
    func_0202e38c(3);
}

void func_020451bc(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210eac4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02045158(void) {
    struct Unk02045158Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x258);
    func_0206d550(0x36, 0xf);
    func_020450dc();
    func_02044fd8();
    v1->mUnk_00 = (s32(*)()) func_020450f0;
}

void func_020450f0(void) {
    void *v1;
    u8 b0[24];

    *(struct Unk020450f0Z *) ((u8 *) b0) = *(struct Unk020450f0Z *) ((u8 *) data_02082d94);
    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *(s32 *) ((u8 *) v1) = (s32) func_02044df4;
    func_02037f5c((u8 *) (*(s32 *) ((u8 *) b0 + (func_0202f6d0() << 2))));
}

s32 func_020450dc(void) {
    return func_02019b4c(data_0210eb94);
}

// non-matching: size, frame: 4 bytes smaller (0x100 vs 0x104); 24 words differ (first +0x0)
void func_02044fd8(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202b024(3, (void *) ((s32) data_0210eb2c), 0, -1, 0x80);
    *(s32 *) ((u8 *) &data_0210ebfc) = (s32) v1;
    func_0202b014(v1, 0x80, 0x60, 2);
    v2 = func_0202b024(3, (void *) ((s32) data_0210eb2c), 1, -1, 0);
    *(s32 *) ((u8 *) &data_0210ebfc + 4) = (s32) v2;
    func_0202b014(v2, 0x80, 0x60, 0);
    func_0202bd2c((struct Unk0202bd2cY *) (*(s32 *) ((u8 *) &data_0210ebfc + 4)));
    v3 = func_0202b024(3, (void *) ((s32) data_0210eb2c), 3, -1, 0);
    *(s32 *) ((u8 *) &data_0210ebfc + 0x328) = (s32) v3;
    func_0202b014(v3, -0x32, 0x60, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1f00 | 0x2000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1e | 0x20;
}

void func_02044df4(void) {
    struct Unk02044df4Z *v1;
    struct Unk0211399c *v2;
    struct Unk02044c4c *v3;
    struct Unk02044c4c *v4;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 2 || v1->mUnk_2c >= 0x64 || v1->mUnk_2e >= 0xf) {
        func_02044db0();
        return;
    }
    if (func_0202ac30(data_0210ebfc.mUnk_00[0], 0) != 0) {
        if ((v1->mUnk_24 & 2) == 0) {
            func_02037f40();
            v1->mUnk_24 = v1->mUnk_24 | 2;
        }
        data_0210ebfc.mUnk_328->mUnk_06 = v2->mUnk_00;
        data_0210ebfc.mUnk_328->mUnk_08 = v2->mUnk_02;
        if (func_02044ca0(8) == 0) {
            data_0210ebfc.mUnk_328->mUnk_06 = -0x32;
        } else {
            func_0202ec14(0x79);
            data_0210ebfc.mUnk_00[v1->mUnk_2c + 2] = func_0202b024(1, &data_0210eac4, 0, -1, 0);
            v3 = data_0210ebfc.mUnk_328;
            func_0202b014(data_0210ebfc.mUnk_00[v1->mUnk_2c + 2], v3->mUnk_06, v3->mUnk_08, 9);
            data_0210ebfc.mUnk_00[v1->mUnk_2c + 0x66] = func_0202b024(1, &data_0210eac4, 1, -1, 0);
            v4 = data_0210ebfc.mUnk_328;
            func_0202b014(data_0210ebfc.mUnk_00[v1->mUnk_2c + 0x66], v4->mUnk_06, v4->mUnk_08, 0xa);
            if (func_02044ca0(0xe) != 0) {
                func_0206ce88();
                v1->mUnk_2e = v1->mUnk_2e + 1;
            }
            v1->mUnk_2c = v1->mUnk_2c + 1;
        }
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    if (func_0202acbc(data_0210ebfc.mUnk_328, 0) != 0 && v2->mUnk_04 == 1) {
        return;
    }
    data_0210ebfc.mUnk_328->mUnk_06 = -0x32;
}

void func_02044db0(void) {
    struct Unk02044db0Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = v1->mUnk_2e;
    v3 = v2 >= 6 ? 0 : v2 >= 3 ? 1 : 2;
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02044d7c;
}

void func_02044d7c(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: size: 12 bytes larger (0xe8 vs 0xdc); 6 words differ (first +0xcc)
s32 func_02044ca0(s32 a0) {
    struct Unk02044ca0Z *v1;
    struct Unk02044c4c *v2;
    struct Unk02044ca0X *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = data_0210ebfc.mUnk_328;
    v3 = data_0210ebfc.mUnk_00[0];
    v4 = v2->mUnk_06;
    v5 = v3->mUnk_06;
    if (v4 - a0 >= v5 - 0x60 && v5 + 0x60 >= v4 + a0) {
        v6 = v2->mUnk_08;
        v7 = v3->mUnk_08;
        if (v6 - a0 < v7 - 0x30 || v7 + 0x30 < v6 + a0) {
            return 0;
        }
        v8 = v1->mUnk_2c;
        for (v9 = 0; v9 < v8; v9++) {
            if (v9 != v8 && func_02044c4c(data_0210ebfc.mUnk_00[v9 + 0x66], data_0210ebfc.mUnk_328, a0, a0) != 0) {
                return 0;
            }
            v8 = v1->mUnk_2c;
        }
        return 1;
    }
    return 0;
}

s32 func_02044c4c(struct Unk0210bc6c *a0, struct Unk02044c4c *a1, s32 a2, s32 a3) {
    s16 v1;
    s16 v2;
    s32 v3;

    v1 = a0->mUnk_08 - a1->mUnk_08;
    v2 = a0->mUnk_06 - a1->mUnk_06;
    v3 = a2 + a3;
    return v2 * v2 + v1 * v1 <= v3 * v3;
}

void func_02044ba4(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 3) {
        v2 = 2;
    }
    data_0210e7d4 = v2;
    func_020449c0();
    func_02044914();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020448a8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02044b4c;
    func_0202c1a0(1);
}

// non-matching: size: 12 bytes larger (0x64 vs 0x58); 17 words differ (first +0x10)
void func_02044b4c(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    func_0202dd48();
    func_0202b0f0();
    v1 = 0;
    v2 = 0;
    do {
        *(s32 *) ((u8 *) data_0210e8a0 + (v1 << 2)) = v2;
        v1++;
    } while (v1 < 0x21);
    v3 = (s32) &data_0210e924;
    do {
        func_0202e5e0((struct Unk020d34c4 *) v3);
        v2++;
        v3 += 0x68;
    } while (v2 < 4);
}

// non-matching: size: 4 bytes larger (0x190 vs 0x18c); 32 words differ (first +0x18)
s32 func_020449c0(void) {
    struct Unk020b8788 *v1;
    struct Unk02082ca0 *v2;
    struct Unk020449c0Z *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk020449c0Z b4;
    u8 b32[28];
    struct Unk020449c0Y b60;

    v1 = &data_020b8788;
    v2 = &data_02082ca0;
    v3 = &b4;
    for (v4 = 5; v4 != 0; v4--) {
        v3->mUnk_00 = v2->mUnk_00;
    }
    v5 = data_0210e7d4 * 0xa;
    v3->mUnk_00.mUnk_00 = v2->mUnk_00.mUnk_00;
    OS_SPrintf((char *) (b60.mUnk_04 + 0x19), (char *) data_020b87a8, *(s16 *) ((u8 *) data_020b855c + v5));
    OS_SPrintf((char *) (b60.mUnk_0c + 0x19), (char *) data_020b87b0, data_020b855c[data_0210e7d4].mUnk_00);
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4, 0);
    func_0202e4c4(b32, 0);
    func_0202e4c4(&b60, 0);
    OS_SPrintf((char *) v1->mUnk_19, (char *) data_020b87b8, data_020b855c[data_0210e7d4].mUnk_00);
    func_0202e404(0, 1, 5, 8, v1);
    if (data_0210e7d4 == 0) {
        func_0202e404(0, 1, 9, 4, data_020b87c0);
    }
    func_02038554();
    if (data_0210e7d4 != 0) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1b00;
    } else {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1f00;
    }
    v6 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v6;
    return v6;
}

// non-matching: size: 4 bytes larger (0xb0 vs 0xac); 14 words differ (first +0x8)
void func_02044914(void) {
    s32 v2;
    struct Unk020379c8 *v1;
    struct Unk020379c8 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_02082cf4.mUnk_00;
    }
    func_020379c8(&b0, 0x18, data_020b855e[data_0210e7d4].mUnk_00);
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_0210e924);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210e98c);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210e9f4);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210ea5c);
    func_020383bc(0);
    func_0202e38c(3);
}

// non-matching: size: 4 bytes larger (0x70 vs 0x6c); 9 words differ (first +0x2c)
void func_020448a8(void) {
    struct Unk020448a8Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    func_02044794();
    func_020446ac();
    v2 = 0;
    do {
        data_0210e828[v2] = 0;
        v3 = v2 << 1;
        v2++;
        *(s16 *) ((u8 *) data_0210e7d8 + v3) = -1;
    } while (v2 < 0x1e);
    v1->mUnk_00 = (s32(*)()) func_020447a8;
}

void func_020447a8(void) {
    s32 (**v1)();
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    v2 = data_0210e7d4;
    if (v2 != 2) {
        v3 = 0;
        if (data_020b8560[v2].mUnk_00 > 0) {
            v4 = 0x10;
            do {
                func_0206d8e0(v3, &data_0210e924, 0xf0, v4, v3 + 2);
                v3++;
                v4 += 0x20;
            } while (v3 < data_020b855c[data_0210e7d4].mUnk_04);
        }
        func_0206d8e0(0xa, &data_0210e924, 0x10, 0x10, 0x10);
        *v1 = (s32(*)()) func_02044204;
        return;
    }
    func_0206d914(0, &data_0210e98c, 0xf0, 0x10, 0);
    *v1 = (s32(*)()) func_020445d8;
}
