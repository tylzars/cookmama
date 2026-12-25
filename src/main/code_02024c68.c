#include "main/code_02024c68.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02023e84.h"
#include "main/code_020243c0.h"
#include "main/code_02025e9c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 4 bytes smaller (0x298 vs 0x29c); 32 words differ (first +0x1c)
void func_02024f6c(void) {
    struct Unk02024f6cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                func_02025f2c();
                if (func_02019758(data_020d45a4)->mUnk_14 != 5) {
                    func_0201cfa4(data_020d49f4);
                }
                v1->mUnk_28 = func_0202b024(1, &data_020d464c, 0, -1, 0);
                func_0202b014(v1->mUnk_28, 0x80, 0x60, 0x32);
                v1->mUnk_2c = func_0202b024(1, &data_020d464c, 1, -1, 0);
                func_0202b014(v1->mUnk_2c, 0x80, 0x60, 0x33);
                v1->mUnk_30 = func_0202b024(1, &data_020d464c, 2, -1, 0);
                func_0202b014(v1->mUnk_30, 0x80, 0x60, 0x34);
                func_0202bc4c(v1->mUnk_30, 0xf);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                v1->mUnk_20 = 3;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 2;
                func_0202bc4c(v1->mUnk_28, v1->mUnk_1c);
                if (v1->mUnk_1c < 0x1f) {
                    return;
                }
                func_0202bc4c(v1->mUnk_28, 0x1f);
                func_0202bc4c(v1->mUnk_2c, 0x1f);
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v3 = v1->mUnk_1c;
                if (v3 <= 2) {
                    v4 = v1->mUnk_28;
                    v4->mUnk_0c = v4->mUnk_0c + 0x100;
                    v5 = v1->mUnk_28;
                    v5->mUnk_0e = v5->mUnk_0c;
                    return;
                }
                if (v3 <= 9) {
                    v6 = v1->mUnk_28;
                    v6->mUnk_0c = v6->mUnk_0c - 0x200;
                    v7 = v1->mUnk_28;
                    v7->mUnk_0e = v7->mUnk_0c;
                    if (v1->mUnk_1c != 4) {
                        return;
                    }
                    func_0202dd68(3);
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0;
                v8 = v1->mUnk_28;
                v8->mUnk_0c = v8->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                break;
            case 3:
                if (data_020d4594 == 1) {
                    v1->mUnk_20 = 0x63;
                }
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        if (data_020d4590 != 5) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_28));
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_2c));
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_30));
        func_0201c9a8();
        func_02025f18();
        v1->mUnk_10 = 1;
    }
}

void func_02024e64(s32 a0) {
    s32 v6;
    s32 v4;
    s32 v5;
    s32 v2;
    s32 v3;
    s32 v7;
    struct Unk0202f35c *v8;
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    v2 = 0xa;
    if (a0 == data_020d459c - 1) {
        v3 = data_020d45a0;
        v4 = v3 % 0xa;
        v5 = v1->mUnk_16;
        if (v4 != 0) {
            v2 = v4;
        }
        if ((v5 == 1 || (v5 == 3 && data_020d457c == 0)) && func_020194b8() == 0x4c) {
            func_0202f564((s32(*)()) func_02024c68, 0x21);
        }
    }
    v6 = 0;
    if (v2 <= 0) {
        return;
    }
    v7 = a0 * 0xa;
    do {
        v8 = func_0202f564((s32(*)()) func_020243c0, 0x21);
        v8->mUnk_24 = v6;
        v6++;
        v8->mUnk_28 = data_020d45a8[v7];
        v7++;
    } while (v6 < v2);
}

// non-matching: size: 8 bytes smaller (0x1f4 vs 0x1fc); 43 words differ (first +0x18)
void func_02024c68(void) {
    struct Unk020d3328 *v1;
    struct Unk02024c68X *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk021139dc *v6;
    u16 v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = func_020197fc();
    v2 = func_0202f368();
    if (data_020d4590 == 4) {
        v2->mUnk_20 = 0x63;
    }
    v3 = v2->mUnk_20;
    switch (v3) {
        case 0:
            v4 = 0;
            v5 = 0;
            while (TRUE) {
                v6 = func_0206eab8();
                v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                v7 = (u16) (v6->mUnk_00 >> 0x10 >> 0xe);
                v8 = 1 << v7;
                if ((v4 & v8) != 0) {
                    continue;
                }
                v4 |= v8;
                v2->mUnk_50[v5] = func_0202b024(1, data_020d4a5c, -1, v7, 0);
                func_0202beb4(v2->mUnk_50[v5]);
                v2->mUnk_24 = v5 + 6;
                if (v5 == 0) {
                    func_02024340((struct Unk020241f0 *) v2);
                } else {
                    v2->mUnk_50[v5]->mUnk_06 = v2->mUnk_50[0]->mUnk_06 + v5 * 0x28;
                    v2->mUnk_50[v5]->mUnk_08 = v2->mUnk_50[0]->mUnk_08;
                    v2->mUnk_50[v5]->mUnk_0a = v2->mUnk_50[0]->mUnk_0a;
                }
                v5++;
                if (v5 < 4) {
                    continue;
                }
                break;
            }
            if (v1->mUnk_16 == 3) {
                v2->mUnk_50[0]->mUnk_0e = 0;
                v9 = v2->mUnk_50[0];
                v9->mUnk_0c = v9->mUnk_0e;
            }
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            for (v10 = 0; v10 < 4; v10++) {
                if (func_0202ac30(v2->mUnk_50[v10], 0) != 0 && v2->mUnk_50[v10]->mUnk_0c != 0) {
                    func_0202ec14(0x73);
                }
            }
            break;
        case 0x63:
            func_0202b1a0((struct Unk0206dd7c **) v2->mUnk_50);
            func_0202b1a0((struct Unk0206dd7c **) v2->mUnk_54);
            func_0202b1a0((struct Unk0206dd7c **) v2->mUnk_58);
            func_0202b1a0((struct Unk0206dd7c **) v2->mUnk_5c);
            v2->mUnk_10 = 1;
            break;
    }
}
