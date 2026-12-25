#include "main/code_0202dfd8.h"
#include "code_02002d9c.h"
#include "code_0200c800.h"
#include "code_020730b0.h"
#include "code_020730bc.h"
#include "code_02073a40.h"
#include "code_02073a90.h"
#include "code_02073aac.h"
#include "code_02073af0.h"
#include "code_02074714.h"
#include "code_0207625c.h"
#include "code_02076f08.h"
#include "code_02076fc8.h"
#include "code_02077104.h"
#include "code_0207795c.h"
#include "code_020781c0.h"
#include "code_02078f20.h"
#include "heap_list_common_head.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "main/code_0207a3a8.h"

void func_0202ebc4(s32 a0) {
    if (a0 < 0) {
        NNS_SndPlayerStopSeqAll(0xf);
        return;
    }
    func_02073af0(data_020afad9[a0].mUnk_00, data_020afadb[a0].mUnk_00, 0xf);
}

struct Unk0202e6ac *func_0202eb84(void) {
    struct Unk0202e6ac *v1;

    v1 = data_02100bb0;
    if (v1 == 0) {
        return v1;
    }
    NNS_SndMain();
    return func_020537c4(data_02100bb4, 0, 0x50);
}

void func_0202eb78(s32 a0) {
    func_020730b0(a0);
}

void func_0202eb60(s32 a0) {
    NNS_SndPlayerSetVolume((NNSSndSeqPlayer **) data_02100bac, a0);
}

void func_0202eb48(s32 a0) {
    func_02073a9c((s32 *) data_02100bac, a0);
}

void func_0202eb34(void) {
    func_020792e8((struct Unk0202e848 *) data_02100b0c);
}

void func_0202eb28(void) {
    func_02079268();
}

void func_0202eb14(void) {
    func_020792e8((struct Unk0202e848 *) data_02100a74);
}

void func_0202eb00(void) {
    func_020792e8((struct Unk0202e848 *) data_021009dc);
}

void func_0202eae0(void) {
    func_02079268();
    func_0207795c(data_021008e8);
}

void func_0202eac0(void) {
    func_02079268();
    func_0207795c(data_021008cc);
}

void func_0202eaa8(void *a0, s32 a1) {
    func_02077e54(a0, 0, 0x80, a1);
}

// non-matching: size: 8 bytes smaller (0x6c vs 0x74); 15 words differ (first +0x4)
s32 func_0202ea34(struct Unk0202ea34 *a0, struct Unk0202ea34B *a1, struct Unk0202ea34C *a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = (a0->mUnk_02 & 0x3f & 0xff) << 2 & 0xff;
    v2 = a1->mUnk_14 - a2->mUnk_04;
    v3 = a1->mUnk_10 - a2->mUnk_00;
    v4 = v2 - (v1 << 0xc);
    v5 = v3 - (v1 << 0xc);
    v6 = v3 + (v1 << 0xc);
    if (v2 + (v1 << 0xc) > 0 && v4 < a2->mUnk_0c && v6 > 0 && v5 < a2->mUnk_08) {
        return 1;
    }
    return 0;
}

// non-matching: regs, sched: 18 words differ (first +0x4)
s32 func_0202e9ac(struct Unk0202e9ac *a0, struct Unk0202e9acB *a1, struct Unk0202e9acC *a2) {
    struct Unk0202e9acD *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = &a0->mUnk_08;
    v2 = a1->mUnk_10 - a2->mUnk_00;
    v3 = a1->mUnk_14 - a2->mUnk_04;
    v4 = a0->mUnk_08.mUnk_00;
    v5 = v3 + (v1->mUnk_02 << 0xc);
    v6 = v2 + (v1->mUnk_04 << 0xc);
    v7 = v2 + (v4 << 0xc);
    v8 = v3 + (v1->mUnk_06 << 0xc);
    if (v4 == -0x8000) {
        return 1;
    }
    if (v5 > 0 && v8 < a2->mUnk_0c && v7 > 0 && v6 < a2->mUnk_08) {
        return 1;
    }
    return 0;
}

void func_0202e944(struct Unk0202e848 *a0, struct Unk0202e848B *a1) {
    func_020793b4(a1);
    a1->mUnk_00.mUnk_00 = 0;
    a1->mUnk_00.mUnk_04 = 0;
    a1->mUnk_08 = 0x100000;
    a1->mUnk_0c = 0xc0000;
    a1->mUnk_28 = 0;
    a1->mUnk_2c = 0;
    a1->mUnk_34 = func_0202ea34;
    a1->mUnk_14 = 0;
    func_02079424(a0);
    func_02079414(a0, a1);
}

// non-matching: size: 28 bytes smaller (0xe0 vs 0xfc); 24 words differ (first +0x4)
void func_0202e848(void *a0, struct Unk0202e848B *a1, struct Unk0202e848B *a2) {
    struct Unk0202e848W *v1;
    s32 v2;
    struct Unk0202e848W b0;

    func_020793b4(a1);
    func_020793b4(a2);
    v1 = &b0;
    v1->mUnk_00 = 0;
    v1->mUnk_04 = 0;
    v2 = b0.mUnk_04;
    a1->mUnk_00.mUnk_00 = b0.mUnk_00;
    a1->mUnk_00.mUnk_04 = v2;
    a1->mUnk_08 = 0x100000;
    a1->mUnk_0c = 0xc0000;
    a1->mUnk_28 = (s32(*)()) func_0202e828;
    a1->mUnk_2c = (s32(*)()) func_0202e7f0;
    a1->mUnk_34 = func_0202e9ac;
    a1->mUnk_14 = 1;
    a2->mUnk_00 = data_020819c0.mUnk_00;
    a2->mUnk_08 = 0x100000;
    a2->mUnk_0c = 0xc0000;
    a2->mUnk_28 = (s32(*)()) func_0202e808;
    a2->mUnk_2c = (s32(*)()) func_0202e7d8;
    a2->mUnk_34 = func_0202e9ac;
    a2->mUnk_34 = 0;
    a2->mUnk_14 = 2;
    func_02079424(a0);
    func_02079414(a0, a1);
    func_02079424((struct Unk0202e848 *) data_021009dc);
    func_02079414((struct Unk0202e848 *) data_021009dc, a2);
}

void func_0202e828(s32 a0, s32 a1) {
    func_02077d70(data_021008e8, a0, a1);
}

void func_0202e808(s32 a0, s32 a1) {
    func_02077d70(data_021008cc, a0, a1);
}

void func_0202e7f0(struct Unk02077c9cY *a0) {
    func_02077c9c((struct Unk02077c9cZ *) data_021008e8, a0);
}

void func_0202e7d8(struct Unk02077c9cY *a0) {
    func_02077c9c((struct Unk02077c9cZ *) data_021008cc, a0);
}

void func_0202e770(void) {
    func_02077fbc();
    func_0202eaa8(data_021008e8, 0);
    func_0202eaa8(data_021008cc, 1);
    func_0202e944((struct Unk0202e848 *) data_02100b0c, &data_02100994);
    func_0202e848(data_02100a74, &data_02100904, &data_0210094c);
    func_0207713c();
}

void *func_0202e6ec(s32 *a0) {
    void *v1;

    v1 = (void *) (*a0);
    if (v1 == 0) {
        return v1;
    }
    func_0202e680(v1);
    *a0 = 0;
    return 0;
}

void *func_0202e6ac(s32 a0, s32 a1, s32 a2) {
    void *v1;

    v1 = NNS_FndAllocFromExpHeapEx((NNSFndHeapHandle) data_021008c8, a0, a2);
    func_020537c4(v1, a1, a0);
    return v1;
}

void func_0202e680(void *a0) {
    if (a0 == 0) {
        return;
    }
    NNS_FndFreeToExpHeap((NNSFndHeapHandle) data_021008c8, a0);
}

struct Unk0206eaec *func_0202e5e0(struct Unk020d34c4 *a0) {
    struct Unk0206eaec *v1;
    struct Unk0206eaec *v2;

    if (a0->mUnk_04 != 0) {
        func_0202cc9c((s32 *) (&a0->mUnk_04));
    }
    if (a0->mUnk_00 != 0) {
        func_0202cc9c((s32 *) a0);
    }
    if (a0->mUnk_08 != 0) {
        func_0202cc9c(&a0->mUnk_08);
    }
    if (a0->mUnk_0c != 0) {
        func_0202cc9c((s32 *) (&a0->mUnk_0c));
    }
    if (a0->mUnk_10 != 0) {
        func_0202cc9c((s32 *) (&a0->mUnk_10));
    }
    v1 = a0->mUnk_64;
    if (v1) {
        func_0206eaec(v1);
        a0->mUnk_64 = 0;
    }
    v2 = a0->mUnk_60;
    if (!v2) {
        return v2;
    }
    func_0206eaec(v2);
    a0->mUnk_60 = 0;
    return 0;
}

// non-matching: frame, regs, order: 21 words differ (first +0x8)
void func_0202e4c4(void *a0, void *a1) {
    u8 *v1;
    struct Unk0206eaec *v2;
    u8 *v3;
    struct Unk0206eaec *v4;
    u8 *v5;
    struct Unk0206eaec *v6;
    u8 b16[20];
    u8 b36[4];
    u8 b40[4];
    u8 b44[76];

    func_020537c4((void *) ((s32) b16), 0, 0x68);
    v1 = (u8 *) (*(s32 *) ((u8 *) a0 + 0xc));
    if (v1 != 0) {
        v2 = (struct Unk0206eaec *) func_0202e080(v1, (void *) ((s32) b36), 0);
        *(s32 *) ((u8 *) b16 + 8) = (s32) v2;
        if (v2 == 0) {
            return;
        }
    }
    v3 = (u8 *) (*(s32 *) ((u8 *) a0 + 4));
    if (v3 != 0) {
        v4 = func_0202e048(v3, (s32 *) ((s32) b44), 0);
        *(s32 *) ((u8 *) b16 + 4) = (s32) v4;
        if (v4 == 0) {
            return;
        }
    }
    v5 = (u8 *) (*(s32 *) ((u8 *) a0 + 8));
    if (v5 != 0) {
        v6 = func_0202dfd8(v5, (void *) ((s32) b40), 1);
        *(s32 *) ((u8 *) b16) = (s32) v6;
        if (v6 == 0) {
            return;
        }
    }
    func_0207a9cc(*(s32 *) ((u8 *) a0), (struct Unk0207a9cc *) (*(s32 *) ((u8 *) b36)),
                  (struct Unk0207ae64 *) (*(s32 *) ((u8 *) b44)), (s32 *) (*(s32 *) ((u8 *) b40)), 0, 0,
                  *(s32 *) ((u8 *) a0 + 0x14), *(s32 *) ((u8 *) a0 + 0x18));
    if (*(s32 *) ((u8 *) a0 + 0x10) == 0 || a1 == 0) {
        func_0202e5e0((struct Unk020d34c4 *) ((s32) b16));
        return;
    }
    if (*(s32 *) ((u8 *) b16) != 0) {
        func_0202cc9c((s32 *) ((s32) b16));
    }
    func_020537dc(a1, (void *) ((s32) b16), 0x68);
}

// non-matching: frame, regs, order: 34 words differ (first +0x0)
void func_0202e404(s32 a0, s32 a1, s32 a2, s32 a3, void *a4) {
    void *v1;
    s32 v2;
    void *v3;
    s32 v4;
    struct Unk0202e404Z *b24;

    v1 = func_0202dfd8(a4, &b24, 1);
    v2 = a3 << 5;
    v3 = (void *) (b24->mUnk_0c + (a2 << 5));
    v4 = a2 << 5;
    DC_FlushRange(v3, v2);
    if (a1 == 1) {
        if (a0 == 0) {
            GX_LoadBGPltt(v3, v4, v2);
        } else {
            GX_LoadOBJPltt(v3, v4, v2);
        }
    } else if (a0 == 0) {
        GXS_LoadBGPltt(v3, v4, v2);
    } else {
        GXS_LoadOBJPltt(v3, v4, v2);
    }
    func_0202cd08(v1);
}

// non-matching: frame, regs, order: 11 words differ (first +0x0)
void func_0202e38c(s32 a0) {
    void *v1;
    s32 v2;
    struct Unk0202e38cZ *b24;

    v1 = func_0202dfd8(data_020afa94, &b24, 1);
    v2 = b24->mUnk_0c;
    DC_FlushRange((void *) (v2 + 0x1a0), 0x60);
    if ((a0 & 1) != 0) {
        GX_LoadOBJPltt((void *) (v2 + 0x1a0), 0x1a0, 0x60);
    }
    if ((a0 & 2) != 0) {
        GXS_LoadOBJPltt((void *) (v2 + 0x1a0), 0x1a0, 0x60);
    }
    func_0202cd08(v1);
}

void func_0202e0b8(struct Unk020226d0 *a0, struct Unk020d34c4 *a1) {
    u8 *v1;
    struct Unk020780bc *v2;
    s32 v3;
    struct Unk020780bc *v4;
    u8 *v5;
    struct Unk020781c0 *v6;
    struct Unk020781c0 *v7;
    s32 v8;
    u8 *v9;
    struct Unk020781c0 *v10;
    struct Unk020781c0 *v11;
    u8 *v12;
    u8 *v13;

    a1->mUnk_64 = 0;
    a1->mUnk_60 = 0;
    func_020788b0(&a1->mUnk_28);
    func_02078868((s32) (&a1->mUnk_4c));
    v1 = a0->mUnk_00.mUnk_14;
    if (v1 != 0) {
        a1->mUnk_00 = func_0202dfd8(v1, &a1->mUnk_18, 1);
        v2 = a1->mUnk_18;
        DC_FlushRange(v2->mUnk_0c, v2->mUnk_08);
        v3 = a0->mUnk_00.mUnk_00;
        if (v3 == 0) {
            a1->mUnk_64 = func_0206ebf8(1, (NNS_FndGetSizeForMBlockExpHeap(a1->mUnk_00) + 0x3ff) & ~0x3ff);
            func_020780bc(a1->mUnk_18, a1->mUnk_64->mUnk_08, a0->mUnk_00.mUnk_00, &a1->mUnk_4c);
        } else if (v3 == 2) {
            v4 = a1->mUnk_18;
            GXS_LoadOBJPltt(v4->mUnk_0c, 0, v4->mUnk_08 - 0x60);
        } else {
            func_020780bc(a1->mUnk_18, a0->mUnk_00.mUnk_20, v3, &a1->mUnk_4c);
        }
        func_0202cc9c((s32 *) a1);
    }
    v5 = a0->mUnk_00.mUnk_04;
    if (v5 != 0) {
        a1->mUnk_04 = func_0202e010(v5, &a1->mUnk_1c, 1);
        v6 = a1->mUnk_1c;
        DC_FlushRange(v6->mUnk_14, v6->mUnk_10);
        v7 = a1->mUnk_1c;
        if (v7->mUnk_08 == 0) {
            func_020783ac(v7, a0->mUnk_00.mUnk_1c, a0->mUnk_00.mUnk_00, &a1->mUnk_28);
        } else {
            v8 = NNS_FndGetSizeForMBlockExpHeap(a1->mUnk_04);
            if (a0->mUnk_00.mUnk_00 == 1) {
                a1->mUnk_60 = func_0206ebf8(2, (v8 + 0x3ff) & ~0x3ff);
            } else {
                a1->mUnk_60 = func_0206ebf8(3, (v8 + 0x3ff) & ~0x3ff);
            }
            func_020785f0(a1->mUnk_1c, a1->mUnk_60->mUnk_08, a0->mUnk_00.mUnk_00, &a1->mUnk_28);
        }
        func_0202cc9c((s32 *) (&a1->mUnk_04));
        if (func_02053788(a0->mUnk_00.mUnk_04, data_020afa88)) {
            data_021008bc[a0->mUnk_00.mUnk_00] = a1;
        }
    }
    v9 = a0->mUnk_00.mUnk_08;
    if (v9 != 0) {
        a1->mUnk_04 = func_0202e010(v9, &a1->mUnk_1c, 1);
        v10 = a1->mUnk_1c;
        DC_FlushRange(v10->mUnk_14, v10->mUnk_10);
        v11 = a1->mUnk_1c;
        if (((v11->mUnk_0c >> 8) & 1) != 0) {
            func_020781c0(v11, a0->mUnk_00.mUnk_1c, a0->mUnk_00.mUnk_00, &a1->mUnk_28);
        } else {
            if (v11->mUnk_08 == 0) {
                func_020783ac(v11, a0->mUnk_00.mUnk_1c, a0->mUnk_00.mUnk_00, &a1->mUnk_28);
            } else {
                a1->mUnk_60 = func_0206ebf8(0, (NNS_FndGetSizeForMBlockExpHeap(a1->mUnk_04) + 0x3ff) & ~0x3ff);
                func_020785f0(a1->mUnk_1c, a1->mUnk_60->mUnk_08, a0->mUnk_00.mUnk_00, &a1->mUnk_28);
            }
            func_0202cc9c((s32 *) (&a1->mUnk_04));
        }
    }
    v12 = a0->mUnk_00.mUnk_0c;
    if (v12 != 0) {
        a1->mUnk_0c = func_0202dfa0(v12, a1->mUnk_20, 0);
    }
    v13 = a0->mUnk_00.mUnk_10;
    if (v13 == 0) {
        return;
    }
    a1->mUnk_10 = func_0202df68(v13, a1->mUnk_24, 0);
}

NNSG2dBinaryFileHeader *func_0202e080(u8 *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    NNS_G2dGetUnpackedScreenData(v1, a1);
    return v1;
}

void *func_0202e048(u8 *a0, s32 *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076f18(v1, a1);
    return v1;
}

NNSFndList *func_0202e010(u8 *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076f78(v1, a1);
    return (NNSFndList *) v1;
}

void *func_0202dfd8(u8 *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    GetUnpackedPaletteData(v1, a1);
    return v1;
}
