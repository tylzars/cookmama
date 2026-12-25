#include "main/code_020187d8.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_020100d4.h"
#include "code_02012770.h"
#include "code_0201297c.h"
#include "main/code_02000b44.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "main/code_020194b8.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"

s32 data_02089748[3] = {0xb, 0x38, -1};
struct Unk020c8198 data_020c8198[4];
s32 data_020d3310;
s32 data_020d3314;

s32 func_02019480(s32 a0) {
    struct Unk02019480Y *v1;
    s32 v2;

    v1 = (struct Unk02019480Y *) GetSaveData();
    for (v2 = 0; v2 < 0x51; v2++) {
        if (a0 == v1->mUnk_0c[v2].mUnk_00) {
            return v2;
        }
    }
    return 0;
}

s32 func_0201943c(void) {
    s32 v5;
    s32 v4;
    s32 v3;
    struct Unk02019480Y *v2;
    s32 v1;

    v1 = func_020193f4();
    v2 = (struct Unk02019480Y *) GetSaveData();
    v3 = 0;
    v4 = 0;
    if (v1 > 0) {
        do {
            v5 = v2->mUnk_ae[v4].mUnk_00;
            v4++;
            if (v5 > v3) {
                v3 = v5;
            }
        } while (v4 < v1);
    }
    return v3;
}

s32 func_020193f4(void) {
    struct Unk02019544 *v1;
    s32 v2;
    s32 v3;

    v1 = func_0201955c(0);
    v2 = 0;
    v3 = 0;
    if (v1[0].mUnk_00 != -1) {
        do {
            v2++;
            v3++;
        } while (v1[v2].mUnk_00 != -1);
    }
    return v3;
}

s32 func_020193bc(s32 a0) {
    struct Unk02019480Y *v1;
    s32 v2;

    v1 = (struct Unk02019480Y *) GetSaveData();
    v2 = 0;
    do {
        if (a0 == v1->mUnk_ae[v2].mUnk_00) {
            return v2;
        }
        v2++;
    } while (v2 < 0x1e);
    return 0;
}

s32 func_02019338(struct BackgroundFileNames *a0) {
    struct Unk020a7358 *v1;
    char *v2;
    char *v3;
    char *v4;

    v1 = func_020197fc()->mUnk_24;
    if (!v1) {
        return 0;
    }
    v2 = a0->mSource.mCharsName;
    func_020537dc(v2 + (func_020537a0(v2) - 9), v1->mUnk_00, 3);
    v3 = a0->mSource.mPaletteName;
    func_020537dc(v3 + (func_020537a0(v3) - 9), v1->mUnk_00, 3);
    v4 = a0->mSource.mScreenMapName;
    func_020537dc(v4 + (func_020537a0(v4) - 9), v1->mUnk_00, 3);
    return 1;
}

s32 func_020192e8(s32 a0) {
    struct Unk020d3328 *v1;
    struct Unk02019480Y *v2;
    s32 v3;

    v1 = func_020197fc();
    v2 = (struct Unk02019480Y *) GetSaveData();
    v3 = v1->mUnk_16;
    if (v3 == 1) {
        if (v2->mUnk_0c[v1->mUnk_00].mUnk_01 < a0) {
            v2->mUnk_0c[v1->mUnk_00].mUnk_01 = a0;
        }
    } else if (v3 == 3) {
        v1->mUnk_0c = a0;
    }
    return 0;
}

s32 func_02019290(void) {
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    v2 = v1->mUnk_3a;
    v3 = 0;
    v4 = 0;
    if (v2 > 0) {
        do {
            v5 = v1->mUnk_3c[v4].mUnk_04;
            v4++;
            v3 += 2 - v5;
        } while (v4 < v2);
    }
    v6 = v3 * 0x64 / v2;
    return v6 / 2;
}

void func_020191f0(void) {
    s32 v1;
    struct Unk020d3328 *v2;
    struct Unk02019480Y *v3;
    s32 v4;

    v1 = func_020194b8() + 1;
    v2 = func_020197fc();
    v3 = GetSaveData();
    if (v2->mUnk_16 != 1) {
        return;
    }
    if (v3->mUnk_0c[v2->mUnk_00].mUnk_00 == 0) {
        v3->mUnk_0c[v2->mUnk_00].mUnk_00 = v1;
        v3->mUnk_0c[v2->mUnk_00].mUnk_01 = -1;
    }
    v1 = func_020194b8() + 1;
    v4 = v2->mUnk_24->mUnk_10;
    if (v4 == 0) {
        return;
    }
    if (v3->mUnk_0c[v4].mUnk_00 != 0) {
        return;
    }
    func_02018efc(v4);
    v3->mUnk_0c[v2->mUnk_24->mUnk_10].mUnk_00 = v1;
    v3->mUnk_0c[v2->mUnk_24->mUnk_10].mUnk_01 = -1;
}

void func_02019118(void) {
    s32 v4;
    s32 v5;
    struct Unk020d3328 *v1;
    struct Unk02019480Y *v2;
    struct Unk02019544 *v3;
    struct Unk020a5780 *v6;

    v1 = func_020197fc();
    v2 = GetSaveData();
    v3 = func_0201955c(0);
    if (v1->mUnk_16 != 1) {
        return;
    }
    for (v4 = 0; v4 < v1->mUnk_3a; v4++) {
        v6 = func_020195ac(v1->mUnk_3c[v4].mUnk_00);
        for (v5 = 0; v3[v5].mUnk_00 != -1; v5++) {
            if (v6->mUnk_04 == func_020195ac(v3[v5].mUnk_04)->mUnk_04) {
                if (v2->mUnk_ae[v5].mUnk_00 == 0) {
                    v2->mUnk_ae[v5].mUnk_00 = func_0201943c() + 1;
                }
                break;
            }
        }
    }
}

s32 func_0201906c(s32 a0, s32 a1) {
    s32 v1;
    struct Unk020d3328 *v2;
    struct Unk020a5780 *v3;
    s32 v4;

    v1 = 1;
    v2 = func_020197fc();
    v3 = func_020195ac(v2->mUnk_24->mUnk_18[a0]);
    if (a1 == 0) {
        if (v2->mUnk_24->mUnk_18[a0 + 1] != 0) {
            return v1;
        }
    } else {
        v3 = func_020195ac(a1);
    }
    for (v4 = 0; data_02089748[v4] != -1; v4++) {
        if (v3->mUnk_04 == data_02089748[v4]) {
            v1 = 0;
            break;
        }
    }
    return v1;
}

static inline u16 func_02018f1c_rand(u16 a0) {
    struct RandomState *v1;

    v1 = GetRandomState();
    v1->mValue = v1->mMultiplier * v1->mValue + v1->mIncrement;
    if (a0 == 0) {
        return v1->mValue >> 0x10;
    }
    return ((v1->mValue >> 0x10) * a0) >> 0x10;
}

void func_02018f1c(void) {
    u16 v1;
    s32 v5;
    s32 *v2;
    struct Unk02019480Y *v3;
    struct Unk02019544 *v4;
    s32 v6;
    s32 v7;

    v1 = 0;
    v2 = func_02019674(0);
    v3 = (struct Unk02019480Y *) GetSaveData();
    v4 = func_0201955c(0);
    func_020537c4(v3, 0, SAVE_DATA_SIZE);
    SetSaveDataMagic();
    for (v6 = 0; v2[v6] != 0; v6++) {
    }
    v5 = v6;
    v6 = 0;
    while (v2[v6] != 0) {
        do {
            v7 = func_02018f1c_rand(v5) + 1;
        } while ((v1 & (1 << v7)) != 0);
        v1 |= 1 << v7;
        v3->mUnk_0c[v2[v6]].mUnk_00 = v7;
        v3->mUnk_0c[v2[v6]].mUnk_01 = -1;
        v6++;
    }
    for (v6 = 0; v4[v6].mUnk_00 != -1; v6++) {
        v3->mUnk_ae[v6].mUnk_02 = 0;
    }
}

s32 func_02018f0c(void) {
    return data_020d3314;
}

void func_02018efc(s32 a0) {
    data_020d3314 = a0;
}

s32 func_02018ea0(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
}

void func_02018e44(void) {
    struct BackgroundFileNames b0[2] = {
        {{3, "data/is/err/bg/errormes_D_bg00*.NCGR", "data/is/err/bg/errormes_D_bg00.NCLR",
          "data/is/err/bg/errormes_D_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/err/bg/errormes_D_bg01*.NCGR", "data/is/err/bg/errormes_D_bg01.NCLR",
          "data/is/err/bg/errormes_D_bg01.NSCR"},
         0,
         0,
         1},
    };

    LoadBackground(&b0[data_020d3310], 0);
}

void func_02018e40(void) {}

void func_02018e28(void) {
    func_02018e44();
    func_02018e40();
}

void func_02018e24(void) {}

void func_02018dc0(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    data_020d3310 = 0;
    func_02018ea0();
    func_02018e28();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    v1->mUnk_00 = func_02018d50;
    v1->mUnk_14 = func_02018e24;
    SetDisplaysOn(1);
}

void func_02018d5c(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    data_020d3310 = 1;
    func_02018ea0();
    func_02018e28();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    v1->mUnk_00 = func_02018d50;
    v1->mUnk_14 = func_02018e24;
    SetDisplaysOn(1);
}

void func_02018d50(void) {
    GetCurrentTask();
}

void func_02018cc8(s32 a0) {
    u16 v1;

    if (MB_CommResponseRequest(a0, 1) != 0) {
        return;
    }
    v1 = ~(1 << a0);
    func_0201801c();
    data_020c8188.mUnk_02 &= v1;
    data_020c8188.mUnk_04 &= v1;
    data_020c8188.mUnk_06 &= v1;
    data_020c8188.mUnk_08 &= v1;
    data_020c8188.mUnk_0a &= v1;
    data_020c8188.mUnk_0c &= v1;
    func_02018004();
    MB_DisconnectChild(a0);
}

s32 func_02018c0c(s32 a0) {
    u16 v1;
    struct Unk02018c0cZ b0;

    func_0201801c();
    v1 = 1 << a0;
    if ((data_020c8188.mUnk_02 & v1) == 0) {
        func_02018004();
        return 0;
    }
    MI_CpuCopy8(&data_020c8188, &b0, 0xe);
    func_02018004();
    if ((b0.mUnk_04 & v1) != 0) {
        return 2;
    }
    if ((b0.mUnk_06 & v1) != 0) {
        return 3;
    }
    if ((b0.mUnk_08 & v1) != 0) {
        return 4;
    }
    if ((b0.mUnk_0a & v1) != 0) {
        return 5;
    }
    return (b0.mUnk_0c & v1) != 0 ? 6 : 1;
}

void func_020187d8(s32 a0, s32 a1, struct Unk020187d8 *a2) {
    u16 v1;
    u8 *v2;
    u16 v5;

    switch (a1) {
        case 2:
            if (func_020166bc() != 9) {
                return;
            }
            data_020c8188.mUnk_02 = data_020c8188.mUnk_02 | (1 << a0);
            data_020c8198[a0 - 1].mUnk_16[0] = a2->mUnk_0a;
            data_020c8198[a0 - 1].mUnk_16[1] = a2->mUnk_0b;
            data_020c8198[a0 - 1].mUnk_16[2] = a2->mUnk_0c;
            data_020c8198[a0 - 1].mUnk_16[3] = a2->mUnk_0d;
            data_020c8198[a0 - 1].mUnk_16[4] = a2->mUnk_0e;
            data_020c8198[a0 - 1].mUnk_16[5] = a2->mUnk_0f;
            data_020c8198[a0 - 1].mUnk_1c = a0;
            return;
        case 3:
            if (func_02018c0c(a0) == 6) {
                return;
            }
            v1 = ~(1 << a0);
            func_0201801c();
            data_020c8188.mUnk_02 &= v1;
            data_020c8188.mUnk_04 &= v1;
            data_020c8188.mUnk_06 &= v1;
            data_020c8188.mUnk_08 &= v1;
            data_020c8188.mUnk_0a &= v1;
            data_020c8188.mUnk_0c &= v1;
            func_02018004();
            return;
        case 0xa:
            if (func_020166bc() != 9 && func_020166bc() != 0xa) {
                func_020184d4(a0);
                return;
            }
            data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & ~(1 << a0);
            data_020c8188.mUnk_04 = data_020c8188.mUnk_04 | (1 << a0);
            func_02018cc8(a0);
            v2 = MB_CommGetChildUser(a0);
            if (v2 == 0) {
                return;
            }
            MI_CpuCopy8(v2, &data_020c8198[a0 - 1], 0x16);
            return;
        case 0xe:
            data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & ~(1 << a0);
            data_020c8188.mUnk_06 = data_020c8188.mUnk_06 | (1 << a0);
            if (data_020c8180 != 0) {
                func_02018398(a0);
                return;
            }
            if (func_020166bc() != 0xa) {
                return;
            }
            func_02018398(a0);
            return;
        case 6:
            data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & ~(1 << a0);
            data_020c8188.mUnk_08 = data_020c8188.mUnk_08 | (1 << a0);
            return;
        case 7:
            data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & ~(1 << a0);
            data_020c8188.mUnk_0a = data_020c8188.mUnk_0a | (1 << a0);
            func_0201678c(9);
            return;
        case 9:
            data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & ~(1 << a0);
            data_020c8188.mUnk_0c = data_020c8188.mUnk_0c | (1 << a0);
            if (data_020c8188.mUnk_0a != 0) {
                return;
            }
            if (func_020166bc() != 0xb) {
                return;
            }
            MB_EndToIdle();
            return;
        case 0xc:
            func_0201803c();
            if (func_020166bc() == 0xb) {
                func_0201678c(0xc);
                return;
            }
            func_0201678c(0);
            return;
        case 0xd:
            switch (a2->mUnk_00) {
                case 8:
                    if (func_020166bc() == 0xa) {
                        func_0201678c(9);
                    }
                    v5 = ~(1 << a0);
                    func_0201801c();
                    data_020c8188.mUnk_02 &= v5;
                    data_020c8188.mUnk_04 &= v5;
                    data_020c8188.mUnk_06 &= v5;
                    data_020c8188.mUnk_08 &= v5;
                    data_020c8188.mUnk_0a &= v5;
                    data_020c8188.mUnk_0c &= v5;
                    func_02018004();
                    break;
                case 1:
                case 2:
                case 9:
                    func_0201678c(4);
                    break;
            }
            return;
        case 1:
        case 4:
        case 5:
        case 8:
        case 0xb:
            break;
        default:
            OS_Terminate();
            break;
    }
}
