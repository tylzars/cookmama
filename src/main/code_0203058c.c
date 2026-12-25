#include "main/code_0203058c.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

// non-matching: regs: 9 words differ (first +0x1c)
void func_020306d0(void) {
    s32 v5;
    s32 v4;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    struct Unk020306d0Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = v1->mUnk_24;
    v5 = 0;
    if ((v4 & 0x400) == 0) {
        return;
    }
    v6 = v2->mUnk_00;
    v7 = data_020b0234.mUnk_00;
    if (v7 <= v6 && v6 <= data_020b0234.mUnk_04) {
        v8 = v2->mUnk_02;
        if (data_020b0234.mUnk_02 <= v8 && v8 <= data_020b0234.mUnk_06 && v3->mUnk_04 == 1) {
            v1->mUnk_3c = v3->mUnk_02;
            data_0210b1a0 = v5;
            v1->mUnk_24 = v1->mUnk_24 | 0x10;
            return;
        }
    }
    v9 = v4 & 0x10;
    if (v9 != 0 && v2->mUnk_04 != 1) {
        v1->mUnk_24 = v1->mUnk_24 & 0xffef;
        return;
    }
    if (v7 <= v6 && v6 <= data_020b0234.mUnk_04) {
        v5 = 1;
    }
    if (v9 != 0 && v5 == 1 && data_0210b1a0 == 5) {
        if (v1->mUnk_3e < 4 && v2->mUnk_02 >= v1->mUnk_3c + 0x32) {
            func_0203773c(2);
            func_0202bfe4(data_0210b1cc.mUnk_00[0], (v1->mUnk_3e << 1) + 1);
            v1->mUnk_00 = (s32(*)()) func_0203058c;
            return;
        }
        v10 = v1->mUnk_3c + 3;
        v11 = v2->mUnk_02;
        if (v11 >= v10) {
            func_0202ec14(0x22);
            v1->mUnk_24 = v1->mUnk_24 & 0xffef;
            v1->mUnk_28 = v1->mUnk_28 | 0x100;
            v1->mUnk_3c = v2->mUnk_02;
            return;
        }
        data_0210b1a0 = 0;
    }
    data_0210b1a0 = data_0210b1a0 + 1;
}

void func_0203058c(void) {
    struct Unk020306d0Z *v1;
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
        if ((v2 & 0x400) != 0) {
            for (v3 = 0; v3 <= 1; v3++) {
                v4 = v3 + 0x2e;
                if (func_0202bdf4(data_0210b1cc.mUnk_00[v4]) != 0) {
                    v5 = func_0206eab8();
                    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                    if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((v1->mUnk_24 & 1) != 0) {
                            func_0202bfe4(data_0210b1cc.mUnk_00[v4], 6);
                        } else {
                            func_0202bfe4(data_0210b1cc.mUnk_00[v4], 7);
                        }
                        v6 = func_0206eab8();
                        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                        data_0210b1cc.mUnk_00[v4]->mUnk_06 =
                            (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        v7 = data_0210b1cc.mUnk_00[0];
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
