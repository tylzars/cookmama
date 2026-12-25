#include "main/code_0202692c.h"
#include "main/code_0201a04c.h"
#include "main/code_02025e9c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"

// non-matching: pool, regs, order: 217 words differ (first +0x18)
void func_0202692c(void) {
    struct Unk0202692cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    struct Unk0210bc6c **v11;
    s32 v12;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 7) {
        switch (v2) {
            case 0:
                v3 = data_020d4c6c;
                if (v3 == 1 || v3 == 3) {
                    v1->mUnk_2c[0] = func_0202b024(3, data_020d4ce0, -1, 0, 0x800);
                    func_0202b014(v1->mUnk_2c[0], 0x80, 0x60, 2);
                    v1->mUnk_30 = func_0202b024(3, data_020d4ce0, -1, 1, 0);
                    func_0202b014(v1->mUnk_30, 0x80, 0x60, 1);
                    v1->mUnk_34 = func_0202b024(3, data_020d4ce0, -1, 2, 0);
                    func_0202b014(v1->mUnk_34, 0x80, 0x60, 1);
                    v1->mUnk_38 = func_0202b024(3, data_020d4ce0, 2, -1, 8);
                    func_0202b014(v1->mUnk_38, 0x80, 0x60, 3);
                    func_0202bc4c(v1->mUnk_38, 5);
                    func_0202bb50(v1->mUnk_38, 1);
                }
                if ((u32) (data_020d4c6c - 2) <= 1) {
                    v1->mUnk_3c = func_0202b024(3, data_020d4ce0, -1, 3, 0x800);
                    func_0202b014(v1->mUnk_3c, 0x80, 0x60, 2);
                    v1->mUnk_40 = func_0202b024(3, data_020d4ce0, -1, 4, 0);
                    func_0202b014(v1->mUnk_40, 0x80, 0x60, 1);
                    v1->mUnk_44 = func_0202b024(3, data_020d4ce0, -1, 5, 0);
                    func_0202b014(v1->mUnk_44, 0x80, 0x60, 1);
                    v1->mUnk_48 = func_0202b024(3, data_020d4ce0, -1, 6, 0);
                    func_0202b014(v1->mUnk_48, 0x80, 0x60, 1);
                    v1->mUnk_4c = func_0202b024(3, data_020d4ce0, 3, -1, 8);
                    func_0202b014(v1->mUnk_4c, 0x80, 0x60, 3);
                    func_0202bc4c(v1->mUnk_4c, 5);
                    func_0202bb50(v1->mUnk_4c, 1);
                }
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_20 = v2 + 1;
                break;
            case 2:
                v1->mUnk_20 = v2 + 1;
                break;
            case 3:
                v1->mUnk_20 = v2 + 1;
                break;
            case 4:
                for (v4 = 0; v4 < 9; v4++) {
                    v5 = v1->mUnk_2c[v4];
                    if (v5) {
                        v6 = data_020d4c64;
                        func_0202b014(v5, 0x80, (s16) (0x61 - v6 / 2), v5->mUnk_0a);
                    }
                }
                if (data_020d4c70 != 5) {
                    return;
                }
                for (v7 = 0; v7 < 9; v7++) {
                    v8 = v1->mUnk_2c[v7];
                    if (v8) {
                        v9 = data_020d4c64;
                        func_0202b014(v8, 0x80, (s16) (0x60 - v9 / 2), v8->mUnk_0a);
                    }
                }
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 5:
                v1->mUnk_20 = v2 + 1;
                break;
            case 6:
                v1->mUnk_20 = v2 + 1;
                break;
            case 7:
                v10 = data_020d4c70;
                if (v10 != 9 && v10 != 1) {
                    return;
                }
                v11 = v1->mUnk_2c;
                v12 = 0;
                do {
                    func_0202b1a0((struct Unk0206dd7c **) v11);
                    v12++;
                    v11++;
                } while (v12 < 0x14);
                v1->mUnk_20 = 0x63;
                break;
        }
    } else if (v2 == 0x63) {
        v1->mUnk_10 = 1;
    }
}
