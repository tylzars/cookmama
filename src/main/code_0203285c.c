#include "main/code_0203285c.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_0206e6a4.h"

// non-matching: frame, pool, regs, order: 77 words differ (first +0x0)
s32 func_0203285c(void) {
    struct Unk0203285cZ *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk021139dc *v17;
    s32 v18;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_0202acbc((*(struct Unk0203285cU *) data_0210b8ac).mUnk_e0, 0) != 0) {
        v1->mUnk_24 = v1->mUnk_24 | 0x20;
    }
    v3 = v1->mUnk_24;
    v4 = v3 & 0x20;
    if (v4 == 0) {
        return v4;
    }
    if (v2->mUnk_04 != 1) {
        v5 = &v1->mUnk_24;
        v1->mUnk_24 = v3 & 0xffdf;
        if ((v1->mUnk_24 & 2) != 0) {
            *v5 = *v5 & 0xfffd;
        }
        v6 = v1->mUnk_24;
        v7 = v6 & 2;
        if (v7 != 0) {
            v7 = v6 & 0xfffd;
            v1->mUnk_24 = v7;
        }
        return v7;
    }
    v8 = (*(struct Unk0203285cU *) data_0210b8ac).mUnk_e0->mUnk_06 - 3;
    v9 = v2->mUnk_00;
    if (v9 <= v8) {
        v1->mUnk_24 = v3 | 2;
    }
    v10 = (*(struct Unk0203285cU *) data_0210b8ac).mUnk_e0->mUnk_06 + 3;
    v11 = v2->mUnk_00;
    if (v11 >= v10) {
        v1->mUnk_24 = v1->mUnk_24 | 2;
    }
    v12 = v1->mUnk_24;
    v13 = v12 & 2;
    if (v13 == 0) {
        return v13;
    }
    v1->mUnk_24 = v12 & 0xffdf;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
    v1->mUnk_24 = v1->mUnk_24 | 0x100;
    func_0202ec14(0x3c);
    func_0202bfe4((*(struct Unk0203285cU *) data_0210b8ac).mUnk_e0, 0);
    (*(struct Unk0203285cU *) data_0210b8ac).mUnk_e0->mUnk_0a = 4;
    v14 = 0;
    func_0202f564((s32(*)()) func_020327f8, 0x15)->mUnk_1c = (s32 *) v14;
    v15 = (s16) v1->mUnk_3e * 3;
    if (v15 <= 0) {
        return v15;
    }
    do {
        v16 = v14 / 3 + data_0210b87c->mUnk_06;
        v17 = func_0206eab8();
        v17->mUnk_00 = v17->mUnk_04 * v17->mUnk_00 + v17->mUnk_08;
        func_0202bfe4((*(struct Unk0203285cU *) data_0210b8ac).mUnk_00[v14 + 0x3f],
                      v16 * 3 + 0xb + (u16) ((u32) ((v17->mUnk_00 >> 0x10) * 3) >> 0x10));
        v14++;
        v18 = (s16) v1->mUnk_3e * 3;
    } while (v14 < v18);
    return v18;
}
