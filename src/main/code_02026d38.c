#include "main/code_02026d38.h"
#include "code_020015b0.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "registers.h"

// non-matching: size: 8 bytes smaller (0x7cc vs 0x7d4); 226 words differ (first +0xc)
void func_02026d38(void) {
    struct Unk02026d38V *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk02026d38W *v9;
    s32 v10;
    struct Unk02026d38W *v11;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    struct Unk0210bc6c **v18;
    s32 v19;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 7) {
        switch (v2) {
            case 0:
                v1->mUnk_2c = func_0202b024(1, &data_020d4c78, -1, 1, 0);
                func_0202b014(v1->mUnk_2c, 0x80, 0x60, 0x3a);
                func_0202bea8(v1->mUnk_2c, 0);
                v1->mUnk_30 = func_0202b024(1, &data_020d4c78, -1, 2, 0);
                func_0202b014(v1->mUnk_30, 0x80, 0x60, 0x3c);
                func_0202bea8(v1->mUnk_30, 0);
                v1->mUnk_34 = func_0202b024(1, &data_020d4c78, -1, 3, 0);
                func_0202b014(v1->mUnk_34, 0x80, 0x60, 0x3c);
                func_0202bea8(v1->mUnk_34, 0);
                func_0202bc4c(v1->mUnk_34, 0);
                v1->mUnk_38 = func_0202b024(1, &data_020d4c78, -1, 4, 0);
                func_0202b014(v1->mUnk_38, 0x80, 0x60, 0x3c);
                func_0202bea8(v1->mUnk_38, 0);
                func_0202bc4c(v1->mUnk_38, 0);
                v1->mUnk_3c = func_0202b024(1, &data_020d4c78, -1, 5, 0);
                func_0202b014(v1->mUnk_3c, 0x80, (s16) (0x60 - data_020d4c64), 0x3c);
                func_0202bea8(v1->mUnk_3c, 0);
                v1->mUnk_40 = func_0202b024(1, &data_020d4c78, -1, 6, 0);
                func_0202b014(v1->mUnk_40, 0x80, 0x60, 0x3c);
                func_0202bea8(v1->mUnk_40, 0);
                v1->mUnk_44 = func_0202b024(1, &data_020d4c78, -1, 7, 0);
                func_0202b014(v1->mUnk_44, 0x80, 0x60, 0x3c);
                func_0202bea8(v1->mUnk_44, 0);
                v3 = 0;
                v4 = 0x1a;
                v5 = 1;
                v6 = -1;
                do {
                    v7 = v3 + 7;
                    *(struct Unk0210bc6c **) ((u8 *) v1 + (v7 << 2) + 0x2c) =
                        func_0202b024(v5, data_020d4d48, v6, v3, 0);
                    if (v3 < 2) {
                        func_0202b014(*(struct Unk0210bc6c **) ((u8 *) v1 + (v7 << 2) + 0x2c), (s16) v4, 0x64, 0xa);
                    } else {
                        func_0202b014(*(struct Unk0210bc6c **) ((u8 *) v1 + (v7 << 2) + 0x2c), (s16) (v3 * 0x18 + 0x9e),
                                      0x64, 0xa);
                    }
                    func_0202beb4(*(struct Unk0210bc6c **) ((u8 *) v1 + (v7 << 2) + 0x2c));
                    v3++;
                    v4 += 0x18;
                } while (v3 < 4);
                v1->mUnk_68 = func_0202b024(4, data_020d4e18, -1, 0, 8);
                func_0202b014(v1->mUnk_68, 0x80, 0x6c, 3);
                func_0202bea8(v1->mUnk_68, 0);
                func_0202bc4c(v1->mUnk_68, 0);
                v1->mUnk_6c = func_0202b024(4, data_020d4e18, -1, 1, 8);
                func_0202b014(v1->mUnk_6c, 0x80, 0x60, 2);
                func_0202bea8(v1->mUnk_6c, 0);
                func_0202bc4c(v1->mUnk_6c, 0xa);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                if (data_020d4c70 != 2) {
                    return;
                }
                func_0202bea8(v1->mUnk_2c, 0x1000);
                func_0202bea8(v1->mUnk_30, 0x1000);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 2:
                if (func_0202bdf4(v1->mUnk_30) != 1) {
                    return;
                }
                func_0202ec14(0x38);
                func_0202bc4c(v1->mUnk_34, 0x1f);
                func_0202bea8(v1->mUnk_34, 0x1000);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 3:
                if (func_0202bdf4(v1->mUnk_34) != 1) {
                    return;
                }
                func_0202bc4c(v1->mUnk_34, 0);
                data_020d4c70 = 3;
                func_0202bc4c(v1->mUnk_38, 0x1f);
                func_0202bea8(v1->mUnk_38, 0x1000);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 4:
                func_0202b014(v1->mUnk_30, 0x80, (s16) (0x85 - data_020d4c64), 0x3c);
                func_0202b014(v1->mUnk_38, 0x80, (s16) (0x85 - data_020d4c64), 0x3c);
                func_0202b014(v1->mUnk_3c, 0x80, (s16) (0x61 - data_020d4c64), 0x3c);
                v8 = 0;
                do {
                    v9 = &v1->mUnk_00[v8 + 7];
                    v8++;
                    (*(struct Unk02026d38Y **) ((u8 *) v9 + 0x2c))->mUnk_08 = 0x89 - data_020d4c64;
                } while (v8 < 4);
                if (data_020d4c70 != 5) {
                    return;
                }
                func_0202b014(v1->mUnk_30, 0x80, (s16) (0x84 - data_020d4c64), 0x3c);
                func_0202b014(v1->mUnk_38, 0x80, (s16) (0x84 - data_020d4c64), 0x3c);
                func_0202b014(v1->mUnk_3c, 0x80, (s16) (0x60 - data_020d4c64), 0x3c);
                v10 = 0;
                do {
                    v11 = &v1->mUnk_00[v10 + 7];
                    v10++;
                    (*(struct Unk02026d38X **) ((u8 *) v11 + 0x2c))->mUnk_08 = 0x88 - data_020d4c64;
                } while (v10 < 4);
                data_020d4c70 = 6;
                func_0202bea8(v1->mUnk_3c, 0x1000);
                func_0202bea8(v1->mUnk_40, 0x1000);
                func_0202bea8(v1->mUnk_44, 0x1000);
                func_0202ec14(0x2e);
                func_0202bea8(v1->mUnk_6c, 0x1000);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 5:
                if (func_0202bdcc(v1->mUnk_6c) != 4) {
                    return;
                }
                v12 = v1->mUnk_28;
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 8, v12, 0xf - v12);
                func_0202bea8(v1->mUnk_68, 0x1000);
                func_0202bc4c(v1->mUnk_68, 0x1f);
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 6:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v13 = v1->mUnk_1c;
                if (v13 % 6 != 0) {
                    return;
                }
                v1->mUnk_28 = v1->mUnk_28 + 1;
                v1->mUnk_28 = v1->mUnk_28 + 1;
                v14 = v1->mUnk_28;
                if (v14 < 0x10) {
                    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 0xc, v14, 0xf - v14);
                    return;
                }
                v1->mUnk_68->mUnk_04 = 0;
                func_0202bda4(v1->mUnk_68);
                v15 = v1->mUnk_68;
                func_0202bfe4(v15, v15->mUnk_18);
                data_020d4c70 = 7;
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 7:
                for (v16 = 0; v16 < 4; v16++) {
                    if (func_0202ac30((void *) (*(s32 *) ((u8 *) v1 + (v16 + 7 << 2) + 0x2c)), 0) != 0) {
                        func_0202ec14(0x73);
                    }
                }
                v17 = data_020d4c70;
                if (v17 != 9 && v17 != 1) {
                    return;
                }
                func_0202ebc4(0x2e);
                v18 = &v1->mUnk_2c;
                v19 = 0;
                do {
                    func_0202b1a0((struct Unk0206dd7c **) v18);
                    v19++;
                    v18++;
                } while (v19 < 0x14);
                v1->mUnk_20 = 0x63;
                break;
        }
    } else if (v2 == 0x63) {
        v1->mUnk_10 = 1;
    }
}
