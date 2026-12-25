#include "main/code_0202ec14.h"
#include "arena_cache_init_2.h"
#include "code_02000f28.h"
#include "code_02000f2c.h"
#include "code_020010ac.h"
#include "code_02003834.h"
#include "code_0200386c.h"
#include "code_02005fd0.h"
#include "code_02006440.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_0200c6f4.h"
#include "code_0200c754.h"
#include "code_0200ca98.h"
#include "code_020730bc.h"
#include "code_020739e0.h"
#include "code_02073a78.h"
#include "code_02073a90.h"
#include "code_02073b60.h"
#include "code_02073b70.h"
#include "code_020740f4.h"
#include "code_0207468c.h"
#include "code_020747c8.h"
#include "code_02074808.h"
#include "code_02074a7c.h"
#include "code_020751ac.h"
#include "code_020756fc.h"
#include "code_02075720.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201d884.h"
#include "main/code_020222d8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_player_control.h"

u8 data_0210aca0[272];
struct Unk02019480Y data_0210adb0;

u16 data_020afab4 = 0x3e7;
u8 *data_020afab8 = (u8 *) "/Data/sound/sound_data.sdat";
struct Unk020afad8 data_020afad8[126] = {
    {0, 0, 0, 0, 0},     {9, 0, 2, 0, 60},    {9, 0, 2, 1, 60},    {9, 0, 2, 2, 60},    {9, 0, 2, 3, 60},
    {9, 0, 2, 4, 60},    {9, 0, 2, 5, 60},    {9, 0, 2, 6, 60},    {9, 0, 2, 7, 60},    {9, 0, 2, 8, 60},
    {9, 0, 2, 9, 60},    {9, 0, 2, 10, 60},   {9, 0, 2, 11, 60},   {9, 0, 2, 12, 60},   {9, 0, 2, 13, 60},
    {9, 0, 2, 14, 60},   {9, 0, 2, 15, 60},   {9, 0, 2, 16, 60},   {9, 0, 2, 17, 60},   {9, 0, 2, 18, 60},
    {9, 0, 2, 19, 60},   {9, 0, 2, 20, 60},   {9, 0, 2, 21, 60},   {9, 0, 2, 22, 60},   {9, 0, 2, 23, 60},
    {10, 1, 3, 0, 60},   {11, 2, 4, 0, 60},   {12, 3, 5, 0, 60},   {13, 4, 6, 0, 60},   {14, 5, 7, 0, 60},
    {15, 6, 8, 0, 60},   {16, 7, 9, 0, 60},   {17, 8, 10, 0, 60},  {18, 9, 11, 0, 60},  {19, 10, 12, 0, 60},
    {20, 11, 13, 0, 60}, {21, 12, 14, 0, 60}, {22, 13, 15, 0, 60}, {23, 14, 16, 0, 90}, {24, 15, 17, 0, 90},
    {25, 16, 18, 0, 90}, {26, 17, 19, 0, 60}, {27, 18, 20, 0, 60}, {28, 19, 21, 0, 60}, {29, 20, 22, 0, 60},
    {30, 21, 23, 0, 60}, {31, 22, 24, 0, 60}, {32, 23, 25, 0, 60}, {33, 24, 26, 0, 60}, {34, 25, 27, 0, 60},
    {35, 26, 28, 0, 60}, {36, 27, 29, 0, 60}, {37, 28, 30, 0, 60}, {38, 29, 31, 0, 60}, {39, 30, 32, 0, 60},
    {40, 31, 33, 0, 60}, {41, 32, 34, 0, 60}, {42, 33, 35, 0, 60}, {43, 34, 36, 0, 60}, {44, 35, 37, 0, 60},
    {46, 36, 38, 0, 60}, {47, 37, 39, 0, 60}, {47, 37, 37, 1, 60}, {48, 38, 40, 0, 60}, {49, 39, 41, 0, 60},
    {50, 40, 42, 0, 60}, {45, 41, 43, 0, 60}, {51, 42, 44, 0, 60}, {51, 42, 44, 1, 60}, {51, 42, 44, 2, 60},
    {60, 51, 53, 0, 60}, {60, 51, 53, 1, 60}, {52, 43, 45, 0, 60}, {53, 44, 46, 0, 60}, {54, 45, 47, 0, 60},
    {55, 46, 48, 0, 60}, {56, 47, 49, 0, 60}, {56, 47, 49, 1, 60}, {56, 47, 49, 2, 60}, {57, 48, 50, 0, 60},
    {58, 49, 51, 0, 60}, {59, 50, 52, 0, 60}, {59, 50, 52, 1, 60}, {59, 50, 52, 2, 60}, {61, 52, 54, 0, 60},
    {62, 53, 55, 0, 60}, {63, 54, 56, 0, 60}, {64, 55, 57, 0, 60}, {65, 56, 58, 0, 60}, {66, 57, 59, 0, 60},
    {67, 58, 60, 0, 60}, {68, 59, 61, 0, 60}, {68, 59, 61, 1, 60}, {69, 60, 62, 0, 60}, {69, 60, 62, 1, 60},
    {69, 60, 62, 2, 60}, {70, 61, 63, 0, 60}, {71, 62, 64, 0, 60}, {72, 63, 65, 0, 60}, {73, 64, 66, 0, 60},
    {74, 65, 67, 0, 60}, {75, 66, 68, 0, 60}, {76, 67, 69, 0, 60}, {77, 68, 70, 0, 60}, {78, 69, 71, 0, 60},
    {80, 72, 74, 0, 60}, {82, 73, 75, 0, 60}, {82, 73, 75, 1, 60}, {82, 73, 75, 2, 60}, {83, 74, 76, 0, 60},
    {79, 70, 72, 0, 60}, {79, 70, 72, 1, 60}, {81, 71, 73, 0, 60}, {84, 75, 77, 0, 60}, {84, 75, 77, 1, 60},
    {85, 76, 78, 0, 60}, {85, 76, 78, 1, 60}, {86, 77, 79, 0, 60}, {87, 78, 80, 0, 60}, {88, 79, 81, 0, 60},
    {89, 80, 82, 0, 60}, {90, 81, 83, 0, 60}, {91, 82, 84, 0, 60}, {91, 82, 84, 1, 60}, {92, 83, 85, 0, 60},
    {93, 84, 86, 0, 60},
};
struct Unk020afd50B *data_020afd50 = (struct Unk020afd50B *) data_02100c9c;
struct NNSSndSeqPlayer *data_02100ba4;
struct NNSSndHeap *data_02100ba8;
struct NNSSndSeqPlayer *data_02100bac;
struct Unk0202e6ac *data_02100bb0;
s32 data_02100bb4[20];
struct Unk02100c04 data_02100c04;
u16 data_02100c94;
struct Unk0202f35c *data_02100c98;
struct Unk0202f35c *data_02100c9c[256];
struct Unk0202f35c data_0210109c[256];
u8 data_0210ac9c;

void func_0202f8b4(void) {
    data_0210ac9c = 1;
    func_0202f638();
    func_0202ef24();
    func_0202b2e8();
    func_0202c918();
}

void func_0202f834(void) {
    struct Unk0202f834Z *v1;
    struct Unk0202f35c *v2;

    v1 = func_0202f368();
    if (func_0202cab4() != 0) {
        return;
    }
    if (v1->mUnk_24 == 0 && func_0202ca14() != 0x10) {
        return;
    }
    func_0202cc20(0x10);
    func_0202f378();
    if (v1->mUnk_1c == 0) {
        return;
    }
    v2 = func_0202f564(func_0202f7f8, 0xff02);
    v2->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_1c;
    if (func_0202f6e8() != 0) {
        v2->mUnk_20 = (struct Unk0206c5e8W *) func_02018d5c;
    }
}

void func_0202f7f8(void) {
    struct Unk0202f7f8Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    v1->mUnk_28 = v2 + 1;
    if (v2 == 0) {
        return;
    }
    func_0202f564(v1->mUnk_20, 0xff02);
    v1->mUnk_10 = 1;
}

u16 *func_0202f7ec(void) {
    return &data_0210adb0.mUnk_00;
}

struct Unk02019480Y *func_0202f7e0(void) {
    return &data_0210adb0;
}

void func_0202f7c4(void) {
    func_0202f7e0()->mUnk_04 = 0x218;
}

s32 func_0202f770(void) {
    struct Unk02019480Y *v1;
    s32 v2;

    v1 = func_0202f7e0();
    v2 = GetCRC16(0, v1->mUnk_02, func_0202f768() - 2);
    if (func_0202f7e0()->mUnk_04 == 0x218) {
        return v2 == func_0202f7e0()->mUnk_00;
    }
    return 0;
}

s32 func_0202f768(void) {
    return 0x108;
}

void func_0202f74c(struct Unk02019480Y *a0, u8 *a1) {
    func_020537dc(a1, a0, 0x108);
}

s32 func_0202f6e8(void) {
    s32 v1;

    v1 = 0;
    if (func_020537d0(&data_0210adb0.mUnk_00, data_0210aca0, 0x108) != 0) {
        data_0210adb0.mUnk_00 = GetCRC16(v1, ((struct Unk02019480Y *) &data_0210adb0)->mUnk_02, 0x106);
        v1 = func_0202f144();
        func_0202f74c(&data_0210adb0, data_0210aca0);
    }
    return v1;
}

s32 func_0202f6d0(void) {
    return (data_0210ac9c - 1) & 0xff;
}

struct Unk0202f35c **func_0202f638(void) {
    u32 v2;
    struct Unk020afd50B *v3;

    for (v2 = 0; v2 < 0x100; v2++) {
        data_02100c9c[v2] = &data_0210109c[v2];
    }
    v3 = data_020afd50 + 2;
    data_02100c9c[0] = 0;
    data_0210109c[0].mUnk_00 = func_0202f358;
    data_0210109c[0].mUnk_18 = 0;
    data_0210109c[0].mUnk_04 = 0;
    data_0210109c[0].mUnk_08 = &data_0210109c[1];
    data_02100c9c[1] = 0;
    data_020afd50 = v3;
    data_0210109c[1].mUnk_00 = func_0202f358;
    data_0210109c[1].mUnk_18 = 0xffff;
    data_0210109c[1].mUnk_04 = data_0210109c;
    data_0210109c[1].mUnk_08 = 0;
    data_02100c98 = data_0210109c;
    return &data_02100c98;
}

struct Unk0202f35c *func_0202f564(void (*a0)(), u32 a1) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    if (data_020afd50 == (struct Unk020afd50B *) &data_02100c9c[255]) {
        OS_Terminate();
    }
    data_020afd50->mUnk_00->mUnk_00 = a0;
    data_020afd50->mUnk_00->mUnk_18 = a1;
    data_020afd50->mUnk_00->mUnk_0c = 0;
    while (TRUE) {
        if (v1->mUnk_18 > a1) {
            data_020afd50->mUnk_00->mUnk_08 = v1;
            data_020afd50->mUnk_00->mUnk_04 = v1->mUnk_04;
            v1->mUnk_04->mUnk_08 = data_020afd50->mUnk_00;
            v1->mUnk_04 = data_020afd50->mUnk_00;
            break;
        }
        v1 = v1->mUnk_08;
    }
    data_020afd50->mUnk_00 = 0;
    data_020afd50++;
    return v1->mUnk_04;
}

struct Unk0202f35c *func_0202f488(void (*a0)(), u32 a1, struct Unk020e8fdcB *a2) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    if (data_020afd50 == (struct Unk020afd50B *) &data_02100c9c[255]) {
        OS_Terminate();
    }
    data_020afd50->mUnk_00->mUnk_00 = a0;
    data_020afd50->mUnk_00->mUnk_18 = a1;
    data_020afd50->mUnk_00->mUnk_0c = (s32) a2;
    while (TRUE) {
        if (v1->mUnk_18 > a1) {
            data_020afd50->mUnk_00->mUnk_08 = v1;
            data_020afd50->mUnk_00->mUnk_04 = v1->mUnk_04;
            v1->mUnk_04->mUnk_08 = data_020afd50->mUnk_00;
            v1->mUnk_04 = data_020afd50->mUnk_00;
            break;
        }
        v1 = v1->mUnk_08;
    }
    data_020afd50->mUnk_00 = 0;
    data_020afd50++;
    return v1->mUnk_04;
}

void func_0202f430(void) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    while (TRUE) {
        v1 = v1->mUnk_08;
        if (v1) {
            data_02100c98 = v1;
            if (v1->mUnk_1a == 0) {
                v1->mUnk_00();
            }
            continue;
        }
        break;
    }
    data_02100c98 = func_0202f35c();
    func_0202f3a8();
}

void func_0202f3a8(void) {
    struct Unk0202f35c *v1;
    struct Unk0202f35c *v2;
    void (*v3)();

    v1 = func_0202f35c();
    do {
        v2 = v1->mUnk_08;
        if (v1->mUnk_10 == 1) {
            v1->mUnk_04->mUnk_08 = v2;
            v1->mUnk_08->mUnk_04 = v1->mUnk_04;
            v3 = v1->mUnk_14;
            if (v3 != 0) {
                v3(v1);
            }
            MI_CpuFill8(v1, 0, 0x9c);
            data_020afd50--;
            data_020afd50->mUnk_00 = v1;
        }
        v1 = v2;
    } while (v2->mUnk_08);
}

void func_0202f378(void) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c()->mUnk_08;
    while (TRUE) {
        if (v1->mUnk_08) {
            v1->mUnk_10 = 1;
            v1 = v1->mUnk_08;
            continue;
        }
        break;
    }
}

void *func_0202f368(void) {
    return data_02100c98;
}

struct Unk0202f35c *func_0202f35c(void) {
    return data_0210109c;
}

void func_0202f358(void) {}

void func_0202f318(s32 a0) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    while (TRUE) {
        if (v1->mUnk_08 == 0) {
            return;
        }
        if (v1->mUnk_18 >= 0x10 && v1->mUnk_18 <= 0x3f) {
            v1->mUnk_1a = a0;
        }
        v1 = v1->mUnk_08;
    }
}

void func_0202f224(s32 a0) {
    func_0202f564(func_0202eb14, 0x50);
    func_0202f564(func_0202ba04, 0x51);
    func_0202f564(func_0202eae0, 0x52);
    func_0202f564(func_0202eb00, 0x5a);
    func_0202f564(func_0202b9b0, 0x5b);
    func_0202f564(func_0202eac0, 0x5c);
    func_0202f564(func_0202eb34, 0x60);
    func_0202f564(func_0202b95c, 0x61);
    func_0202f564(func_0202eb28, 0x62);
    func_0202f564(func_0202b910, 0x70);
    func_0202f564(func_0202c890, 0x70);
    if (a0 == 0) {
        return;
    }
    if (func_020197fc()->mUnk_1a != 1) {
        return;
    }
    func_0202f564(func_020225ac, 0x40);
    func_0202f564(func_0201e490, 0x40);
}

void func_0202f208(void) {
    (*(struct Unk0202f208Z *) &OSi_IrqThreadQueue).mUnk_3ff8 =
        (*(struct Unk0202f208Z *) &OSi_IrqThreadQueue).mUnk_3ff8 | 1;
}

void func_0202f1c8(s32 a0) {
    data_02100c94 = OS_GetLockID();
    CARD_LockBackup(data_02100c94);
    CARD_IdentifyBackup(0x901);
    CARD_UnlockBackup(data_02100c94);
}

s32 func_0202f144(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    CARD_LockBackup(data_02100c94);
    v2 = func_0202f768();
    CARDi_RequestStreamCommand(func_0202f7ec(), 0, v2, 0, 0, 1, 8, 0xa, 2);
    CARD_WaitBackupAsync();
    if (CARD_GetResultCode() != 0) {
        v1 = 1;
    }
    CARD_UnlockBackup(data_02100c94);
    return v1;
}

s32 func_0202f0c4(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    CARD_LockBackup(data_02100c94);
    v2 = func_0202f768();
    if (CARDi_RequestStreamCommand(0, func_0202f7ec(), v2, 0, 0, 0, 6, 1, 0) == 0) {
        CARD_GetResultCode();
        v1 = 1;
    }
    CARD_UnlockBackup(data_02100c94);
    return v1;
}

void func_0202f07c(void) {
    func_0202f040();
    func_0202e710();
    func_0202c570();
    func_0202cf28();
    func_0206e908();
    func_0206e8b4();
    func_0206e644();
    func_0202f1c8(func_0206eac4((u16) * (volatile s32 *) 0x27ffc3c));
}

s32 func_0202f040(void) {
    s32 v1;

    OS_Init();
    func_02000f28();
    GX_Init();
    OS_InitTick();
    CARD_Init();
    GX_DispOff();
    v1 = reg_GXS_DB_DISPCNT & ~0x10000;
    reg_GXS_DB_DISPCNT = v1;
    return v1;
}

void func_0202f000(void) {
    OS_SetIrqFunction(1, (void (*)(u32)) func_0202f208);
    OS_SetIrqMask(1);
    reg_OS_IME;
    reg_OS_IME = 1;
    GX_VBlankIntr(1);
}

void func_0202ef24(void) {
    struct Unk0202e6ac *v1;
    NNSSndHeap *v2;
    u8 *v3;

    data_020afab4 = 0x3e7;
    NNS_SndInit();
    v1 = func_0202e6ac(0xc0000, 0, -0x10);
    data_02100bb0 = v1;
    v2 = NNS_SndHeapCreate(v1, 0xc0000);
    v3 = data_020afab8;
    data_02100ba8 = v2;
    NNS_SndArcInit(&data_02100c04, v3, v2, 0);
    NNS_SndArcPlayerSetup(data_02100ba8);
    if (NNS_SndArcGetPlayerInfo(0xa)) {
        NNS_SndPlayerSetPlayableSeqCount(0xa, 0x10);
        NNS_SndArcGetPlayerInfo(0xa);
    }
    NNS_SndArcLoadGroup(9, data_02100ba8);
    NNS_SndHeapSaveState(data_02100ba8);
    NNS_SndHandleInit(&data_02100bac);
    NNS_SndHandleInit(&data_02100ba4);
}

void func_0202ee70(void) {
    struct Unk0202e6ac *v1;
    NNSSndHeap *v2;
    u8 *v3;

    data_020afab4 = 0x3e7;
    v1 = func_0202e6ac(0x20000, 0, -0x10);
    data_02100bb0 = v1;
    v2 = NNS_SndHeapCreate(v1, 0x20000);
    v3 = data_020afab8;
    data_02100ba8 = v2;
    NNS_SndArcInit(&data_02100c04, v3, v2, 0);
    NNS_SndArcPlayerSetup(data_02100ba8);
    NNS_SndArcLoadGroup(9, data_02100ba8);
    NNS_SndHeapSaveState(data_02100ba8);
    NNS_SndHandleInit(&data_02100bac);
    NNS_SndHandleInit(&data_02100ba4);
}

void func_0202ee28(void) {
    NNS_SndHandleReleaseSeq(&data_02100bac);
    NNS_SndHandleReleaseSeq(&data_02100ba4);
    NNS_SndHeapDestroy(data_02100ba8);
    func_0202e680(data_02100bb0);
}

void func_0202edb0(u32 a0) {
    if (data_020afab4 == a0) {
        return;
    }
    if (a0 >= 9) {
        return;
    }
    NNS_SndHeapLoadState(data_02100ba8, 1);
    NNS_SndArcLoadSeq(a0, data_02100ba8);
    NNS_SndArcPlayerStartSeq(&data_02100bac, a0);
    NNS_SndPlayerSetChannelPriority(&data_02100bac, 0x7f);
    func_0202ed98(0x100);
    data_020afab4 = a0;
}

void func_0202ed98(s32 a0) {
    NNS_SndPlayerSetTempoRatio(&data_02100bac, a0);
}

u16 *func_0202ed64(void) {
    NNS_SndPlayerStopSeq(&data_02100bac, 0x1e);
    data_020afab4 = 0x3e7;
    return &data_020afab4;
}

void func_0202ed30(s32 a0) {
    NNS_SndPlayerStopSeq(&data_02100bac, a0);
    data_020afab4 = 0x3e7;
}

void func_0202ed18(void) {
    func_020747d8(data_02100ba8);
}

void func_0202ec14(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    u8 *v5;

    if (a0 >= 0x7e) {
        return;
    }
    if (a0 < 0) {
        return;
    }
    func_0202ed18();
    v1 = NNS_SndPlayerCountPlayingSeqByPlayerNo(0xa);
    if (v1 >= 0xe) {
        return;
    }
    v2 = 0;
    if (data_02100bb4[0] != 0) {
        do {
            v3 = data_02100bb4[v2];
            if (a0 == v3) {
                return;
            }
            v2++;
        } while (data_02100bb4[v2] != 0);
    }
    data_02100bb4[v2] = a0;
    v5 = &data_020afad8[0].mUnk_01 + a0 * sizeof(struct Unk020afad8);
    v4 = *v5;
    if (v4 == 0) {
        NNS_SndArcPlayerStartSeqArc(&data_02100ba4, v4, data_020afad8[a0].mUnk_03);
    } else {
        NNS_SndArcLoadGroup(data_020afad8[a0].mUnk_00, data_02100ba8);
        NNS_SndArcPlayerStartSeqArc(&data_02100ba4, *v5, data_020afad8[a0].mUnk_03);
    }
    NNS_SndPlayerSetChannelPriority(&data_02100ba4, data_020afad8[a0].mUnk_04);
}
