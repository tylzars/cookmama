#include "main/code_02045404.h"
#include "fixed_arctangent.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

s32 data_020b8bec[9] = {1, 0, 0, 0, 0, 0, 1, 0, 1};
s32 data_0210ef28;
s16 data_0210ef38[0x14];
struct Unk0210ef60 data_0210ef60;

s16 data_0210ef2c[6];

void func_02045a80(s32 a0) {
    struct Unk02045a80Z *v1;
    struct Unk021139ac *v3;
    struct Unk021139dc *r;
    s32 j;
    s32 i;
    s32 k;
    struct Unk0211399c *v2;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (a0 == 7 && (v1->mUnk_24 & 1) == 0) {
        func_0202b014(data_0210ef60.mUnk_50, 0x80, 0x60, 0x31);
        v1->mUnk_24 |= 1;
        func_0206d788(7);
        PlaySoundEffect(0xc);
    }
    if (v1->mUnk_32 < 5 && a0 == 6) {
        do {
            r = func_0206eab8();
            r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
            data_0210ef60.mUnk_00[v1->mUnk_32 + 0x15]->mUnk_06 = (u16) ((r->mUnk_00 >> 0x10) * 0xa0 >> 0x10) + 0x30;
            r = func_0206eab8();
            r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
            data_0210ef60.mUnk_00[v1->mUnk_32 + 0x15]->mUnk_08 = (u16) ((r->mUnk_00 >> 0x10) * 0x78 >> 0x10) + 0x24;
        } while (func_02045404(data_0210ef60.mUnk_00[v1->mUnk_32 + 0x15]->mUnk_06,
                               data_0210ef60.mUnk_00[v1->mUnk_32 + 0x15]->mUnk_08) == 0);
        data_0210ef60.mUnk_00[v1->mUnk_32 + 0x15]->mUnk_0a = v1->mUnk_32 + 0xb;
        data_0210ef2c[v1->mUnk_32] = v1->mUnk_32;
        v1->mUnk_32++;
        func_020454a0();
        if (v1->mUnk_32 >= 5) {
            func_0206d788(6);
        }
        PlaySoundEffect(0xc);
    }
    if (v1->mUnk_30 < 0x14) {
        for (i = 0; i < 6; i++) {
            if (a0 == i) {
                for (j = 0; j < 0x14; j++) {
                    if (v1->mUnk_38[j] == 0) {
                        k = j;
                        v1->mUnk_38[j] = 1;
                        break;
                    }
                }
                if (k == -1) {
                    break;
                }
                func_0202c03c(data_0210ef60.mUnk_00[k], i + 0xe);
                do {
                    r = func_0206eab8();
                    r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
                    data_0210ef60.mUnk_00[k]->mUnk_06 = (u16) ((r->mUnk_00 >> 0x10) * 0xa0 >> 0x10) + 0x30;
                    r = func_0206eab8();
                    r->mUnk_00 = r->mUnk_04 * r->mUnk_00 + r->mUnk_08;
                    data_0210ef60.mUnk_00[k]->mUnk_08 = (u16) ((r->mUnk_00 >> 0x10) * 0x78 >> 0x10) + 0x24;
                } while (func_02045404(data_0210ef60.mUnk_00[k]->mUnk_06, data_0210ef60.mUnk_00[k]->mUnk_08) == 0);
                data_0210ef38[v1->mUnk_30] = k;
                data_0210ef60.mUnk_00[k]->mUnk_0a = 0x30 - v1->mUnk_30;
                PlaySoundEffect(0xc);
                v1->mUnk_30++;
            }
        }
    }
    if (v1->mUnk_30 == 0x14 && (v1->mUnk_24 & 2) == 0) {
        for (i = 0; i < 6; i++) {
            func_0206d788(i);
        }
        v1->mUnk_24 |= 2;
    }
    if (data_020b8bec[data_0210ef28] == 1) {
        for (i = 0; i < v1->mUnk_32; i++) {
            if (data_0210ef60.mUnk_00[(s16) (data_0210ef2c[i] + 0x15)]->mUnk_06 - 0x18 <= v2->mUnk_00 &&
                v2->mUnk_00 <= data_0210ef60.mUnk_00[(s16) (data_0210ef2c[i] + 0x15)]->mUnk_06 + 0x18 &&
                data_0210ef60.mUnk_00[(s16) (data_0210ef2c[i] + 0x15)]->mUnk_08 - 0x20 <= v2->mUnk_02 &&
                v2->mUnk_02 <= data_0210ef60.mUnk_00[(s16) (data_0210ef2c[i] + 0x15)]->mUnk_08 - 8 &&
                v3->mUnk_04 == 1) {
                v1->mUnk_24 |= 0x10;
                v1->mUnk_36 = data_0210ef2c[i] + 0x15;
                data_0210ef60.mUnk_00[data_0210ef2c[i] + 0x15]->mUnk_0a = 0;
                PlaySoundEffect(0xb);
                v1->mUnk_00 = func_02045678;
                return;
            }
        }
    }
    i = func_0204556c();
    if (i != -1) {
        v1->mUnk_34 = i;
        v1->mUnk_36 = (u16) i;
        data_0210ef60.mUnk_00[i]->mUnk_0a = 6;
        v1->mUnk_24 |= 8;
        PlaySoundEffect(0xb);
        v1->mUnk_00 = func_02045678;
        return;
    }
    if (func_0202ac30(data_0210ef60.mUnk_50, 0) != 0) {
        v1->mUnk_24 |= 4;
        v1->mUnk_36 = 0x14;
        PlaySoundEffect(0xb);
        v1->mUnk_00 = func_02045678;
    }
}

void func_02045844(void) {
    struct Unk02045a80Z *v1;
    struct Unk021139ac *v3;
    s32 i;
    struct Unk0211399c *v2;
    s32 j;
    s32 k;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (data_020b8bec[data_0210ef28] == 1) {
        for (i = 0; i < v1->mUnk_32; i++) {
            j = data_0210ef2c[i];
            if (data_0210ef60.mUnk_00[(s16) (j + 0x15)]->mUnk_06 - 0x18 <= v2->mUnk_00 &&
                v2->mUnk_00 <= data_0210ef60.mUnk_00[(s16) (j + 0x15)]->mUnk_06 + 0x18 &&
                data_0210ef60.mUnk_00[(s16) (j + 0x15)]->mUnk_08 - 0x20 <= v2->mUnk_02 &&
                v2->mUnk_02 <= data_0210ef60.mUnk_00[(s16) (j + 0x15)]->mUnk_08 - 8 && v3->mUnk_04 == 1) {
                for (; j < v1->mUnk_32 - 1; j++) {
                    data_0210ef60.mUnk_00[j + 0x15]->mUnk_06 = data_0210ef60.mUnk_00[j + 0x16]->mUnk_06;
                    data_0210ef60.mUnk_00[j + 0x15]->mUnk_08 = data_0210ef60.mUnk_00[j + 0x16]->mUnk_08;
                    data_0210ef60.mUnk_00[j + 0x15]->mUnk_0a = data_0210ef60.mUnk_00[j + 0x16]->mUnk_0a;
                }
                data_0210ef60.mUnk_00[v1->mUnk_32 + 0x14]->mUnk_06 = -0x64;
                v1->mUnk_32--;
                for (k = 0; k < v1->mUnk_32; k++) {
                    data_0210ef2c[k] = k;
                }
                PlaySoundEffect(0x16);
                func_020454a0();
                return;
            }
        }
    }
    i = func_0204556c();
    if (i != -1) {
        data_0210ef60.mUnk_00[i]->mUnk_06 = -0x32;
        v1->mUnk_38[i] = 0;
        v1->mUnk_30--;
        PlaySoundEffect(0x16);
        if (v1->mUnk_24 & 2) {
            v1->mUnk_24 &= 0xfffd;
        }
        return;
    }
    if (func_0202ac30(data_0210ef60.mUnk_50, 0) != 0) {
        data_0210ef60.mUnk_50->mUnk_08 = -0x50;
        if (v1->mUnk_24 & 1) {
            v1->mUnk_24 &= 0xfffe;
        }
        PlaySoundEffect(0x16);
    }
}

void func_02045678(void) {
    struct Unk02045a80Z *v1;
    struct Unk0211399c *v2;
    u16 v3;
    s32 x;
    s32 y;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = v2->mUnk_02;
    if (v2->mUnk_04 != 1) {
        if (v1->mUnk_24 & 8) {
            data_0210ef38[v1->mUnk_30 - 1] = v1->mUnk_34;
            data_0210ef60.mUnk_00[v1->mUnk_34]->mUnk_0a = 0x30 - (v1->mUnk_30 - 1);
        }
        if (v1->mUnk_24 & 0x10) {
            func_020454a0();
        }
        if (v1->mUnk_24 & 4) {
            v1->mUnk_24 &= 0xfffb;
        }
        if (v1->mUnk_24 & 8) {
            v1->mUnk_24 &= 0xfff7;
        }
        if (v1->mUnk_24 & 0x10) {
            v1->mUnk_24 &= 0xffef;
        }
        v1->mUnk_00 = func_02045f20;
        return;
    }
    if (v1->mUnk_36 >= 0x15 && v1->mUnk_36 <= 0x1a) {
        v3 += 0x10;
    }
    if (func_02045404(v2->mUnk_00, v3) != 0) {
        data_0210ef60.mUnk_00[v1->mUnk_36]->mUnk_06 = v2->mUnk_00;
        data_0210ef60.mUnk_00[v1->mUnk_36]->mUnk_08 = v3;
        return;
    }
    x = v2->mUnk_00 - 0x80;
    y = v3 - 0x60;
    data_0210ef60.mUnk_00[v1->mUnk_36]->mUnk_06 =
        data_0207c53c->mUnk_00[(FX_Atan2Idx(y, x) >> 4) * 2 + 1] * 0x50 / 0x1000 + 0x80;
    data_0210ef60.mUnk_00[v1->mUnk_36]->mUnk_08 =
        data_0207c53c->mUnk_00[(FX_Atan2Idx(y, x) >> 4) * 2] * 0x3c / 0x1000 + 0x60;
}

void func_02045644(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0204556c(void) {
    struct Unk02045a80Z *v1;
    s32 v3;
    s32 v2;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = -1;
    for (v3 = v1->mUnk_30 - 1; v3 >= 0; v3--) {
        if (func_0202ac30(data_0210ef60.mUnk_00[data_0210ef38[v3]], 0) != 0) {
            v2 = v3;
            v4 = data_0210ef38[v3];
            break;
        }
    }
    if (v2 == -1) {
        return -1;
    }
    for (; v2 < v1->mUnk_30 - 1; v2++) {
        data_0210ef38[v2] = data_0210ef38[v2 + 1];
        data_0210ef60.mUnk_00[data_0210ef38[v2]]->mUnk_0a = 0x30 - v2;
    }
    data_0210ef38[v1->mUnk_30 - 1] = -1;
    return v4;
}

void func_020454a0(void) {
    struct Unk02045a80Z *v1;
    s32 i;
    s32 j;
    s16 a;
    s16 b;

    v1 = GetCurrentTask();
    for (i = 0; i < v1->mUnk_32 - 1; i++) {
        for (j = i + 1; j < v1->mUnk_32; j++) {
            b = data_0210ef2c[j];
            a = data_0210ef2c[i];
            if (data_0210ef60.mUnk_00[a + 0x15]->mUnk_08 < data_0210ef60.mUnk_00[b + 0x15]->mUnk_08) {
                data_0210ef2c[i] = b;
                data_0210ef2c[j] = a;
            }
        }
    }
    for (i = 0; i < v1->mUnk_32; i++) {
        data_0210ef60.mUnk_00[data_0210ef2c[i] + 0x15]->mUnk_0a = i + 0xa;
    }
}

s32 func_02045404(s32 a0, s32 a1) {
    s32 v1;
    s32 v6;
    s32 v2;
    s32 v5;

    v1 = a0 - 0x80;
    v6 = data_0207c53c->mUnk_00[(FX_Atan2Idx(a1 - 0x60, v1) >> 4) * 2 + 1] * 0x50 / 0x1000;
    v2 = a1 - 0x60;
    v5 = data_0207c53c->mUnk_00[(FX_Atan2Idx(v2, v1) >> 4) * 2] * 0x3c / 0x1000;
    return v1 * v1 + v2 * v2 < v6 * v6 + v5 * v5;
}
