#include "main/code_02059c34.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_020552c0.h"
#include "main/code_020590d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0205a794(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    if (v1->mUnk_30 == 1 && data_02111cec == 0x11) {
        v2 = 4;
    } else {
        v3 = v1->mUnk_34;
        v2 = v3 < 8 ? 1 : v3 < 0x10 ? 2 : 3;
    }
    v1->mUnk_1c = func_0202b024(1, &data_02111d5c, v2, -1, 1);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_24;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_26;
    v1->mUnk_1c->mUnk_0a = 0x3c - v1->mUnk_30;
    v4 = data_02111cec;
    switch (v4) {
        case 2:
            func_0205a618();
            break;
        case 0xf:
            func_0205a54c();
            break;
        case 5:
            func_0205a448();
            break;
        case 7:
            func_0205a37c();
            break;
        case 0x12:
            func_0205a2c4();
            break;
    }
    v1->mUnk_00 = (s32(*)()) func_0205a720;
}

void func_0205a720(void) {
    struct Unk0205a720Y *v1;
    s32 v2;
    struct Unk0205a720Z *v3;

    v1 = func_0202f368();
    v1->mUnk_38 = v1->mUnk_38 + 1;
    if (v1->mUnk_38 > 4) {
        func_0205a6c0();
        v1->mUnk_00 = (s32(*)()) func_0205a6b4;
        v1->mUnk_38 = 0;
        return;
    }
    v2 = data_02111cec;
    if (v2 == 1) {
        return;
    }
    if (v2 == 0xc) {
        return;
    }
    if (v2 != 0x11) {
        v3 = v1->mUnk_1c;
        v3->mUnk_06 = v3->mUnk_06 + 4;
    }
}

void func_0205a6c0(void) {
    struct Unk0205a6c0Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = 0;
    if (v1->mUnk_30 == 1) {
        if (data_02111cec == 0x11) {
            return;
        }
        v2 = 3;
    }
    v3 = v1->mUnk_34;
    if (v3 >= 8) {
        v2 = v3 < 0x10 ? v2 + 1 : v2 + 2;
    }
    func_0202bfe4(v1->mUnk_1c, v2);
}

void func_0205a6b4(void) {
    func_0202f368();
}

void func_0205a618(void) {
    struct Unk0205a37cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0205a37cZ *v4;
    struct Unk0205a37cZ *v5;

    v1 = func_0202f368();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x70) {
        v3 = v2 * 0x924;
        v1->mUnk_1c->mUnk_0e = v3 / 0x70 + 0x6db;
        v4 = v1->mUnk_1c;
        v4->mUnk_0c = v4->mUnk_0e;
        return;
    }
    v1->mUnk_1c->mUnk_0e = 0x1000;
    v5 = v1->mUnk_1c;
    v5->mUnk_0c = v5->mUnk_0e;
}

void func_0205a54c(void) {
    struct Unk0205a37cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0205a37cZ *v4;
    s32 v5;
    struct Unk0205a37cZ *v6;
    struct Unk0205a37cZ *v7;

    v1 = func_0202f368();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x18) {
        v3 = v2 << 0xb;
        v1->mUnk_1c->mUnk_0e = v3 / 0x18 + 0x800;
        v4 = v1->mUnk_1c;
        v4->mUnk_0c = v4->mUnk_0e;
        return;
    }
    if (v2 >= 0x28) {
        v5 = v2 - 0x28 << 0xb;
        v1->mUnk_1c->mUnk_0e = 0x1000 - v5 / 0x18;
        v6 = v1->mUnk_1c;
        v6->mUnk_0c = v6->mUnk_0e;
        return;
    }
    v1->mUnk_1c->mUnk_0e = 0x1000;
    v7 = v1->mUnk_1c;
    v7->mUnk_0c = v7->mUnk_0e;
}

// non-matching: order: 2 words differ (first +0xb8)
void func_0205a448(void) {
    struct Unk0205a37cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0205a37cZ *v4;
    s32 v5;
    struct Unk0205a37cZ *v6;
    struct Unk021139dc *v7;
    s32 v8;
    struct Unk0205a37cZ *v9;

    v1 = func_0202f368();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 8) {
        v3 = v2 * 0x333;
        v1->mUnk_1c->mUnk_0e = v3 / 8 + 0xccc;
        v4 = v1->mUnk_1c;
        v4->mUnk_0c = v4->mUnk_0e;
        return;
    }
    if (v2 >= 0x28) {
        v5 = (v2 - 0x28) * 0x333;
        v1->mUnk_1c->mUnk_0e = 0x1000 - v5 / 8;
        v6 = v1->mUnk_1c;
        v6->mUnk_0c = v6->mUnk_0e;
        return;
    }
    v7 = func_0206eab8();
    v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
    v8 = (u32) ((u16) (v7->mUnk_00 >> 0x10 >> 0xf) << 0x10) >> 4;
    v1->mUnk_1c->mUnk_0e = 0x1000 - v8 / 0x14;
    v9 = v1->mUnk_1c;
    v9->mUnk_0c = v9->mUnk_0e;
}

void func_0205a37c(void) {
    struct Unk0205a37cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0205a37cZ *v4;
    s32 v5;
    struct Unk0205a37cZ *v6;
    struct Unk0205a37cZ *v7;

    v1 = func_0202f368();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x20) {
        v3 = v2 * 0x4cc;
        v1->mUnk_1c->mUnk_0e = v3 / 0x20 + 0xb33;
        v4 = v1->mUnk_1c;
        v4->mUnk_0c = v4->mUnk_0e;
        return;
    }
    if (v2 >= 0x30) {
        v5 = (v2 - 0x30) * 0x333;
        v1->mUnk_1c->mUnk_0e = 0x1000 - v5 / 0x10;
        v6 = v1->mUnk_1c;
        v6->mUnk_0c = v6->mUnk_0e;
        return;
    }
    v1->mUnk_1c->mUnk_0e = 0x1000;
    v7 = v1->mUnk_1c;
    v7->mUnk_0c = v7->mUnk_0e;
}

void func_0205a2c4(void) {
    struct Unk0205a2c4Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x20) {
        v3 = v2 * 0x555;
        v1->mUnk_1c->mUnk_0c = v3 / 0x18 + 0xaaa;
        return;
    }
    if (v2 < 0x38) {
        v1->mUnk_1c->mUnk_0c = 0x1000;
        return;
    }
    v4 = (v2 - 0x40) * 0xaaa;
    v1->mUnk_1c->mUnk_0c = 0x1000 - v4 / 0x18;
}

void func_0205a230(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_02111bf4 = 0;
    func_0205a134();
    func_0205a0cc();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205a034, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0205a1f4;
    v1->mUnk_14 = (s32(*)()) func_0205a1d8;
    func_0202c1a0(1);
}

void func_0205a1f4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02111bf4;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02111bf4 = 0;
    }
}

void func_0205a1d8(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205a098();
}

// non-matching: size, frame: 4 bytes larger (0xa8 vs 0xa4); 14 words differ (first +0x0)
s32 func_0205a134(void) {
    struct Unk0205a134 *v1;
    s32 v2;
    s8 v3;
    s32 v4;
    struct Unk0205a134Z b0;

    b0.mUnk_00 = data_02083ef0.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    v1 = b0.mUnk_00.mUnk_04;
    v2 = func_020197fc()->mUnk_14 >= 4;
    v3 = v2 + 0x30;
    v1->mUnk_17 = v3;
    b0.mUnk_00.mUnk_08->mUnk_17 = v3;
    b0.mUnk_00.mUnk_0c->mUnk_17 = v3;
    func_0202e4c4(&b0, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v4 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v4;
    return v4;
}

void func_0205a0cc(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02083f0c.mUnk_00;
    func_0202e0b8(v1, &data_02111c18);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02111c80);
    func_02037fd8(data_02111c80);
}

void func_0205a098(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111c18;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 2);
}

void func_0205a034(void) {
    struct Unk02055238Z *v1;
    s32 v2;

    v1 = func_0202f368();
    func_02019b4c(data_02111c80);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x12c);
    v2 = func_020197fc()->mUnk_14;
    if (v2 > 6) {
        v2 = 0;
    }
    v1->mUnk_5c = data_020bc168[v2];
    func_02059e98();
    v1->mUnk_00 = (s32(*)()) func_02059e0c;
}

// non-matching: size, frame: 20 bytes larger (0x1b0 vs 0x19c); 51 words differ (first +0x4)
void func_02059e98(void) {
    struct Unk02059e98W *v1;
    s32 v2;
    s32 v3;
    struct Unk02059e98X *v4;
    s32 v5;
    struct Unk02059e98X *v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = 0;
    v3 = 0;
    do {
        *(struct Unk020553c0Y **) ((u8 *) v1 + (v2 << 2) + 0x1c) = func_0202b024(1, &data_02111c18, 0, -1, 0);
        v4 = &v1->mUnk_00[v2];
        (*(struct Unk02059e98Y **) ((u8 *) v4 + 0x1c))->mUnk_06 = v2 == 0 ? 0x36 : 0x66;
        v2++;
        (*(struct Unk02059e98Y **) ((u8 *) v4 + 0x1c))->mUnk_08 = 0x50;
        (*(struct Unk02059e98Y **) ((u8 *) v4 + 0x1c))->mUnk_0a = 0x32;
    } while (v2 <= 1);
    v5 = 0;
    do {
        v6 = &v1->mUnk_00[v5 + 2];
        *(struct Unk020553c0Y **) ((u8 *) v6 + 0x1c) =
            func_0202b024(1, &data_02111c18, ((v5 + 1) % 0xa << 1) + 0xb, -1, 0);
        v7 = (v5 % 3 << 5) + 0xa0;
        v8 = v5 / 3 << 5;
        v5++;
        (*(struct Unk020553c0Y **) ((u8 *) v6 + 0x1c))->mUnk_06 = v7;
        (*(struct Unk020553c0Y **) ((u8 *) v6 + 0x1c))->mUnk_08 = v8 + 0x30;
        (*(struct Unk020553c0Y **) ((u8 *) v6 + 0x1c))->mUnk_0a = 0x32;
    } while (v5 < 0xa);
    v1->mUnk_4c = func_0202b024(1, &data_02111c18, 0x1f, -1, 0);
    v1->mUnk_4c->mUnk_06 = 0xd0;
    v1->mUnk_4c->mUnk_08 = 0x90;
    v1->mUnk_4c->mUnk_0a = 0x32;
}

// non-matching: size, frame: 4 bytes larger (0x90 vs 0x8c); 17 words differ (first +0x0)
void func_02059e0c(void) {
    void *v1;
    s32 v2;
    u8 b0[20];

    v1 = func_0202f368();
    *(struct Unk02059e0cZ *) ((u8 *) b0) = *(struct Unk02059e0cZ *) ((u8 *) data_02083edc);
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    v2 = func_0202f6d0();
    OS_SPrintf((char *) ((s32) data_02111bf8), (char *) (*(s32 *) ((u8 *) b0 + (v2 << 2))),
               (s32) func_0206e94c(*(s32 *) ((u8 *) v1 + 0x5c), 0));
    func_02037f5c((u8 *) ((s32) data_02111bf8));
    *(s32 *) ((u8 *) v1) = (s32) func_02059c34;
}

// non-matching: regs, order: 14 words differ (first +0x1c)
void func_02059c34(void) {
    struct Unk02059c34X *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 *v5;
    s32 *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;

    v1 = func_0202f368();
    v2 = v1->mUnk_54;
    if (v2 == 0) {
        v3 = 0;
        v4 = 0;
        v5 = &v1->mUnk_50;
        v6 = &v1->mUnk_54;
        do {
            v7 = v3 + 2;
            if (func_0202ac30(v1->mUnk_1c[v7], v4) != 0) {
                func_0202ec14(0x60);
                v8 = v1->mUnk_1c[v7];
                func_0202c03c(v8, v8->mUnk_18 + 1);
                v9 = v1->mUnk_50;
                v1->mUnk_50 = v9 % 0xa * 0xa;
                v10 = v3 + 1;
                *v5 = *v5 + v10 % 0xa;
                v11 = v1->mUnk_50;
                func_0202c03c(v1->mUnk_1c[0], v11 / 0xa);
                v12 = v1->mUnk_50;
                func_0202c03c(v1->mUnk_20, v12 % 0xa);
                *v6 = *v6 + 1;
                v1->mUnk_58 = v7;
            }
            v3++;
        } while (v3 < 0xa);
        if (v1->mUnk_54 == 0 && func_0202ac30(v1->mUnk_4c, 0) != 0) {
            func_0202ec14(0x60);
            v13 = v1->mUnk_4c;
            func_0202c03c(v13, v13->mUnk_18 + 1);
            v1->mUnk_60 = 1;
        }
    } else {
        v1->mUnk_54 = v2 + 1;
        if (v1->mUnk_54 == 8) {
            v1->mUnk_54 = 0;
            v14 = v1->mUnk_1c[v1->mUnk_58];
            func_0202c03c(v14, v14->mUnk_18 - 1);
        }
    }
    if (func_02038374() != 2 && v1->mUnk_60 != 1) {
        return;
    }
    v1->mUnk_54 = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02059b8c;
}
