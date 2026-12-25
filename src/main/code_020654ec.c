#include "main/code_020654ec.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_020546d8.h"
#include "main/code_020552c0.h"
#include "main/code_02062f34.h"
#include "main/code_02064878.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02065e78(void) {
    struct Unk02065e78Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_46 == 0) {
        func_0206de68(0x70, 0x88, 2, -1);
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_40;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v4 = v2->mUnk_00;
        if (v4 < 0x80) {
            return;
        }
        if (v4 > 0x90) {
            return;
        }
        v5 = v2->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        func_0206dc78(2);
        v1->mUnk_40 = 1;
        v1->mUnk_42 = v2->mUnk_00;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v6 = v2->mUnk_00;
        if (v6 > v1->mUnk_42) {
            v1->mUnk_40 = 0;
            func_0206dc78(1);
            return;
        }
        v7 = v2->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x58) {
                func_0202bfe4(v1->mUnk_30, 6);
                func_0202ec14(0x21);
                v1->mUnk_40 = 2;
            }
            v1->mUnk_42 = v2->mUnk_00;
            return;
        }
        v1->mUnk_40 = 0;
        func_0206dc78(1);
        return;
    }
    if (func_0202bdf4(v1->mUnk_30) == 0) {
        return;
    }
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
}

void func_02065d74(void) {
    struct Unk02065d74X *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_46 = v1->mUnk_46 + 1;
    if (v1->mUnk_40 == 0) {
        if (v1->mUnk_46 == 0x1e) {
            v1->mUnk_46 = 0;
            v1->mUnk_40 = 1;
        }
        return;
    }
    v2 = v1->mUnk_46 * 0x98;
    v1->mUnk_30->mUnk_06 = 0x88 - v2 / 0x1e;
    if (v1->mUnk_46 != 0x1e) {
        return;
    }
    func_0206ce88();
    v1->mUnk_46 = 0;
    v1->mUnk_40 = 0;
    func_0202bda4(v1->mUnk_30);
    func_0202c03c(v1->mUnk_30, 0);
    v1->mUnk_30->mUnk_1a = 0;
    v1->mUnk_30->mUnk_06 = 0x88;
    func_0202bda4(v1->mUnk_34);
    func_0202c03c(v1->mUnk_34, 4);
    v1->mUnk_34->mUnk_1a = 0;
    v1->mUnk_38 = v1->mUnk_38 + 1;
    if (v1->mUnk_38 < 5) {
        v1->mUnk_3c = 0;
    } else {
        v1->mUnk_3c = v1->mUnk_3c + 1;
    }
}

void func_02065d68(void) {
    func_0202f368();
}

void func_02065cfc(void) {
    struct Unk02065cfcY *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112c10, 5, -1, 0);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_28;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_2a;
    v1->mUnk_1c->mUnk_0a = 0xf;
    v1->mUnk_00 = (s32(*)()) func_02065ca4;
}

void func_02065ca4(void) {
    struct Unk02063b84Y *v1;
    s32 v2;

    v1 = func_0202f368();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24 << 4;
    v1->mUnk_1c->mUnk_1a = 0x10 - v2 / 0x20;
    if (v1->mUnk_24 != 0x20) {
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_02065be4(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02112acc = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0xa;
        data_02112ad0 = 0;
    } else {
        data_02112ad0 = v2->mUnk_14;
    }
    func_02065ac8();
    func_02065a18();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02065958, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02065ba8;
    v1->mUnk_14 = (s32(*)()) func_02065b8c;
    func_0202c1a0(1);
}

void func_02065ba8(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112acc;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112acc = 0;
    }
}

void func_02065b8c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_020659e4();
}

s32 func_02065ac8(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02065ac8Z *) ((u8 *) b4) = *(struct Unk02065ac8Z *) ((u8 *) data_0208450c);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 2, (void *) ((s32) data_020bd810));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0xb4 vs 0xb0); 11 words differ (first +0x8)
void func_02065a18(void) {
    s32 v2;
    struct Unk02065a18X *v1;
    struct Unk02065a18X b0;
    u8 b40[40];

    v1 = &b0;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_02084544.mUnk_00;
    }
    b0.mUnk_00.mUnk_08->mUnk_16 = data_02112ad0 + 0x30;
    b0.mUnk_00.mUnk_0c->mUnk_16 = data_02112ad0 + 0x30;
    b0.mUnk_10->mUnk_16 = data_02112ad0 + 0x30;
    b0.mUnk_14->mUnk_16 = data_02112ad0 + 0x30;
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_02112ad4);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_02112b3c);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02112ba4);
}

void func_020659e4(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112ad4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02065958(void) {
    struct Unk02055238Z *v1;
    s32 v2;

    v1 = func_0202f368();
    func_02019b4c(data_02112ba4);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x834);
    }
    v2 = data_02112ad0 == 0 ? 5 : 0xa;
    v1->mUnk_5c = v2;
    func_0206d550(0x28, v1->mUnk_5c);
    func_02065864();
    v1->mUnk_00 = (s32(*)()) func_02065820;
}

// non-matching: size, frame: 32 bytes larger (0x114 vs 0xf4); 44 words differ (first +0x4)
void func_02065864(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s16 v9;
    s32 v10;
    s16 v11;
    s32 v12;
    s32 v13;
    u8 b4[16];

    v1 = (s32) data_020844fc;
    v2 = (s32) b4;
    v3 = (s32) func_0202f368();
    v4 = 3;
    do {
        v5 = *(u16 *) ((u8 *) v1);
        v6 = v1 + 2;
        v7 = *(u16 *) ((u8 *) v6);
        v1 = v6 + 2;
        v4--;
        *(u16 *) ((u8 *) v2) = v5;
        v8 = v2 + 2;
        *(u16 *) ((u8 *) v8) = v7;
        v2 = v8 + 2;
    } while (v4 != 0);
    *(u16 *) ((u8 *) v2) = *(u16 *) ((u8 *) v1);
    func_0202b284(0x1000);
    v9 = 0;
    v10 = *(s32 *) ((u8 *) &data_02112ad0) == 0 ? 7 : 2;
    v11 = v10;
    if (v11 <= 0) {
        return;
    }
    do {
        v12 = v3 + (v9 << 2);
        *(s32 *) ((u8 *) v12 + 0x1c) = (s32) func_0202b024(1, (void *) ((s32) &data_02112ad4), v9, -1, 0x1082);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v12 + 0x1c) + 6) = 0x80;
        v13 = v9 << 1;
        v9++;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v12 + 0x1c) + 8) = 0x60;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v12 + 0x1c) + 0xa) = *(s16 *) ((u8 *) b4 + v13);
    } while (v9 < v11);
}

void func_02065820(void) {
    struct Unk02065820Z *v1;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    v1->mUnk_38 = func_0202f564((s32(*)()) func_02064cc0, 0x15);
    v1->mUnk_00 = (s32(*)()) func_0206565c;
}

// non-matching: size: 4 bytes larger (0x160 vs 0x15c); 37 words differ (first +0x68)
void func_020656c4(void) {
    struct Unk020656c4Y *v1;
    s16 v2;
    s32 v3;
    s16 v4;
    struct Unk0207c53c *v5;
    s32 v6;
    s32 (**v7)();
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    if (v1->mUnk_58 == 0) {
        func_02065864();
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if (v1->mUnk_58 <= 0x1e) {
        v2 = 0;
        v3 = data_02112ad0 == 0 ? 7 : 2;
        v4 = v3;
        if (v4 <= 0) {
            return;
        }
        v5 = data_0207c53c;
        do {
            v6 = v1->mUnk_58;
            v7 = &v1->mUnk_00[v2];
            v8 = v5->mUnk_00[((v6 << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
            (*(struct Unk020656c4Z **) ((u8 *) v7 + 0x1c))->mUnk_06 = v8 / 0x1000 + 0x80;
            v9 = v1->mUnk_58;
            v2++;
            v10 = -*(s16 *) ((u8 *) v5 + ((v9 << 0xf) / 0x1e >> 4 << 2)) << 6;
            (*(struct Unk020656c4Z **) ((u8 *) v7 + 0x1c))->mUnk_08 = v10 / 0x1000 + 0x60;
        } while (v2 < v4);
        return;
    }
    v1->mUnk_38 = func_0202f564((s32(*)()) func_02064cc0, 0x15);
    v1->mUnk_58 = 0;
    v1->mUnk_00[0] = (s32(*)()) func_0206565c;
}

void func_0206565c(void) {
    struct Unk0206565cZ *v1;

    v1 = func_0202f368();
    data_020bd658[v1->mUnk_3c]();
    if (v1->mUnk_3c == 5) {
        v1->mUnk_00 = (s32(*)()) func_020654ec;
        return;
    }
    if (v1->mUnk_44 >= 2) {
        return;
    }
    if (func_02038374() != 2) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02065420;
}

void func_020654ec(void) {
    struct Unk020654ecW *v1;
    s32 v2;
    struct Unk0207c53c *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v1->mUnk_58 = v1->mUnk_58 + 1;
    v2 = v1->mUnk_58;
    if (v2 <= 0x1e) {
        v3 = data_0207c53c;
        v4 = v3->mUnk_00[((v2 << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
        v1->mUnk_1c->mUnk_06 = v4 / 0x1000 - 0x80;
        v5 = v1->mUnk_58;
        v6 = -*(s16 *) ((u8 *) v3 + ((v5 << 0xf) / 0x1e >> 4 << 2)) << 6;
        v1->mUnk_1c->mUnk_08 = v6 / 0x1000 + 0x60;
        if (data_02112ad0 != 0) {
            return;
        }
        v1->mUnk_34->mUnk_06 = v1->mUnk_1c->mUnk_06;
        v1->mUnk_34->mUnk_08 = v1->mUnk_1c->mUnk_08;
        return;
    }
    v1->mUnk_58 = 0;
    v1->mUnk_38->mUnk_10 = 1;
    func_0206ce88();
    v1->mUnk_54 = v1->mUnk_54 + 1;
    if (v1->mUnk_54 < v1->mUnk_5c || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_3c = 0;
        v1->mUnk_00 = (s32(*)()) func_020656c4;
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02065420;
}
