#include "main/code_0205e5cc.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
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
#include "main/code_0205d8ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0205f21c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x6a);
    func_02038384(1);
    *v1 = (s32(*)()) func_0205f1b0;
}

void func_0205f1b0(void) {
    struct Unk0205f1b0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    func_0206e770();
    v2 = 0;
    if (func_020197fc()->mUnk_16 != 4 && v1->mUnk_3c == v1->mUnk_40) {
        v2 = 1;
    }
    if (func_02038374() != 2 && v2 != 1) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205f0e4;
}

void func_0205f0e4(void) {
    struct Unk0205f0e4Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_30;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_40;
            v4 = v1->mUnk_30;
            if (v4 == v3) {
                func_02019818(0);
            } else {
                v5 = v3 << 3;
                if (v4 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_02112250 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0205f000(void) {
    void *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = 0;
    *(s32 *) ((u8 *) &data_02112110) = v3;
    if (*(s16 *) ((u8 *) v2 + 0x16) == 4) {
        *(u8 *) ((u8 *) v2 + 0x31) = 3;
        *(s32 *) ((u8 *) data_0211210c) = (s32) data_020bcb98;
    } else {
        if (*(s16 *) ((u8 *) v2 + 0x14) != 0) {
            v3 = 1;
        }
        *(s32 *) ((u8 *) data_0211210c) = v3 * 0x3c + (s32) data_020bcb98;
    }
    func_0205ef00();
    func_0205ee58();
    func_0202f564((s32(*)())((s32) func_0202caf0), 0xff01);
    func_0202f564((s32(*)())((s32) func_0206e77c), 5);
    func_0202f564((s32(*)())((s32) func_0206e494), 5);
    func_0202f224(1);
    func_0202f564((s32(*)())((s32) func_0205edb0), 0x10);
    *(s32 *) ((u8 *) v1) = (s32) func_0205efc4;
    *(s32 *) ((u8 *) v1 + 0x14) = (s32) func_0205efa8;
    func_0202c1a0(1);
}

void func_0205efc4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112110;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112110 = 0;
    }
}

void func_0205efa8(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205ee24();
}

s32 func_0205ef00(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0205ef00Z *) ((u8 *) b4) = *(struct Unk0205ef00Z *) ((u8 *) data_02084104);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 2, (void *) ((s32) data_020bcc10));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 8 bytes larger (0xb0 vs 0xa8); 16 words differ (first +0x8)
void func_0205ee58(void) {
    struct Unk0205ee58Y *v1;
    s32 v2;
    struct Unk0205ee58X *v3;
    s32 v4;
    s8 v5;
    struct Unk0205ee58Y b0;
    struct Unk0205ee58T b40;

    v1 = &b0;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_0208413c.mUnk_00;
    }
    v3 = b40.mUnk_08;
    v4 = func_020197fc()->mUnk_14 == 0 ? 0 : 2;
    v5 = v4 + 0x30;
    v3->mUnk_16 = v5;
    b40.mUnk_0c->mUnk_16 = v5;
    b40.mUnk_10->mUnk_16 = v5;
    b40.mUnk_14->mUnk_16 = v5;
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_02112114);
    func_0202e0b8((struct Unk020226d0 *) (&b40), &data_0211217c);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_021121e4);
}

void func_0205ee24(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112114;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0205edb0(void) {
    struct Unk0205edb0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    func_02019b4c(data_021121e4);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0xe10);
    func_0206df1c(&data_02112114);
    v2 = func_020197fc()->mUnk_14 == 0 ? 3 : 5;
    v1->mUnk_60 = v2;
    func_0206d550(0x1a, v1->mUnk_60);
    func_0205ec20();
    v1->mUnk_00 = (s32(*)()) func_0205ebdc;
}

// non-matching: size, frame: 16 bytes smaller (0x180 vs 0x190); 50 words differ (first +0x4)
void func_0205ec20(void) {
    struct Unk0205ec20W *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0205ec20X *v6;
    s32 v7;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_0211217c, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_0a = 0x14;
    v2 = 0;
    v3 = 0;
    v4 = -1;
    do {
        v5 = v2 + 1;
        *(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c) = func_0202b024(2, &data_0211217c, 0, v4, 0);
        (*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_06 =
            ((struct Unk0205ec20T *) data_0211210c)->mUnk_00[v2].mUnk_00 + 0x80;
        (*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_08 =
            ((struct Unk0205ec20T *) data_0211210c)->mUnk_00[v2].mUnk_02 + 0x60;
        (*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_0a = 0xf;
        func_0202b464(*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c),
                      ((struct Unk0205ec20T *) data_0211210c)->mUnk_14[v2].mUnk_00,
                      ((struct Unk0205ec20T *) data_0211210c)->mUnk_14[v2].mUnk_02,
                      ((struct Unk0205ec20T *) data_0211210c)->mUnk_14[v2].mUnk_04,
                      ((struct Unk0205ec20T *) data_0211210c)->mUnk_14[v2].mUnk_06);
        (*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_24->mUnk_18 = 1;
        (*(struct Unk0210c0bc **) ((u8 *) v1 + (v5 << 2) + 0x1c))->mUnk_1a = 0;
        v6 = &v1->mUnk_00[v2];
        v7 = ((struct Unk0205ec20T *) data_0211210c)->mUnk_14[v2].mUnk_06;
        v2++;
        *(s32 *) ((u8 *) v6 + 0x3c) = v7;
    } while (v2 < 5);
    v1->mUnk_34 = func_0202b024(1, &data_02112114, 0, -1, 0);
    v1->mUnk_34->mUnk_06 = 0x80;
    v1->mUnk_34->mUnk_08 = 0x60;
    v1->mUnk_34->mUnk_0a = 0xa;
    v1->mUnk_34->mUnk_1a = 0;
}

void func_0205ebdc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0x80, 0x60, 0, 0);
    *v1 = (s32(*)()) func_0205e6f4;
}

void func_0205e5cc(void) {
    struct Unk0205e5ccY *v1;
    s32 v2;
    struct Unk0207c53c *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v1->mUnk_5c = v1->mUnk_5c + 1;
    v2 = v1->mUnk_5c;
    if (v2 <= 0x1e) {
        v3 = data_0207c53c;
        v4 = v3->mUnk_00[((v2 << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
        v1->mUnk_1c->mUnk_06 = v4 / 0x1000 - 0x80;
        v5 = v1->mUnk_5c;
        v6 = -*(s16 *) ((u8 *) v3 + ((v5 << 0xf) / 0x1e >> 4 << 2)) << 6;
        v1->mUnk_1c->mUnk_08 = v6 / 0x1000 + 0x60;
        return;
    }
    v1->mUnk_5c = 0;
    func_0206ce88();
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if (v1->mUnk_58 < v1->mUnk_60 || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_00 = (s32(*)()) func_0205e4d8;
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205e40c;
}
