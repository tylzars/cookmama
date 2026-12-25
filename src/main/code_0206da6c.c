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

void func_0206e644(void) {
    MIC_Init();
    PM_SetAmp(1);
    PM_SetAmpGain(2);
    data_02113964 = func_0202e6ac(0x80, 0, 0x20);
    data_0211396c.mUnk_00 = (s32(*)()) func_0206e630;
    data_0211396c.mUnk_04 = 0;
    func_0200b254((PMSleepCallbackInfo *) &data_0211396c);
}

void func_0206e630(void) {
    data_02113968 = 0;
}

// non-matching: regs, sched: 12 words differ (first +0xc)
void func_0206e5d4(void) {
    data_02113978.mUnk_04 = data_02113964;
    data_02113978.mUnk_08 = 0x80;
    data_02113978.mUnk_0c = 0x105d;
    data_02113978.mUnk_10 = 1;
    data_02113978.mUnk_14 = 0;
    data_02113978.mUnk_00 = 2;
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

// non-matching: regs, order: 54 words differ (first +0x8)
void func_0206e390(void) {
    s32 v1;
    s32 v2;
    u16 *v3;
    struct Unk02113940 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = 1;
    v2 = 0;
    v3 = data_02113948;
    v4 = &data_02113940;
    do {
        if ((v4->mUnk_00 & v1) != 0) {
            v3[v2] = v3[v2] + 1;
            v5 = v3[v2];
            if (v5 == 1) {
                v6 = v4->mUnk_04 | v1;
                v4->mUnk_02 = v4->mUnk_02 | v1;
                v4->mUnk_04 = v6;
            } else {
                v7 = ~v1;
                v4->mUnk_02 = v4->mUnk_02 & v7;
                if (v5 != 0x1e && v5 != 0x32 && v5 != 0x3c) {
                    if (v5 == 0x41) {
                        v8 = v4->mUnk_04;
                        v3[v2] = 0x3c;
                        v4->mUnk_04 = v8 | v1;
                    } else {
                        v4->mUnk_04 = v4->mUnk_04 & v7;
                    }
                } else {
                    v4->mUnk_04 = v4->mUnk_04 | v1;
                }
            }
        } else {
            v9 = ~v1;
            v10 = v4->mUnk_04 & v9;
            v4->mUnk_02 = v4->mUnk_02 & v9;
            v4->mUnk_04 = v10;
            v3[v2] = 0;
        }
        v2++;
        v1 <<= 1;
    } while (v2 < 0xc);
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
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02084a74.mUnk_00;
    func_0202e0b8(v1, &data_021138d8);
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

// non-matching: size: 4 bytes smaller (0x64 vs 0x68); 7 words differ (first +0x40)
void func_0206df2c(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02084a4c.mUnk_00;
    func_0202e0b8(v1, (struct Unk020d34c4 *) data_0211386c);
    func_0206df1c(data_0211386c);
    ((struct Unk02008cf8B *) data_02113844)->mUnk_14 = (s32(*)()) func_0206da04;
}

void func_0206df1c(void *a0) {
    func_0206de84(a0, 0);
}

void func_0206df04(s32 a0) {
    func_0206de84(data_0211386c, a0);
}

void func_0206de84(u8 *a0, s32 a1) {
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

// non-matching: size: 32 bytes smaller (0xcc vs 0xec); 29 words differ (first +0x5c)
void func_0206dd7c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v1;
    s32 v2;
    struct Unk02113844B *v3;
    struct Unk02113844B **v4;
    struct Unk02113844B *v5;

    v1 = a2;
    v2 = 0;
    if (a4 >= 0xa) {
        func_02006440();
    }
    v3 = data_02113844[a4];
    if (!v3) {
        return;
    }
    func_0202b1a0(&v3->mUnk_20);
    if (v1 < 0) {
        v1 *= -1;
        v2 = 1;
    }
    v4 = data_02113844;
    v4[a4]->mUnk_20 = func_0202b024(1, data_02113844[a4]->mUnk_1c, v1, a3, 0);
    v4[a4]->mUnk_20->mUnk_06 = a0;
    v4[a4]->mUnk_20->mUnk_08 = a1;
    v4[a4]->mUnk_20->mUnk_0a = 0xa;
    v5 = v4[a4];
    if (v2 == 1) {
        v4 = (struct Unk02113844B **) 0xffffffff;
    } else {
        v4 = (struct Unk02113844B **) 0x1;
    }
    v5->mUnk_20->mUnk_1a = 0;
    data_02113844[a4]->mUnk_24 = v4;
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

// non-matching: size: 4 bytes smaller (0xa8 vs 0xac); 14 words differ (first +0x24)
void func_0206dc88(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v1;

    if (a3 >= 0xa) {
        func_02006440();
    }
    v1 = *(s32 *) ((u8 *) data_02113844 + (a3 << 2));
    if (v1 == 0) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (v1 + 0x20));
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x20) = (s32) func_0202b024(
        1, (void *) (*(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x1c)), 0, a2, 0);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x20) + 6) = a0;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x20) + 8) = a1;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x20) + 0xa) = 0xa;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113844 + (a3 << 2)) + 0x24) = 8;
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

// non-matching: regs, order: 72 words differ (first +0x10)
void func_0206da6c(void) {
    struct Unk0206da6cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    switch (v2) {
        case 2:
        case 4:
            break;
        default:
            if (v2 != 6) {
                if (v2 == 1) {
                    v1->mUnk_24 = 7;
                    return;
                }
                if (v2 == 3) {
                    v1->mUnk_20->mUnk_1a = 0x1f;
                    v1->mUnk_24 = 8;
                    return;
                }
                if (v2 == 5) {
                    func_0202bfe4(v1->mUnk_20, 8);
                    v1->mUnk_20->mUnk_1a = 0x1f;
                    v1->mUnk_24 = 8;
                    return;
                }
                if (v2 >= 0) {
                    return;
                }
                if (func_02038374() == 0) {
                    return;
                }
                v1->mUnk_28 = v1->mUnk_28 + 1;
                if (v1->mUnk_28 >= 0xb4) {
                    v1->mUnk_28 = 0;
                    v1->mUnk_24 = -v1->mUnk_24;
                }
                return;
            }
            break;
        case 7:
            v1->mUnk_28 = v1->mUnk_28 + 1;
            if (v1->mUnk_28 >= 0x20) {
                v1->mUnk_28 = 0;
            }
            v3 = v1->mUnk_28 << 0xf;
            v4 = (s16) ((struct Unk0206da6cX *) data_0207c53c)[v3 + ((u32) (v3 >> 4) >> 0x1b) >> 9].mUnk_00 * 0x1f;
            v1->mUnk_20->mUnk_1a = v4 / 0x1000;
            return;
    }
    v1->mUnk_20->mUnk_1a = 0;
    v1->mUnk_24 = 9;
}
