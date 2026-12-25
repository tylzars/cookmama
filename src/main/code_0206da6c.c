#include "main/code_0206da6c.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_0200af20.h"
#include "code_0200af30.h"
#include "code_0200b224.h"
#include "code_0200b284.h"
#include "code_0200b6a8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 (*data_021138d4)();
struct Unk020d34c4 data_021138d8;
struct Unk02113940 data_02113940;
u16 data_02113948[12];
s8 data_02113960;
struct Unk0202e6ac *data_02113964;
s32 data_02113968;
PMSleepCallbackInfo data_0211396c;
struct Unk02113978 data_02113978;

void func_0206e644(void) {
    MIC_Init();
    PM_SetAmp(1);
    PM_SetAmpGain(2);
    data_02113964 = func_0202e6ac(0x80, 0, 0x20);
    data_0211396c.mCallback = (PMSleepCallback) func_0206e630;
    data_0211396c.mArg = 0;
    func_0200b254(&data_0211396c);
}

void func_0206e630(void) {
    data_02113968 = 0;
}

void func_0206e5d4(void) {
    data_02113978.mUnk_00 = 2;
    data_02113978.mUnk_04 = data_02113964;
    data_02113978.mUnk_08 = 0x80;
    data_02113978.mUnk_0c = 0x105d;
    data_02113978.mUnk_10 = 1;
    data_02113978.mUnk_14 = 0;
    if (MIC_StartAutoSampling((MICAutoParam *) (&data_02113978)) == 0) {
        return;
    }
    func_02006440();
}

void func_0206e5b0(void) {
    if (MIC_StopAutoSampling() == 0) {
        return;
    }
    func_02006440();
}

void func_0206e54c(void) {
    s32 v1;
    s8 *v2;

    v1 = data_02113968;
    if (v1 < 0x1e) {
        data_02113968 = v1 + 1;
        data_02113960 = 0;
        return;
    }
    v2 = func_0200af20();
    if (!v2) {
        data_02113960 = 0;
    } else {
        data_02113960 = *v2;
    }
}

s32 func_0206e53c(void) {
    return data_02113960;
}

void func_0206e510(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_0206e5d4();
    v1->mUnk_00 = (s32(*)()) func_0206e54c;
    v1->mUnk_14 = (s32(*)()) func_0206e5b0;
}

void func_0206e494(void) {
    data_02113940.mUnk_00 = ((*(vu16 *) 0x4000130 | *(vu16 *) 0x27fffa8) ^ 0x2fff) & 0x2fff;
    func_0206e390();
    data_02113940.mUnk_06 = data_02113940.mUnk_04 & 0xf0;
    data_02113940.mUnk_06 = data_02113940.mUnk_06 | (u16) (data_02113940.mUnk_02 & 0x2f0f);
}

void func_0206e390(void) {
    s32 v2;
    s32 v1;

    v1 = 1;
    for (v2 = 0; v2 < 0xc; v2++) {
        if ((data_02113940.mUnk_00 & v1) != 0) {
            data_02113948[v2]++;
            if (data_02113948[v2] == 1) {
                data_02113940.mUnk_02 |= v1;
                data_02113940.mUnk_04 |= v1;
            } else {
                data_02113940.mUnk_02 &= ~v1;
                if (data_02113948[v2] == 0x1e || data_02113948[v2] == 0x32 || data_02113948[v2] == 0x3c) {
                    data_02113940.mUnk_04 |= v1;
                } else if (data_02113948[v2] == 0x41) {
                    data_02113940.mUnk_04 |= v1;
                    data_02113948[v2] = 0x3c;
                } else {
                    data_02113940.mUnk_04 &= ~v1;
                }
            }
        } else {
            data_02113940.mUnk_02 &= ~v1;
            data_02113940.mUnk_04 &= ~v1;
            data_02113948[v2] = 0;
        }
        v1 <<= 1;
    }
}

s32 func_0206e37c(s32 a0) {
    return ((u16 *) &data_02113940)[a0];
}

void func_0206e2e8(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_021138d4 = 0;
    func_0206e238();
    func_0206e1f0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0206e1bc, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206e2ac;
    v1->mUnk_14 = (s32(*)()) func_0206e294;
    func_0202c1a0(1);
}

void func_0206e2ac(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_021138d4;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_021138d4 = 0;
    }
}

void func_0206e294(void) {
    func_0202b0f0();
    func_0206e1dc();
}

s32 func_0206e238(void) {
    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1100;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
}

void func_0206e1f0(void) {
    struct Unk020226d0 b0 = {
        {0, 0, "data/yama/sp/MG_mess00*.NCBR", "data/yama/sp/MG_mess000.NCER", 0, "data/yama/sp/MG_mess000.NCLR"}};

    func_0202e0b8(&b0, &data_021138d8);
}

void func_0206e1dc(void) {
    func_0202e5e0(&data_021138d8);
}

void func_0206e1bc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_0206e0b4();
    *v1 = (s32(*)()) func_0206e090;
}

void func_0206e0b4(void) {
    struct Unk0206e0b4Y *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v1->mUnk_1c = func_0202b024(1, &data_021138d8, 0, -1, 1);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_0c = 0;
    v1->mUnk_1c->mUnk_0e = 0;
    v1->mUnk_20 = func_0202b024(1, &data_021138d8, v2->mUnk_30.mUnk_01 + 2 - v2->mUnk_30.mUnk_00, -1, 1);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = 0x60;
    v1->mUnk_20->mUnk_0c = 0;
    v1->mUnk_20->mUnk_0e = 0;
    v1->mUnk_24 = func_0202b024(1, &data_021138d8, 1, -1, 1);
    v1->mUnk_24->mUnk_06 = 0x80;
    v1->mUnk_24->mUnk_08 = 0x60;
    v1->mUnk_24->mUnk_0c = 0;
    v1->mUnk_24->mUnk_0e = 0;
}

void func_0206e090(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0202cab4() == 0) {
        *v1 = (s32(*)()) func_0206df94;
    }
}

void func_0206df94(void) {
    struct Unk0206df94W *v1;
    u16 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0206df94X *v6;
    struct Unk0206df94Y *v7;
    struct Unk0206df94Z *v8;

    v1 = func_0202f368();
    v2 = 0x1000;
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v3 = v1->mUnk_28;
    if (v3 <= 9) {
        v5 = v3 * 0x1800;
        v2 = v5 / 9;
    } else if (v3 <= 0xc) {
        v4 = v3 - 9 << 0xb;
        v2 = 0x1800 - v4 / 3;
    }
    v1->mUnk_24->mUnk_0e = v2;
    v6 = v1->mUnk_24;
    v6->mUnk_0c = v6->mUnk_0e;
    v1->mUnk_20->mUnk_0e = v1->mUnk_24->mUnk_0c;
    v7 = v1->mUnk_20;
    v7->mUnk_0c = v7->mUnk_0e;
    v1->mUnk_1c->mUnk_0e = v1->mUnk_20->mUnk_0c;
    v8 = v1->mUnk_1c;
    v8->mUnk_0c = v8->mUnk_0e;
    if (v1->mUnk_28 != 0x3c) {
        return;
    }
    data_021138d4 = func_020197fc()->mUnk_28->mUnk_08;
    v1->mUnk_10 = 1;
}

void func_0206df2c(void) {
    struct Unk020226d0 b0 = {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER",
                              "data/com/obj/MG_yaji00.NANR", "data/com/obj/MG_yaji00.NCLR"}};

    func_0202e0b8(&b0, data_0211386c);
    func_0206df1c(data_0211386c);
    data_02113844[0]->mUnk_14 = func_0206da04;
}

void func_0206df1c(void *a0) {
    func_0206de84(a0, 0);
}

void func_0206df04(s32 a0) {
    func_0206de84(data_0211386c, a0);
}

void func_0206de84(void *a0, s32 a1) {
    if (a1 >= 0xa) {
        func_02006440();
    }
    if (((struct Unk0206de84Z **) data_02113844)[a1]) {
        return;
    }
    ((struct Unk0206de84Z **) data_02113844)[a1] =
        (struct Unk0206de84Z *) func_0202f564((s32(*)()) func_0206da6c, 0x12);
    ((struct Unk0206de84Z **) data_02113844)[a1]->mUnk_1c = a0;
    ((struct Unk0206de84Z **) data_02113844)[a1]->mUnk_24 = 0;
    ((struct Unk0206de84Z **) data_02113844)[a1]->mUnk_2c = a1;
    ((struct Unk0206de84Z **) data_02113844)[a1]->mUnk_14 = (s32(*)()) func_0206da44;
}

void func_0206de68(s32 a0, s32 a1, s32 a2, s32 a3) {
    func_0206dd7c(a0, a1, a2, a3, 0);
}

void func_0206dd7c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v2;

    v2 = 0;
    if (a4 >= 0xa) {
        func_02006440();
    }
    if (!data_02113844[a4]) {
        return;
    }
    func_0202b1a0(&data_02113844[a4]->mUnk_20);
    if (a2 < 0) {
        a2 *= -1;
        v2 = 1;
    }
    data_02113844[a4]->mUnk_20 = func_0202b024(1, data_02113844[a4]->mUnk_1c, a2, a3, 0);
    data_02113844[a4]->mUnk_20->mUnk_06 = a0;
    data_02113844[a4]->mUnk_20->mUnk_08 = a1;
    data_02113844[a4]->mUnk_20->mUnk_0a = 0xa;
    data_02113844[a4]->mUnk_20->mUnk_1a = 0;
    data_02113844[a4]->mUnk_24 = v2 == 1 ? -1 : 1;
}

void func_0206dd6c(s32 a0, s32 a1) {
    func_0206dd58(a0, a1, 0);
}

void func_0206dd58(s32 a0, s32 a1, s32 a2) {
    func_0206dc88(a0, a1, 0, a2);
}

void func_0206dd48(s32 a0, s32 a1) {
    func_0206dd34(a0, a1, 0);
}

void func_0206dd34(s32 a0, s32 a1, s32 a2) {
    func_0206dc88(a0, a1, 8, a2);
}

void func_0206dc88(s32 a0, s32 a1, s32 a2, s32 a3) {
    if (a3 >= 0xa) {
        func_02006440();
    }
    if (!data_02113844[a3]) {
        return;
    }
    func_0202b1a0(&data_02113844[a3]->mUnk_20);
    data_02113844[a3]->mUnk_20 = func_0202b024(1, data_02113844[a3]->mUnk_1c, 0, a2, 0);
    data_02113844[a3]->mUnk_20->mUnk_06 = a0;
    data_02113844[a3]->mUnk_20->mUnk_08 = a1;
    data_02113844[a3]->mUnk_20->mUnk_0a = 0xa;
    data_02113844[a3]->mUnk_24 = 8;
}

void func_0206dc78(s32 a0) {
    func_0206dbb0(a0, 0);
}

void func_0206dbb0(s32 a0, s32 a1) {
    struct Unk0206dbb0Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    if (a1 >= 0xa) {
        func_02006440();
    }
    v1 = ((struct Unk0206dbb0Z **) data_02113844)[a1];
    if (!v1) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2 == 0) {
        return;
    }
    if (v2 == 7 || v2 < 0) {
        v3 = a0 < 0 ? -a0 : a0;
        if (v3 == 1) {
            return;
        }
        v4 = a0 < 0 ? -a0 : a0;
        if (v4 == 3) {
            return;
        }
        v5 = a0 < 0 ? -a0 : a0;
        if (v5 == 5) {
            return;
        }
    }
    v6 = a0 < 0 ? -a0 : a0;
    if (v2 != v6) {
        v1->mUnk_28 = 0;
        ((struct Unk0206dbb0Z **) data_02113844)[a1]->mUnk_24 = a0;
    }
}

void func_0206da6c(void) {
    struct Unk0206da6cY *v1;

    v1 = func_0202f368();
    if (v1->mUnk_24 != 7) {
        if (v1->mUnk_24 == 2 || v1->mUnk_24 == 4 || v1->mUnk_24 == 6) {
            v1->mUnk_20->mUnk_1a = 0;
            v1->mUnk_24 = 9;
        } else if (v1->mUnk_24 == 1) {
            v1->mUnk_24 = 7;
        } else if (v1->mUnk_24 == 3) {
            v1->mUnk_20->mUnk_1a = 0x1f;
            v1->mUnk_24 = 8;
        } else if (v1->mUnk_24 == 5) {
            func_0202bfe4(v1->mUnk_20, 8);
            v1->mUnk_20->mUnk_1a = 0x1f;
            v1->mUnk_24 = 8;
        } else if (v1->mUnk_24 < 0) {
            if (func_02038374() != 0) {
                v1->mUnk_28++;
                if (v1->mUnk_28 >= 0xb4) {
                    v1->mUnk_28 = 0;
                    v1->mUnk_24 = -v1->mUnk_24;
                }
                return;
            }
        }
    } else {
        v1->mUnk_28++;
        if (v1->mUnk_28 >= 0x20) {
            v1->mUnk_28 = 0;
        }
        v1->mUnk_20->mUnk_1a =
            ((struct Unk0206da6cX *) data_0207c53c)[(v1->mUnk_28 << 0xf) / 32 >> 4].mUnk_00 * 0x1f / 0x1000;
    }
}
