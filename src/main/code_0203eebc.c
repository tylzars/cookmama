#include "main/code_0203eebc.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203e208.h"
#include "main/code_0206e6a4.h"

void func_0203f090(void) {
    struct Unk0203f090Z *v1;
    s32 v6;

    v1 = func_0202f368();
    if ((v1->mUnk_24 & 0x20) == 0) {
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_10 -= 0x222;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_10 -= 0x222;
        v6 = v1->mUnk_30;
        if ((v6 < 0 && (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 <= 0x58) ||
            (v6 > 0 && (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 >= 0x58)) {
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 = 0x58;
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_06 =
                (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06;
        } else {
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_06 += v6;
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 =
                (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_06;
        }
        v1->mUnk_28 += 1;
        if (v1->mUnk_28 < 0xa) {
            return;
        }
        if ((v1->mUnk_24 & 0x100) != 0) {
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 = 0x58;
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_06 =
                (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 | 0x20;
        return;
    }
    if ((v1->mUnk_24 & 0x40) == 0) {
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_06 -= 2;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_08 += 1;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 += 4;
        v1->mUnk_28 += 1;
        if (v1->mUnk_28 == 0xa && (v1->mUnk_24 & 0x100) != 0) {
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_0a =
                (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_84->mUnk_0a - 1;
        }
        if (v1->mUnk_28 >= 0xa && (v1->mUnk_24 & 0x200) != 0) {
            (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_10 -= 0x1ff;
        }
        if (v1->mUnk_28 < 0x14) {
            return;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 | 0x40;
        return;
    }
    if ((v1->mUnk_24 & 0x100) != 0) {
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 += 4;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_10 += 0x222;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_08 += 3;
        func_0202f564((s32(*)()) func_0203edf4, 0x15);
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_08 = 0x5c;
        (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_10 = 0;
        func_0203773c(0);
        v1->mUnk_00 = (s32(*)()) func_0203eebc;
        return;
    }
    func_0202f564((s32(*)()) func_0203f020, 0x15);
    func_0203773c(2);
    v1->mUnk_00 = (s32(*)()) func_0203eebc;
}

void func_0203f020(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    struct Unk0210bc6c *v3;

    v1 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60;
    v2 = v1->mUnk_08;
    if (v2 < 0xf2) {
        v1->mUnk_08 = v2 + 6;
        if ((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_08 >= 0xf2) {
            func_0202ec14(0x24);
        }
    }
    v3 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60;
    if (v3->mUnk_10 > 0xbfff) {
        v3->mUnk_10 -= 0x1ff;
    }
}

void func_0203eebc(void) {
    struct Unk0203058cZ *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v5;
    s32 v6;
    struct Unk021139dc *v9;
    struct Unk021139dc *v10;

    v1 = func_0202f368();
    func_0206e764();
    if ((v1->mUnk_24 & 4) != 0) {
        v2 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28;
        v3 = v2->mUnk_06;
        if (v3 < 0x13c) {
            v2->mUnk_06 = v3 + 2;
        }
    }
    if ((v1->mUnk_24 & 0x800) != 0) {
        v5 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_58;
        if (v5->mUnk_1a >= 2) {
            v5->mUnk_1a -= 1;
        } else {
            v5->mUnk_1a = 0;
        }
        for (v6 = 0; v6 < 0xa; v6++) {
            if (func_0202bdf4((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v6 + 0xb]) != 0) {
                v9 = func_0206eab8();
                v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
                if ((u16) ((u32) ((v9->mUnk_00 >> 0x10) * 0x1e) >> 0x10) == 0) {
                    v10 = func_0206eab8();
                    v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
                    func_0202b014((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v6 + 0xb],
                                  (s16) ((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28->mUnk_06 - 0x14 +
                                         (u16) ((u32) ((v10->mUnk_00 >> 0x10) * 0x28) >> 0x10)),
                                  0x4c, 1);
                    func_0202bfe4((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v6 + 0xb], 7);
                }
            }
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}
