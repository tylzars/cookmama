#include "main/code_0205f254.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

struct Unk0202f35c *func_0205fde8(void) {
    void *v1;
    struct Unk020553c0Y *v2;
    s32 v3;
    s32 v4;
    struct Unk0202f35c *v5;
    struct Unk0202f35c *v6;
    struct Unk0202f35c *v7;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_02112254, 0, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x14;
    v3 = data_0211224c == 1 ? 2 : 4;
    for (v4 = 0; v4 < 4; v4++) {
        if (v4 < v3) {
            v5 = func_0202f564((s32(*)()) func_0205fd40, 0x10);
            v5->mUnk_1c = v1;
            v5->mUnk_28 = v4;
            v6 = func_0202f564((s32(*)()) func_0205fa38, 0x10);
            v6->mUnk_1c = v1;
            v6->mUnk_28 = v4;
        }
        v7 = func_0202f564((s32(*)()) func_0205f3fc, 0x10);
        v7->mUnk_1c = v1;
        v7->mUnk_28 = v4;
    }
    return v7;
}

// non-matching: order: 8 words differ (first +0x3c)
void func_0205fd40(void) {
    struct Unk0205fd40Y *v1;

    v1 = func_0202f368();
    v1->mUnk_20 = func_0202b024(1, data_021122bc, 6, -1, 0);
    if (data_0211224c != 1) {
        v1->mUnk_20->mUnk_06 = (v1->mUnk_28 << 6) + 0x28;
    } else {
        v1->mUnk_20->mUnk_06 = (v1->mUnk_28 << 7) + 0x48;
    }
    v1->mUnk_20->mUnk_08 = 0x90;
    v1->mUnk_20->mUnk_0a = 5;
    v1->mUnk_20->mUnk_1a = 0x10;
    v1->mUnk_00 = (s32(*)()) func_0205fc00;
}

void func_0205fc00(void) {
    struct Unk0205fc00X *v1;
    struct Unk021139ac *v2;
    s32 v3;
    struct Unk0205fc00Z *v4;
    s32 *v5;
    struct Unk0205fc00Z *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 *v13;

    v1 = func_0202f368();
    v2 = func_0206e764();
    if (func_02038374() == 0) {
        return;
    }
    v3 = v1->mUnk_28;
    v4 = v1->mUnk_1c;
    if (v4->mUnk_1c[v3] > 0) {
        v5 = v4->mUnk_1c;
        v5[v3] = v5[v3] - 1;
    }
    v6 = v1->mUnk_1c;
    if (v6->mUnk_2c != 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        return;
    }
    v7 = v1->mUnk_20;
    v8 = v7->mUnk_06;
    v9 = v2->mUnk_00;
    if (v9 < v8 - 0x20) {
        return;
    }
    if (v9 > v8 + 0x20) {
        return;
    }
    v10 = v7->mUnk_08;
    v11 = v2->mUnk_02;
    if (v11 < v10 - 0x30) {
        return;
    }
    if (v11 > v10 + 0x30) {
        return;
    }
    v12 = v1->mUnk_28;
    v13 = v6->mUnk_1c;
    v13[v12] = v13[v12] + 0x96;
    if (v1->mUnk_1c->mUnk_1c[v1->mUnk_28] >= 0x384) {
        v1->mUnk_1c->mUnk_1c[v1->mUnk_28] = 0x383;
    }
    v1->mUnk_1c->mUnk_2c = v1->mUnk_28 + 1;
    func_0202bfe4(v1->mUnk_20, 0);
    func_0202ec14(0x3d);
    v1->mUnk_20->mUnk_1a = 0x1f;
    v1->mUnk_00 = (s32(*)()) func_0205fba4;
}

void func_0205fba4(void) {
    struct Unk0205fba4X *v1;

    v1 = func_0202f368();
    if (v1->mUnk_1c->mUnk_2c != v1->mUnk_28 + 1) {
        return;
    }
    if (func_0202bdf4(v1->mUnk_20) == 0) {
        return;
    }
    v1->mUnk_1c->mUnk_2c = 0;
    v1->mUnk_20->mUnk_1a = 0x10;
    v1->mUnk_00 = (s32(*)()) func_0205fc00;
}

void func_0205fa38(void) {
    struct Unk0205fa38X *v1;
    struct Unk0205fa38Z *v2;

    v1 = func_0202f368();
    if (data_0211224c == 1) {
        v1->mUnk_24 = func_0202b024(1, data_02112324, v1->mUnk_28 * 6, -1, 0);
        v1->mUnk_24->mUnk_06 = v1->mUnk_28 * 0x66 + 0x4c;
        v1->mUnk_24->mUnk_08 = 0x30;
        v1->mUnk_24->mUnk_0a = 0xa;
    } else {
        v1->mUnk_20 = func_0202b024(1, data_02112324, data_020bcdf0[v1->mUnk_28], -1, 0);
        v1->mUnk_20->mUnk_06 = (v1->mUnk_28 + 1) * 0x33;
        v1->mUnk_20->mUnk_08 = 0x30;
        v1->mUnk_20->mUnk_0a = 0xb;
        v1->mUnk_24 = func_0202b024(1, data_02112324, data_020bce00[v1->mUnk_28] * 6 + 4, -1, 0);
        v1->mUnk_24->mUnk_06 = (v1->mUnk_28 + 1) * 0x33;
        v1->mUnk_24->mUnk_08 = 0x30;
        v1->mUnk_24->mUnk_0a = 0xa;
    }
    v2 = v1->mUnk_1c;
    v2->mUnk_38 = v2->mUnk_38 + 1;
    v1->mUnk_00 = (s32(*)()) func_0205f8dc;
}

void func_0205f8dc(void) {
    struct Unk0205f8dcX *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;

    v1 = func_0202f368();
    if (func_02038374() == 0) {
        return;
    }
    v2 = v1->mUnk_1c->mUnk_1c[v1->mUnk_28];
    if (v2 == 0) {
        v1->mUnk_2c = v1->mUnk_2c + 1;
    } else if (v2 < 0x12c) {
        v1->mUnk_2c = v1->mUnk_2c + 8;
    } else if (v2 < 0x258) {
        v1->mUnk_2c = v1->mUnk_2c + 0x20;
    } else {
        v1->mUnk_2c = v1->mUnk_2c + 0x40;
    }
    if (data_0211224c == 1) {
        if (v1->mUnk_2c >= 0x9600) {
            v1->mUnk_2c = 0x95ff;
        }
        v3 = v1->mUnk_2c;
        v4 = v3 / 0x1e00;
        v5 = v4 + v1->mUnk_28 * 6;
    } else {
        if (v1->mUnk_2c >= 0x4b00) {
            v1->mUnk_2c = 0x4aff;
        }
        v6 = v1->mUnk_2c;
        v4 = v6 / 0xf00;
        v5 = v4 + (data_020bce00[v1->mUnk_28] * 6 + 4);
    }
    v7 = v1->mUnk_24;
    if (v5 != v7->mUnk_18) {
        func_0202c03c(v7, v5);
    }
    func_0205f774(v4);
    if (func_0202ac30(v1->mUnk_24, 0) != 0) {
        v1->mUnk_00 = (s32(*)()) func_0205f59c;
    }
}

// non-matching: regs, order: 4 words differ (first +0xe0)
void func_0205f774(s32 a0) {
    struct Unk0205f774Y *v1;
    struct Unk021139dc *v2;
    s32 v3;
    struct Unk020553c0Y *v4;
    s32 v5;
    struct Unk021139dc *v6;
    u16 v7;
    struct Unk0205f774Z *v8;
    s32 v9;
    struct Unk021139dc *v10;
    u16 v11;
    struct Unk0205f774Z *v12;

    v1 = func_0202f368();
    if (a0 < 2) {
        return;
    }
    v2 = func_0206eab8();
    v3 = v2->mUnk_04;
    v2->mUnk_00 = v3 * v2->mUnk_00 + v2->mUnk_08;
    if ((u16) ((u32) ((v2->mUnk_00 >> 0x10) * 0x14) >> 0x10) != 0) {
        return;
    }
    if (a0 == 4) {
        v3 = 2;
    } else {
        v3 = 1;
    }
    v4 = func_0202b024(1, data_021122bc, 0, v3, 0x40);
    v5 = v1->mUnk_24->mUnk_14;
    v6 = func_0206eab8();
    v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
    if (v5 == 0) {
        v7 = v6->mUnk_00 >> 0x10;
    } else {
        v7 = (u32) ((v6->mUnk_00 >> 0x10) * v5) >> 0x10;
    }
    v8 = v1->mUnk_24;
    v4->mUnk_06 = v8->mUnk_06 - (v8->mUnk_14 >> 1) + v7;
    v9 = v1->mUnk_24->mUnk_16;
    v10 = func_0206eab8();
    v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
    if (v9 == 0) {
        v11 = v10->mUnk_00 >> 0x10;
    } else {
        v11 = (u32) ((v10->mUnk_00 >> 0x10) * v9) >> 0x10;
    }
    v12 = v1->mUnk_24;
    v4->mUnk_08 = v12->mUnk_08 - (v12->mUnk_16 >> 1) + v11;
    v4->mUnk_0a = 0;
}

void func_0205f59c(void) {
    struct Unk0205f59cW *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0205f59cZ *v8;
    struct Unk0205f59cZ *v9;
    struct Unk0205f59cZ *v10;
    s32 v11;

    v1 = func_0202f368();
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v2 = v1->mUnk_30;
    v3 = (s16) ((struct Unk0205f59cV *) data_0207c53c)[(v2 << 0xf) / 0x3c >> 4].mUnk_00 * 0x70;
    v1->mUnk_24->mUnk_08 = 0x30 - v3 / 0x1000;
    if (data_0211224c != 1) {
        v1->mUnk_20->mUnk_08 = v1->mUnk_24->mUnk_08;
    }
    v4 = v1->mUnk_30;
    if (v4 == 1) {
        if (data_0211224c == 1) {
            v5 = v1->mUnk_2c;
            v6 = v5 / 0x1e00;
        } else {
            v7 = v1->mUnk_2c;
            v6 = v7 / 0xf00;
        }
        if ((u32) (v6 - 2) <= 1) {
            func_0205f4f0(0);
            func_0206ce88();
            v8 = v1->mUnk_1c;
            v8->mUnk_30 = v8->mUnk_30 + 1;
            return;
        }
        func_0205f4f0(1);
        return;
    }
    if (v4 == 0x1e) {
        if (data_0211224c == 1) {
            func_0202c03c(v1->mUnk_24, v1->mUnk_28 * 6);
        } else {
            func_0202c03c(v1->mUnk_24, data_020bce00[v1->mUnk_28] * 6 + 4);
        }
        v9 = v1->mUnk_1c;
        v9->mUnk_3c = v9->mUnk_3c + 1;
        if (func_020197fc()->mUnk_16 == 4) {
            return;
        }
        v10 = v1->mUnk_1c;
        v11 = v10->mUnk_38;
        if (v11 < v10->mUnk_40) {
            v10->mUnk_38 = v11 + 1;
        } else {
            v1->mUnk_10 = 1;
        }
        return;
    }
    if (v4 == 0x3c) {
        v1->mUnk_30 = 0;
        v1->mUnk_2c = 0;
        v1->mUnk_00 = (s32(*)()) func_0205f8dc;
    }
}

// non-matching: order: 9 words differ (first +0x60)
struct Unk020553c0Y *func_0205f4f0(s32 a0) {
    struct Unk02038e60Z *v1;
    s32 v2;
    struct Unk020553c0Y *v3;

    v1 = func_0202f368();
    if (a0 == 0) {
        v2 = 0;
        func_0202ec14(8);
    } else {
        v2 = 1;
        func_0202ec14(0xa);
    }
    v3 = func_0202b024(1, &data_02112254, 0, v2, 0x40);
    if (data_0211224c != 1) {
        v3->mUnk_06 = (v1->mUnk_28 + 1) * 0x33;
    } else {
        v3->mUnk_06 = v1->mUnk_28 * 0x66 + 0x4c;
    }
    v3->mUnk_08 = 0x30;
    v3->mUnk_0a = 0;
    return v3;
}

void func_0205f3fc(void) {
    struct Unk0205f3fcY *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    v1->mUnk_20 = func_0202b024(1, &data_02112254, v2 % 3 * 5 + 4, -1, 0);
    v1->mUnk_20->mUnk_06 = v1->mUnk_28 * 0x38 + 0x2c;
    v1->mUnk_20->mUnk_08 = 0x60;
    v1->mUnk_20->mUnk_0a = 0xf;
    v1->mUnk_24 = func_0202b024(1, data_021122bc, 0, 3, 0);
    v1->mUnk_24->mUnk_06 = (v1->mUnk_28 + 1) * 0x33;
    v1->mUnk_24->mUnk_08 = 0x30;
    v1->mUnk_24->mUnk_0a = 0xe;
    v1->mUnk_00 = (s32(*)()) func_0205f254;
}

// non-matching: size, frame: 8 bytes larger (0x1b0 vs 0x1a8); 43 words differ (first +0x0)
void func_0205f254(void) {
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
    u8 b0[20];

    v1 = (s32) func_0202f368();
    v2 = *(s32 *) ((u8 *) &data_0211224c);
    v3 = v1;
    v4 = (s32) b0;
    *(struct Unk0205f254Z *) ((u8 *) v4) = *(struct Unk0205f254Z *) ((u8 *) data_0208418c);
    v5 = 3;
    if (v2 == 1) {
        v1 = *(s32 *) ((u8 *) v3 + 0x28);
        v4 = v1 / 2;
    } else {
        v1 = *(s32 *) ((u8 *) v3 + 0x28);
    }
    if (v2 != 1) {
        v4 = v1;
    }
    v6 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x1c) + (v4 << 2) + 0x1c);
    v7 = 0;
    if (v6 != 0) {
        v8 = v6 / 0x12c;
        v5 = v8 + 4;
        v7 = v8 + 1;
    }
    if (v5 == *(u16 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x24) + 0x18)) {
        return;
    }
    if ((v2 != 1 || (v1 & 1) != 1) && func_02038374() != 0 && func_0201e140() == 0) {
        v9 = *(s32 *) ((u8 *) v3 + 0x1c);
        v10 = *(s32 *) ((u8 *) v9 + 0x44);
        if (v10 == v4) {
            func_0202ebc4(0x6a);
            func_0202ebc4(0x6b);
            func_0202ebc4(0x6c);
            func_0202ec14(*(s32 *) ((u8 *) b0 + (v7 << 2)));
        } else if (*(s32 *) ((u8 *) v9 + (v10 << 2) + 0x1c) < *(s32 *) ((u8 *) v9 + (v4 << 2) + 0x1c)) {
            *(s32 *) ((u8 *) v9 + 0x44) = v4;
            func_0202ebc4(0x6a);
            func_0202ebc4(0x6b);
            func_0202ebc4(0x6c);
            func_0202ec14(*(s32 *) ((u8 *) b0 + (v7 << 2)));
        }
    }
    func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x24)), v5);
    func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x20)),
                  (*(s32 *) ((u8 *) v3 + 0x28) % 3 + 1) * 5 +
                      *(s32 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x1c) + (v4 << 2) + 0x1c) / 0x12c);
}
