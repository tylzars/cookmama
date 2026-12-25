#include "main/code_0202ec14.h"
#include "arena_cache_init_2.h"
#include "code_02000f28.h"
#include "code_02000f2c.h"
#include "code_020010ac.h"
#include "code_02003834.h"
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
#include "sound_heap_allocation_and_levels.h"
#include "sound_player_control.h"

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
    v2 = func_0202f564((s32(*)()) func_0202f7f8, 0xff02);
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
    return &data_0210adb0;
}

u16 *func_0202f7e0(void) {
    return &data_0210adb0;
}

void func_0202f7c4(void) {
    ((struct Unk0202f7c4Z *) func_0202f7e0())->mUnk_04 = 0x218;
}

s32 func_0202f770(void) {
    struct Unk0202f770Z *v1;
    s32 v2;

    v1 = (struct Unk0202f770Z *) func_0202f7e0();
    v2 = GetCRC16(0, v1->mUnk_02, func_0202f768() - 2);
    if (((struct Unk0202f770Z *) func_0202f7e0())->mUnk_04 == 0x218) {
        return v2 == ((struct Unk0202f770Z *) func_0202f7e0())->mUnk_00;
    }
    return 0;
}

s32 func_0202f768(void) {
    return 0x108;
}

void func_0202f74c(u16 *a0, u8 *a1) {
    func_020537dc(a1, a0, 0x108);
}

// non-matching: size: 4 bytes smaller (0x60 vs 0x64); 9 words differ (first +0x20)
s32 func_0202f6e8(void) {
    s32 v1;

    v1 = 0;
    if (func_020537d0(&data_0210adb0, data_0210aca0, 0x108) != 0) {
        data_0210adb0 = GetCRC16(v1, &data_0210adb0, 0x106);
        v1 = func_0202f144();
        func_0202f74c(&data_0210adb0, data_0210aca0);
    }
    return v1;
}

s32 func_0202f6d0(void) {
    return (data_0210ac9c - 1) & 0xff;
}

// non-matching: size, frame: 20 bytes larger (0xac vs 0x98); 32 words differ (first +0x0)
s32 func_0202f638(void) {
    s32 v1;
    u32 v2;
    s32 v3;

    v1 = (s32) data_0210109c;
    v2 = 0;
    do {
        *(s32 *) ((u8 *) data_02100c9c + (v2 << 2)) = v1;
        v2++;
        v1 += 0x9c;
    } while (v2 < 0x100);
    v3 = *(s32 *) ((u8 *) &data_020afd50) + 8;
    *(s32 *) ((u8 *) data_02100c9c) = 0;
    *(s32 *) ((u8 *) data_0210109c) = (s32) func_0202f358;
    *(u16 *) ((u8 *) data_0210109c + 0x18) = 0;
    *(s32 *) ((u8 *) data_0210109c + 4) = 0;
    *(s32 *) ((u8 *) data_0210109c + 8) = (s32) data_02101138;
    *(s32 *) ((u8 *) data_02100c9c + 4) = 0;
    *(s32 *) ((u8 *) &data_020afd50) = v3;
    *(s32 *) ((u8 *) data_0210109c + 0x9c) = (s32) func_0202f358;
    *(u16 *) ((u8 *) data_0210109c + 0xb4) = 0xffff;
    *(s32 *) ((u8 *) data_0210109c + 0xa0) = (s32) data_0210109c;
    *(s32 *) ((u8 *) data_0210109c + 0xa4) = 0;
    *(s32 *) ((u8 *) &data_02100c98) = (s32) data_0210109c;
    return (s32) &data_02100c98;
}

// non-matching: size: 4 bytes larger (0xd8 vs 0xd4); 17 words differ (first +0x60)
struct Unk0202f35c *func_0202f564(s32 (*a0)(), u32 a1) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    if (*(struct Unk020afd50B **) ((u8 *) &data_020afd50) == &data_02101098) {
        func_02006440();
    }
    *(s32 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50))) = (s32) a0;
    *(u16 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) + 0x18) = a1;
    *(s32 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) + 0xc) = 0;
    while ((u32) * (u16 *) ((u8 *) v1 + 0x18) <= a1) {
        v1 = *(struct Unk0202f35c **) ((u8 *) v1 + 8);
    }
    *(struct Unk0202f35c **) ((u8 *) *(
                                  struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) +
                              8) = v1;
    *(struct Unk0202f35c **) ((u8 *) *(
                                  struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) +
                              4) = *(struct Unk0202f35c **) ((u8 *) v1 + 4);
    *(struct Unk0202f35c **) ((u8 *) *(struct Unk0202f35c **) ((u8 *) v1 + 4) + 8) =
        *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50));
    *(struct Unk0202f35c **) ((u8 *) v1 + 4) =
        *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50));
    *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) = 0;
    (*(struct Unk020afd50B **) ((u8 *) &data_020afd50))++;
    return *(struct Unk0202f35c **) ((u8 *) v1 + 4);
}

// non-matching: size: 4 bytes larger (0xe0 vs 0xdc); 17 words differ (first +0x64)
struct Unk0202f35c *func_0202f488(void (*a0)(), u32 a1, struct Unk020e8fdcB *a2) {
    struct Unk0202f35c *v1;

    v1 = func_0202f35c();
    if (*(struct Unk020afd50B **) ((u8 *) &data_020afd50) == &data_02101098) {
        func_02006440();
    }
    *(s32 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50))) = (s32) a0;
    *(u16 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) + 0x18) = a1;
    *(s32 *) ((u8 *) *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) + 0xc) =
        (s32) a2;
    while ((u32) * (u16 *) ((u8 *) v1 + 0x18) <= a1) {
        v1 = *(struct Unk0202f35c **) ((u8 *) v1 + 8);
    }
    *(struct Unk0202f35c **) ((u8 *) *(
                                  struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) +
                              8) = v1;
    *(struct Unk0202f35c **) ((u8 *) *(
                                  struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) +
                              4) = *(struct Unk0202f35c **) ((u8 *) v1 + 4);
    *(struct Unk0202f35c **) ((u8 *) *(struct Unk0202f35c **) ((u8 *) v1 + 4) + 8) =
        *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50));
    *(struct Unk0202f35c **) ((u8 *) v1 + 4) =
        *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50));
    *(struct Unk0202f35c **) ((u8 *) *(struct Unk020afd50B **) ((u8 *) &data_020afd50)) = 0;
    (*(struct Unk020afd50B **) ((u8 *) &data_020afd50))++;
    return *(struct Unk0202f35c **) ((u8 *) v1 + 4);
}

void func_0202f430(void) {
    struct Unk0202f430Z *v1;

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

// non-matching: regs, order: 3 words differ (first +0x64)
void func_0202f3a8(void) {
    struct Unk0202f35c *v1;
    struct Unk0202f35c *v2;
    s32 (*v3)();
    struct Unk020afd50B *v4;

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
            v4 = data_020afd50 - 1;
            data_020afd50 = v4;
            v4->mUnk_00 = v1;
        }
        v1 = v2;
    } while (v2->mUnk_08);
}

// non-matching: size: 16 bytes larger (0x40 vs 0x30); 10 words differ (first +0x10)
void func_0202f378(void) {
    struct Unk0202f35c *v1;

    for (v1 = ((struct Unk0202f35c *) func_0202f35c())->mUnk_08; v1->mUnk_08; v1 = v1->mUnk_08) {
        v1->mUnk_10 = 1;
    }
}

void *func_0202f368(void) {
    return data_02100c98;
}

void *func_0202f35c(void) {
    return data_0210109c;
}

void func_0202f358(void) {}

// non-matching: size: 12 bytes larger (0x48 vs 0x3c); 11 words differ (first +0xc)
void func_0202f318(s32 a0) {
    struct Unk0202f35c *v1;
    u16 v2;
    u32 v3;

    v1 = func_0202f35c();
    v2 = a0;
    while (v1->mUnk_08) {
        v3 = v1->mUnk_18;
        if (v3 >= 0x10 && v3 <= 0x3f) {
            v1->mUnk_1a = v2;
        }
        v1 = v1->mUnk_08;
    }
}

void func_0202f224(s32 a0) {
    func_0202f564((s32(*)()) func_0202eb14, 0x50);
    func_0202f564((s32(*)()) func_0202ba04, 0x51);
    func_0202f564((s32(*)()) func_0202eae0, 0x52);
    func_0202f564((s32(*)()) func_0202eb00, 0x5a);
    func_0202f564((s32(*)()) func_0202b9b0, 0x5b);
    func_0202f564((s32(*)()) func_0202eac0, 0x5c);
    func_0202f564((s32(*)()) func_0202eb34, 0x60);
    func_0202f564((s32(*)()) func_0202b95c, 0x61);
    func_0202f564((s32(*)()) func_0202eb28, 0x62);
    func_0202f564((s32(*)()) func_0202b910, 0x70);
    func_0202f564((s32(*)()) func_0202c890, 0x70);
    if (a0 == 0) {
        return;
    }
    if (func_020197fc()->mUnk_1a != 1) {
        return;
    }
    func_0202f564((s32(*)()) func_020225ac, 0x40);
    func_0202f564((s32(*)()) func_0201e490, 0x40);
}

void func_0202f208(void) {
    (*(struct Unk0202f208Z *) &OSi_IrqThreadQueue).mUnk_3ff8 =
        (*(struct Unk0202f208Z *) &OSi_IrqThreadQueue).mUnk_3ff8 | 1;
}

void func_0202f1c8(s32 a0) {
    data_02100c94 = OS_GetLockID();
    func_0200c704(data_02100c94);
    func_0200cc94(0x901);
    func_0200c6f4(data_02100c94);
}

s32 func_0202f144(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    func_0200c704(data_02100c94);
    v2 = func_0202f768();
    func_0200cddc(func_0202f7ec(), 0, v2, 0, 0, 1, 8, 0xa, 2);
    func_0200cc88();
    if (CARD_GetResultCode() != 0) {
        v1 = 1;
    }
    func_0200c6f4(data_02100c94);
    return v1;
}

s32 func_0202f0c4(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    func_0200c704(data_02100c94);
    v2 = func_0202f768();
    if (func_0200cddc(0, func_0202f7ec(), v2, 0, 0, 0, 6, 1, 0) == 0) {
        CARD_GetResultCode();
        v1 = 1;
    }
    func_0200c6f4(data_02100c94);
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
    func_020010ac();
    OS_InitTick();
    CARD_Init();
    GX_DispOff();
    v1 = *(volatile s32 *) 0x4001000 & ~0x10000;
    *(volatile s32 *) 0x4001000 = v1;
    return v1;
}

void func_0202ef24(void) {
    struct Unk0202e6ac *v1;
    struct Unk02100ba8B *v2;
    u8 *v3;

    data_020afab4 = 0x3e7;
    NNS_SndInit();
    v1 = func_0202e6ac(0xc0000, 0, -0x10);
    data_02100bb0 = v1;
    v2 = (struct Unk02100ba8B *) NNS_SndHeapCreate(v1, 0xc0000);
    v3 = data_020afab8;
    data_02100ba8 = v2;
    func_0207468c(&data_02100c04, v3, v2, 0);
    NNS_SndArcPlayerSetup((NNSSndHeap *) data_02100ba8);
    if (((struct Unk02074254 *) func_02074254(0xa))) {
        NNS_SndPlayerSetPlayableSeqCount(0xa, 0x10);
        func_02074254(0xa);
    }
    NNS_SndArcLoadGroup(9, (NNSSndHeap *) data_02100ba8);
    NNS_SndHeapSaveState((NNSSndHeap *) data_02100ba8);
    func_02073a90((s32 *) data_02100bac);
    func_02073a90((s32 *) data_02100ba4);
}

void func_0202ee70(void) {
    struct Unk0202e6ac *v1;
    struct Unk02100ba8B *v2;
    u8 *v3;

    data_020afab4 = 0x3e7;
    v1 = func_0202e6ac(0x20000, 0, -0x10);
    data_02100bb0 = v1;
    v2 = (struct Unk02100ba8B *) NNS_SndHeapCreate(v1, 0x20000);
    v3 = data_020afab8;
    data_02100ba8 = v2;
    func_0207468c(&data_02100c04, v3, v2, 0);
    NNS_SndArcPlayerSetup((NNSSndHeap *) data_02100ba8);
    NNS_SndArcLoadGroup(9, (NNSSndHeap *) data_02100ba8);
    NNS_SndHeapSaveState((NNSSndHeap *) data_02100ba8);
    func_02073a90((s32 *) data_02100bac);
    func_02073a90((s32 *) data_02100ba4);
}

void func_0202ee28(void) {
    NNS_SndHandleReleaseSeq((NNSSndSeqPlayer **) data_02100bac);
    NNS_SndHandleReleaseSeq((NNSSndSeqPlayer **) data_02100ba4);
    NNS_SndHeapDestroy((NNSSndHeap *) data_02100ba8);
    func_0202e680(data_02100bb0);
}

void func_0202edb0(u32 a0) {
    if (data_020afab4 == a0) {
        return;
    }
    if (a0 >= 9) {
        return;
    }
    NNS_SndHeapLoadState((NNSSndHeap *) data_02100ba8, 1);
    func_020756c4(a0, data_02100ba8);
    NNS_SndArcPlayerStartSeq((NNSSndSeqPlayer **) data_02100bac, a0);
    func_02073a10((NNSSndSeqPlayer **) ((struct Unk021140a4 **) data_02100bac), 0x7f);
    func_0202ed98(0x100);
    data_020afab4 = a0;
}

void func_0202ed98(s32 a0) {
    func_020739e0((struct Unk020739e0B **) data_02100bac, a0);
}

u16 *func_0202ed64(void) {
    func_02073b60((struct Unk021140a4 **) data_02100bac, 0x1e);
    data_020afab4 = 0x3e7;
    return &data_020afab4;
}

void func_0202ed30(s32 a0) {
    func_02073b60((struct Unk021140a4 **) data_02100bac, a0);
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
    struct Unk020afad9 *v5;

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
    v4 = data_020afad9[a0].mUnk_00;
    v5 = &data_020afad9[a0];
    if (v4 == 0) {
        NNS_SndArcPlayerStartSeqArc((NNSSndSeqPlayer **) data_02100ba4, v4, data_020afadb[a0].mUnk_00);
    } else {
        NNS_SndArcLoadGroup(data_020afad8[a0].mUnk_00, (NNSSndHeap *) data_02100ba8);
        NNS_SndArcPlayerStartSeqArc((NNSSndSeqPlayer **) data_02100ba4, v5->mUnk_00, data_020afadb[a0].mUnk_00);
    }
    func_02073a10((NNSSndSeqPlayer **) ((struct Unk021140a4 **) data_02100ba4), data_020afadc[a0].mUnk_00);
}
