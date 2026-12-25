#include "main/code_0204ec4c.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

struct Unk020d34c4 data_02110448;

static inline u16 func_0204ec4c_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_0204ec4c(void) {
    struct Unk0204de70S *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s16 v4;
    s16 v5;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    for (v3 = 0; v3 < 3; v3++) {
        data_0211031c.mUnk_00[v3] = func_0202b024(1, &data_021103e0, v3, -1, 0xa);
        func_0202b014(data_0211031c.mUnk_00[v3], 0x80, 0x60, (s16) (v3 * 2 + 0x14));
        data_0211031c.mUnk_00[v3]->mUnk_1a = 0x1f;
        if (data_020ba808[data_021102c8].mUnk_00 == 1) {
            data_0211031c.mUnk_00[v3 + 3] = func_0202b024(1, &data_021103e0, v3 + 3, -1, 0xa);
            func_0202b014(data_0211031c.mUnk_00[v3 + 3], 0x80, 0x60, (s16) (v3 * 2 + 0x13));
            data_0211031c.mUnk_00[v3 + 3]->mUnk_1a = 0x1f;
        }
    }
    if (v1->mUnk_30 == 0) {
        for (v3 = 0; v3 <= 0xa; v3++) {
            data_0211031c.mUnk_00[v3 + 7] = func_0202b024(1, &data_021103e0, -1, 0, 0);
            data_0211031c.mUnk_00[v3 + 7]->mUnk_0a = 0x17;
            func_0202bfe4(data_0211031c.mUnk_00[v3 + 7], func_0204ec4c_inline(2));
            if (v3 < v1->mUnk_32) {
                do {
                    data_0211031c.mUnk_00[v3 + 7]->mUnk_06 = func_0204ec4c_inline(0x8c) + 0x3a;
                    data_0211031c.mUnk_00[v3 + 7]->mUnk_08 = func_0204ec4c_inline(0x8c) + 0x1a;
                    v4 = data_0211031c.mUnk_00[v3 + 7]->mUnk_06 - 0x80;
                    v5 = data_0211031c.mUnk_00[v3 + 7]->mUnk_08 - 0x60;
                } while (v4 * v4 + v5 * v5 > v1->mUnk_42 * v1->mUnk_42);
            } else {
                data_0211031c.mUnk_00[v3 + 7]->mUnk_06 = -0x14;
            }
        }
    } else if (v1->mUnk_30 == 1) {
        if (v2->mUnk_14 == 0) {
            data_0211031c.mUnk_c0 = func_0202b024(1, &data_021103e0, 4, -1, 0);
        } else if (v2->mUnk_14 == 0xb) {
            data_0211031c.mUnk_c0 = func_0202b024(1, &data_02110448, 2, -1, 0);
        } else {
            data_0211031c.mUnk_c0 = func_0202b024(1, &data_02110448, 0, -1, 0);
        }
        func_0202b014(data_0211031c.mUnk_c0, 0x80, 0x60, (s16) (data_0211031c.mUnk_08->mUnk_0a + 1));
    }
    for (v3 = 0; v3 < 0xa; v3++) {
        data_021102cc.mUnk_00[v3].mUnk_00 = func_0202b024(
            1, &data_021103e0, v1->mUnk_30 != 0 ? (s16) 0xb : (s16) (func_0204ec4c_inline(2) + 0xb), -1, 0);
        data_021102cc.mUnk_00[v3].mUnk_06 = func_0204ec4c_inline(v1->mUnk_42);
        data_021102cc.mUnk_00[v3].mUnk_04 = func_0204ec4c_inline(0xffff);
        data_021102cc.mUnk_00[v3].mUnk_00->mUnk_06 =
            v1->mUnk_30 != 0
                ? (s16) -0x32
                : (s16) ((s16) data_021102cc.mUnk_00[v3].mUnk_06 *
                             (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
                         0x80);
        data_021102cc.mUnk_00[v3].mUnk_00->mUnk_08 =
            (s16) data_021102cc.mUnk_00[v3].mUnk_06 *
                (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2] / 0x1000 +
            0x60;
        data_021102cc.mUnk_00[v3].mUnk_00->mUnk_0a = v3 * 2 + 2;
    }
    if (data_021102c8 == 0xb) {
        for (v3 = 0; v3 < 6; v3++) {
            data_0211031c.mUnk_00[v3 + 0x1e] = func_0202b024(1, &data_021103e0, -1, func_0204ec4c_inline(3) + 3, 0);
            do {
                data_0211031c.mUnk_00[v3 + 0x1e]->mUnk_06 = func_0204ec4c_inline(0x8c) + 0x3a;
                data_0211031c.mUnk_00[v3 + 0x1e]->mUnk_08 = func_0204ec4c_inline(0x8c) + 0x1a;
                v4 = data_0211031c.mUnk_00[v3 + 0x1e]->mUnk_06 - 0x80;
                v5 = data_0211031c.mUnk_00[v3 + 0x1e]->mUnk_08 - 0x60;
            } while (v4 * v4 + v5 * v5 > 0x9c4);
            data_0211031c.mUnk_00[v3 + 0x1e]->mUnk_0a = 0xf;
        }
    }
    func_0206de68(0x80, 0x60, 5, -1);
}
