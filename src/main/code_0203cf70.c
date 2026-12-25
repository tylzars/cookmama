#include "main/code_0203cf70.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0203c170.h"
#include "main/code_0203cd94.h"
#include "main/code_0206e6a4.h"

void func_0203cf70(void) {
    struct Unk0203cd94X *v1;
    struct Unk0211399c *v2;
    s32 v5;
    s16 v6;
    s16 v7;
    s16 v8;
    s32 v3;
    s32 v9;
    struct Unk021139dc *v10;
    s16 v11;
    s32 v12;
    s16 v13;
    s32 v14;
    s32 v15;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = 0;
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_0203cae8;
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        for (v7 = 0; v7 < 0x24; v7++) {
            if (func_0202ac30(data_0210d540.mUnk_00[v7 + 0xc], 0) != 0) {
                if (data_0210d7f0[v7].mUnk_02 == -1) {
                    v3 = 1;
                } else if (data_0210d7f0[v7].mUnk_02 == v1->mUnk_62[data_0210d7f0[v7].mUnk_00] - 1) {
                    v1->mUnk_2c--;
                    v1->mUnk_62[data_0210d7f0[v7].mUnk_00]--;
                    data_0210d7f0[v7].mUnk_02 = -1;
                    data_0210d7f0[v7].mUnk_10 = 0;
                    v3 = 1;
                }
                if (v3 == 1) {
                    v1->mUnk_28 = v7;
                    if (data_0210d7f0[v7].mUnk_14 == 0) {
                        data_0210d51c[data_0210d7f0[v7].mUnk_06] = 0;
                        data_0210d7f0[v7].mUnk_14 = 1;
                    }
                    v1->mUnk_24 |= 1;
                    data_0210d540.mUnk_00[v7 + 0xc]->mUnk_0a = 2;
                    func_0202ec14(0xb);
                    return;
                }
            }
        }
        return;
    }
    v5 = v1->mUnk_28 + 0xc;
    if (v2->mUnk_04 != 1) {
        v1->mUnk_24 &= 0xfffe;
        data_0210d540.mUnk_00[v5]->mUnk_0a = 2;
        return;
    }
    v6 = data_0210d540.mUnk_00[v5]->mUnk_08;
    data_0210d540.mUnk_00[v5]->mUnk_08 = v2->mUnk_02;
    if (data_0210d540.mUnk_00[v5]->mUnk_08 < 0x34) {
        data_0210d7f0[v1->mUnk_28].mUnk_00 = -1;
    }
    for (v7 = 0; v7 < v1->mUnk_2a; v7++) {
        if (data_0210d540.mUnk_00[v5]->mUnk_06 - 8 <= data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 + 2 &&
            data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 - 2 <= data_0210d540.mUnk_00[v5]->mUnk_06 + 8 &&
            data_0210d540.mUnk_00[v5]->mUnk_08 - 8 <= data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 + 0x30 &&
            data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 - 0x30 <= data_0210d540.mUnk_00[v5]->mUnk_08 + 8) {
            data_0210d7f0[v1->mUnk_28].mUnk_00 = v7;
            for (v8 = 0; v8 < 0x24; v8++) {
                if (v8 != v1->mUnk_28 && v7 == data_0210d7f0[v8].mUnk_00) {
                    if ((v6 < data_0210d540.mUnk_00[v8 + 0xc]->mUnk_08 && data_0210d7f0[v8].mUnk_10 == 0 &&
                         data_0210d540.mUnk_00[v8 + 0xc]->mUnk_08 - 0x10 <= data_0210d540.mUnk_00[v5]->mUnk_08) ||
                        (v6 >= data_0210d540.mUnk_00[v8 + 0xc]->mUnk_08 &&
                         func_0203ca80((struct Unk0202ae20 *) data_0210d540.mUnk_00[v5],
                                       (struct Unk0202ae20 *) data_0210d540.mUnk_00[v8 + 0xc]) != 0)) {
                        v3 = 1;
                        break;
                    }
                }
            }
            if (v6 > 0x94 || v1->mUnk_62[v7] >= 4 || v3 == 1) {
                data_0210d540.mUnk_00[v5]->mUnk_08 = v6;
                return;
            }
            v9 = v1->mUnk_62[v7] * 0x14;
            if (data_0210d540.mUnk_00[v5]->mUnk_08 < 0x6e - v9 && data_0210d7f0[v1->mUnk_28].mUnk_0c == 1) {
                data_0210d7f0[v1->mUnk_28].mUnk_0c = 0;
                return;
            }
            if (0x78 - v9 > data_0210d540.mUnk_00[v5]->mUnk_08) {
                return;
            }
            data_0210d540.mUnk_00[v5]->mUnk_08 = 0x78 - v9;
            if (data_0210d7f0[v1->mUnk_28].mUnk_0c == 1) {
                return;
            }
            func_0202ec14(0x42);
            data_0210d7f0[v1->mUnk_28].mUnk_02 = v1->mUnk_62[v7];
            if (data_0210d7f0[v1->mUnk_28].mUnk_08 == 0 && v1->mUnk_2e < 0x18) {
                do {
                    v10 = func_0206eab8();
                    v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
                    v11 = (u16) ((u32) ((v10->mUnk_00 >> 0x10) * 0xc) >> 0x10);
                } while (data_0210d51c[v11] == 1);
                data_0210d51c[v11] = 1;
                data_0210d7f0[v1->mUnk_2e + 0xc].mUnk_06 = v11;
                data_0210d7f0[v1->mUnk_2e + 0xc].mUnk_04 = data_0210d7f0[v1->mUnk_28].mUnk_04;
                v12 = v1->mUnk_2e + 0x18;
                func_0202b014(data_0210d540.mUnk_00[v12], (s16) (v11 / 6 * 0x16 + 0xdc), (s16) (v11 % 6 * 0x14 + 0x28),
                              2);
                func_0202c03c(data_0210d540.mUnk_00[v12], data_0210d7f0[v1->mUnk_28].mUnk_04 * 2);
                v1->mUnk_2e++;
                data_0210d7f0[v1->mUnk_28].mUnk_08 = 1;
            }
            v1->mUnk_4a[v7][v1->mUnk_62[v7]] = data_0210d7f0[v1->mUnk_28].mUnk_04;
            v1->mUnk_2c++;
            v1->mUnk_62[v7]++;
            v1->mUnk_24 &= 0xfffe;
            data_0210d7f0[v1->mUnk_28].mUnk_0c = 1;
            data_0210d7f0[v1->mUnk_28].mUnk_10 = 1;
            if (v1->mUnk_2c >= v1->mUnk_2a * 4) {
                func_0203cd94();
            }
            return;
        }
        data_0210d7f0[v1->mUnk_28].mUnk_00 = -1;
    }
    v13 = data_0210d540.mUnk_00[v5]->mUnk_06;
    v14 = 1;
    for (v7 = 0; v7 < v1->mUnk_2a; v7++) {
        if (data_0210d540.mUnk_00[v5]->mUnk_06 - 0x10 > data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 + 2 ||
            data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 - 2 > data_0210d540.mUnk_00[v5]->mUnk_06 + 0x10 ||
            data_0210d540.mUnk_00[v5]->mUnk_08 - 8 > data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 + 0x30 ||
            data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 - 0x30 > data_0210d540.mUnk_00[v5]->mUnk_08 + 8) {
            data_0210d540.mUnk_00[v5]->mUnk_06 = v2->mUnk_00;
            if (data_0210d540.mUnk_00[v5]->mUnk_06 - 0x10 <= data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 + 2 &&
                data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_06 - 2 <= data_0210d540.mUnk_00[v5]->mUnk_06 + 0x10 &&
                data_0210d540.mUnk_00[v5]->mUnk_08 - 8 <= data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 + 0x30 &&
                data_0210d540.mUnk_00[v7 + 0x3c]->mUnk_08 - 0x30 <= data_0210d540.mUnk_00[v5]->mUnk_08 + 8) {
                v14 = 0;
                v15 = v7;
            }
        } else {
            v14 = 0;
            v15 = v7;
        }
        data_0210d540.mUnk_00[v5]->mUnk_06 = v13;
    }
    data_0210d540.mUnk_00[v5]->mUnk_06 = v13;
    if (v14 == 1 || data_0210d540.mUnk_00[v5]->mUnk_08 < 0x3e) {
        data_0210d540.mUnk_00[v5]->mUnk_06 = v2->mUnk_00;
        return;
    }
    if (data_0210d540.mUnk_00[v5]->mUnk_06 < data_0210d540.mUnk_00[v15 + 0x3c]->mUnk_06) {
        data_0210d540.mUnk_00[v5]->mUnk_06 = data_0210d540.mUnk_00[v15 + 0x3c]->mUnk_06 - 0x18;
    } else {
        data_0210d540.mUnk_00[v5]->mUnk_06 = data_0210d540.mUnk_00[v15 + 0x3c]->mUnk_06 + 0x18;
    }
    if (data_0210d7f0[v1->mUnk_28].mUnk_00 != -1) {
        return;
    }
    v1->mUnk_24 &= 0xfffe;
    data_0210d540.mUnk_00[v5]->mUnk_0a = 1;
}
