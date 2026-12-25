#include "main/code_02048438.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_0206e6a4.h"

void func_02048bd4(void) {
    struct Unk02048438Y *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202f368();
    func_0206e770();
    if ((v1->mUnk_24 & 1) == 0 && func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    if (func_0202ac30(data_0210f608[0x39], 0) != 0) {
        data_0210f608[1]->mUnk_06 = -0x32;
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v2 = data_0210f608[0x39];
    v2->mUnk_06 = v2->mUnk_06 - 5;
    v3 = data_0210f608[0x39];
    v3->mUnk_08 = v3->mUnk_08 - 5;
    if (data_0210f608[0x39]->mUnk_06 <= 0xa3) {
        v1->mUnk_24 = 0;
        v1->mUnk_00 = (s32(*)()) func_020489c8;
    }
}

void func_020489c8(void) {
    struct Unk02048438Y *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    v4 = v1->mUnk_2c;
    if (v4 > 0) {
        v1->mUnk_2c = v4 - 1;
    }
    if (v3->mUnk_04 == 1 && func_0202acbc(data_0210f608[0x39], 0) != 0) {
        data_0210f608[1]->mUnk_06 = -0x32;
        func_0202c03c(data_0210f608[0x39], 9);
        v1->mUnk_24 = v1->mUnk_24 | 1;
        if (v1->mUnk_2c == 0) {
            func_0202ec14(0x29);
            v1->mUnk_2c = 0x78;
        }
    }
    if (v2->mUnk_04 == 1 && (v1->mUnk_24 & 1) != 0) {
        v1->mUnk_28 = v1->mUnk_28 + 1;
        v5 = v1->mUnk_28;
        if (v5 % 0xa != 0) {
            return;
        }
        func_0202c03c(data_0210f608[v1->mUnk_30 + 0x1d], v5 / 0xa + 2);
        v6 = v1->mUnk_28;
        if (v6 / 0xa < 4) {
            return;
        }
        func_0202c03c(data_0210f608[0x39], 8);
        v1->mUnk_32 = v1->mUnk_32 + 1;
        v1->mUnk_34[v1->mUnk_30] = 0;
        func_02048814();
        return;
    }
    v7 = v1->mUnk_24;
    if ((v7 & 1) != 0) {
        v1->mUnk_24 = v7 & 0xfffe;
    }
    func_0202c03c(data_0210f608[0x39], 8);
    v8 = data_0210f608[0x39];
    func_0202b014(data_0210f608[1], v8->mUnk_06, v8->mUnk_08 - 0x28, 1);
    v9 = v1->mUnk_28;
    if (v9 / 0xa != 3) {
        return;
    }
    v1->mUnk_34[v1->mUnk_30] = 1;
    v1->mUnk_28 = 0;
    func_02048814();
}

void func_02048814(void) {
    struct Unk02048438Y *v1;
    s32 v2;
    s32 i;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v1->mUnk_28 = 0;
    if ((v1->mUnk_24 & 1) != 0) {
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    }
    if (v1->mUnk_30 >= 0xe) {
        for (i = 0; i < 0xe; i++) {
            if (v1->mUnk_34[i] != 0) {
                func_0202c03c(data_0210f608[i + 0xf], 0xe);
                func_0202b014(data_0210f608[i + 0xf], data_0210f608[i + 0x1d]->mUnk_06,
                              data_0210f608[i + 0x1d]->mUnk_08 - 0x96, data_0210f608[0x1d]->mUnk_0a - 2);
            } else {
                func_0202c03c(data_0210f608[i + 0xf], 0x15);
                func_0202b014(data_0210f608[i + 0xf], data_0210f608[i + 0x1d]->mUnk_06,
                              data_0210f608[i + 0x1d]->mUnk_08, data_0210f608[0x1d]->mUnk_0a - 2);
            }
            if (v1->mUnk_34[i] != 0) {
                v2 = 1;
            }
        }
        func_0202b1a0((struct Unk0206dd7c **) &data_0210f608[1]);
        if (v2 != 1) {
            v1->mUnk_00 = (s32(*)()) func_02048194;
            return;
        }
        func_0202ec14(0x19);
        func_0202ec14(0x19);
        func_0202ec14(0x19);
        v1->mUnk_00 = (s32(*)()) func_02048730;
        return;
    }
    func_0202b014(data_0210f608[0x39], data_0210f608[v1->mUnk_30 + 0x2b]->mUnk_06,
                  data_0210f608[v1->mUnk_30 + 0x2b]->mUnk_08, 2);
    func_0202b014(data_0210f608[1], data_0210f608[0x39]->mUnk_06, data_0210f608[0x39]->mUnk_08 - 0x28, 1);
}

void func_02048730(void) {
    struct Unk02048438Y *v1;
    s32 i;

    v1 = func_0202f368();
    v1->mUnk_28++;
    if (data_0210f608[0x39]->mUnk_06 <= 0x12c) {
        data_0210f608[0x39]->mUnk_06 += 5;
    }
    for (i = 0; i < 0xe; i++) {
        if (v1->mUnk_34[i] != 0) {
            if (v1->mUnk_28 < 0x32) {
                data_0210f608[i + 0xf]->mUnk_08 += 3;
            } else if (v1->mUnk_28 == 0x32) {
                data_0210f608[i + 0xf]->mUnk_08 = data_0210f608[i + 0x1d]->mUnk_08;
                func_0202bfe4(data_0210f608[i + 0xf], 0);
                func_0202c03c(data_0210f608[i + 0x1d], 0x17);
            }
        }
    }
    if (v1->mUnk_28 >= 0x42) {
        v1->mUnk_28 = 0;
        v1->mUnk_00 = (s32(*)()) func_02048438;
    }
}

void func_02048438(void) {
    struct Unk02048438Y *v1;
    struct Unk021139dc *r;
    s32 i;
    s32 k;
    s32 j;
    s32 n;

    v1 = func_0202f368();
    n = 0;
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 % 0x64 == 0 && v1->mUnk_32 < 0xe) {
        r = func_0206eab8();
        r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
        k = (u16) (((r->mUnk_00 >> 0x10) * 2) >> 0x10) + 1;
        if (k + v1->mUnk_32 > 0xe) {
            k = 0xe - v1->mUnk_32;
        }
        for (i = 0; i < k; i++) {
            do {
                r = func_0206eab8();
                r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
                j = (u16) (((r->mUnk_00 >> 0x10) * 0xe) >> 0x10);
            } while (v1->mUnk_34[j] != 1);
            data_0210f608[j + 1] = func_0202b024(1, &data_0210f708, -1, 0, 0);
            func_0202b014(data_0210f608[j + 1], data_0210f608[j + 0x2b]->mUnk_06,
                          data_0210f608[j + 0x2b]->mUnk_08 - 0x14, data_0210f608[j + 0xf]->mUnk_0a - 1);
            v1->mUnk_34[j] = 2;
            v1->mUnk_54[j] = 0;
        }
        v1->mUnk_32 = v1->mUnk_32 + k;
    }
    func_020481f0();
    for (i = 0; i < 0xe; i++) {
        if (v1->mUnk_34[i] == 2) {
            v1->mUnk_54[i] = v1->mUnk_54[i] + 1;
            if (v1->mUnk_54[i] % 0xc8 == 0) {
                func_0202c03c(data_0210f608[i + 0x1d], v1->mUnk_54[i] / 0xc8 + 0x11);
            }
            if (v1->mUnk_54[i] >= 0x190) {
                func_0202b1a0((struct Unk0206dd7c **) (&data_0210f608[i + 1]));
                data_0210f608[i + 1] = func_0202b024(1, &data_0210f770, 0x15, -1, 0);
                func_0202b014(data_0210f608[i + 1], data_0210f608[i + 0x1d]->mUnk_06, data_0210f608[i + 0x1d]->mUnk_08,
                              data_0210f608[0x1d]->mUnk_0a - 2);
                v1->mUnk_34[i] = 0;
            }
        }
        if (v1->mUnk_34[i] == 0 || v1->mUnk_34[i] == 4) {
            n++;
        }
    }
    if (n >= 0xe) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
    }
}
