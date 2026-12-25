#include "code_02078b2c.h"
#include "cell_data_unpack.h"
#include "code_020066a0.h"
#include "code_0200c800.h"
#include "code_02079b5c.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207aba8.h"
#include "main/code_0207b7cc.h"
#include "registers.h"
#include "code_02000d1c.h"
#include "fixed_arctangent.h"

s32 data_02116554[32];

struct Unk0207bd88T data_020c2b18[1] = {{0x1000, 0, 0, 0x1000, 0, 0}};
s32 data_020c2b14 = -1;
u16 data_020c2b10 = 0xfffe;
s32 data_02116550;
s32 data_02116548;
u16 data_02116544;
struct Unk021165d4 data_021165d4[32];

struct Unk021170d4 data_021170d4;

static inline BOOL func_02079674_inline(s32 a0) {
    return (BOOL) (a0 != -1);
}

static inline BOOL func_02079674_inline2(void) {
    return (BOOL) (data_02116548 == 0 && data_020c2b10 != 0xfffe);
}

static inline struct Unk0207bd88T *func_02079674_inline3(void) {
    if (data_02116548 != 0) {
        data_020c2b18[0].mUnk_10 = data_021166d4[data_02116550].mUnk_10;
        data_020c2b18[0].mUnk_14 = data_021166d4[data_02116550].mUnk_14;
        return data_020c2b18;
    }
    return &data_021166d4[data_02116550];
}

static inline struct Unk02116cd4 *func_02079674_inline4(void) {
    func_0207a000();
    return &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
}

static inline struct Unk02116cd4 *func_02079674_inline5(void) {
    struct Unk02116cd4 *v1;

    v1 = NULL;
    if (func_02079674_inline2()) {
        if (data_021170d4.mUnk_404 != 0) {
            v1 = data_021170d4.mUnk_04[data_021170d4.mUnk_00];
            if (v1 == NULL) {
                v1 = func_02079674_inline4();
                data_021170d4.mUnk_04[data_021170d4.mUnk_00] = v1;
            }
        } else {
            v1 = func_02079674_inline4();
        }
    }
    return v1;
}

static inline void func_02079674_inline6(void *a0) {
    if (func_02079674_inline(data_020c2b14)) {
        DrawCellWithTransfer(a0, data_020c2b14);
    } else {
        DrawCell(a0);
    }
}

static inline void func_02079674_inline7(void *a0) {
    struct Unk02116cd4 *v1;

    v1 = func_02079674_inline5();
    SetRendererAffine(func_02079674_inline3(), v1);
    func_02079674_inline6(a0);
}

static inline void func_02079674_inline8(struct Unk0202e848 *a0, void *a1) {
    SetRendererDepth(a0, data_02116554[data_02116550]);
    SetRendererMtx(func_02079674_inline3());
    func_02079674_inline6(a1);
}

void func_02079674(void *a0) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    struct Unk0202e848 *v3;

    v1 = data_0211654c;
    v2 = v1->mUnk_70;
    if ((v1->mUnk_7c & 2) != 0) {
        if (v2->mUnk_14 != 0) {
            func_02079674_inline7(a0);
        } else {
            func_02079674_inline8(v1, a0);
        }
        return;
    }
    for (; v2 != NULL; v2 = v2->mUnk_30) {
        if (v2->mUnk_10 != 0) {
            if (v2->mUnk_14 != 0) {
                v3 = data_0211654c;
                v3->mUnk_74 = v2;
                SetRendererSurface(v3, v2);
                SetRendererOamCallbacks(v3, v2->mUnk_28, v2->mUnk_2c);
                BeginCellRender(v3);
                func_02079674_inline7(a0);
                data_0211654c->mUnk_74 = NULL;
                EndCellRender();
            } else {
                v3 = data_0211654c;
                v3->mUnk_74 = v2;
                SetRendererSurface(v3, v2);
                BeginCellRender(v3);
                func_02079674_inline8(v1, a0);
                data_0211654c->mUnk_74 = NULL;
                EndCellRender();
            }
        }
    }
}

static inline void func_020794fc_inline(void *a0, s32 a1) {
    if (func_02079674_inline(a1)) {
        data_020c2b14 = a1;
        func_02079674(a0);
        data_020c2b14 = -1;
    } else {
        func_02079674(a0);
    }
}

void func_020794fc(struct Unk0207754c *a0) {
    void *v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_2c;
    if (a0->mUnk_38.mUnk_12 == 0) {
        func_020794fc_inline(v1, a0->mUnk_34);
        return;
    }
    func_02078f20();
    if ((a0->mUnk_38.mUnk_12 & 8) != 0) {
        v2 = a0->mUnk_38.mUnk_0e;
        v3 = a0->mUnk_38.mUnk_0c;
        if (IsRendererFlipH(data_0211654c) != 0) {
            v3 = -v3;
        }
        if (IsRendererFlipV(data_0211654c) != 0) {
            v2 = -v2;
        }
        func_02078dc8(v3 << 0xc, v2 << 0xc, 0);
    }
    if ((a0->mUnk_38.mUnk_12 & 4) != 0) {
        func_02078b4c(FX_SinIdx(a0->mUnk_38.mUnk_10), FX_CosIdx(a0->mUnk_38.mUnk_10));
    }
    if ((a0->mUnk_38.mUnk_12 & 2) != 0) {
        func_02078c70(a0->mUnk_38.mUnk_04, a0->mUnk_38.mUnk_08, 0x1000);
    }
    func_020794fc_inline(v1, a0->mUnk_34);
    func_02078ed0(1);
}

void func_02079424(struct Unk0202e848 *a0) {
    s32 v1;
    struct Unk02116cd4 *v2;

    InitCellRenderer(a0);
    v1 = 0;
    a0->mUnk_70 = (struct Unk0202e848B *) v1;
    a0->mUnk_74 = (struct Unk0202e848B *) v1;
    a0->mUnk_78 = (u16 *) v1;
    a0->mUnk_7c = v1;
    a0->mUnk_80 = v1;
    a0->mUnk_84 = v1;
    a0->mUnk_88 = v1;
    a0->mUnk_8a = v1;
    a0->mUnk_8c = v1;
    a0->mUnk_90 = v1;
    a0->mUnk_94 = v1;
    v2 = data_02116cd4;
    data_02116550 = v1;
    data_020c2b10 = 0xfffe;
    do {
        MIi_CpuClearFast(-1, v2->mUnk_10, 0x10);
        v1++;
        v2++;
    } while (v1 < 0x20);
    data_02116540 = 0;
    data_02116544 = 0;
    MIi_CpuClearFast(0, data_021165d4, 0x100);
    data_02116548 = 0;
}

void func_02079414(struct Unk0202e848 *a0, struct Unk0202e848B *a1) {
    a1->mUnk_30 = a0->mUnk_70;
    a0->mUnk_70 = a1;
}

void func_020793b4(struct Unk0202e848B *a0) {
    MIi_CpuClear16(0, a0, 0x48);
    a0->mUnk_10 = 1;
    a0->mUnk_14 = 3;
    a0->mUnk_18 = func_02079ec4;
    a0->mUnk_1c = func_02079e24;
    a0->mUnk_20 = func_02079c14;
    a0->mUnk_24 = func_02079b5c;
}

void func_020792e8(struct Unk0202e848 *a0) {
    s32 v1;
    s32 v2;
    struct Unk02116cd4 *v3;

    v1 = 0;
    v2 = data_02116540;
    data_0211654c = a0;
    data_02116550 = v1;
    data_020c2b10 = 0xfffe;
    if (v2 > 0) {
        v3 = data_02116cd4;
        do {
            MIi_CpuClearFast(-1, v3->mUnk_10, 0x10);
            v1++;
            v3++;
        } while (v1 < data_02116540);
    }
    data_02116540 = 0;
    data_02116544 = 0;
    MIi_CpuClearFast(0, data_021165d4, 0x100);
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_IDENTITY = 0;
    func_0207a178();
}

void func_02079268(void) {
    struct Unk0202e848 *v1;
    s32 v2;

    reg_G3_MTX_POP = 1;
    v1 = data_0211654c;
    v2 = v1->mUnk_7c;
    if (v2 != 0) {
        if ((v2 & 1) != 0) {
            data_02116548 = 0;
        }
        if ((v2 & 2) != 0) {
            v1->mUnk_74 = 0;
            EndCellRender();
        }
        data_0211654c->mUnk_7c = 0;
    }
    data_0211654c = 0;
}

void func_020791ec(NNSG2dCellDataWithBR *a0) {
    s32 v1;

    if (data_0211654c->mUnk_80 != 0) {
        v1 = GetQuadDepthStep();
        SetQuadDepthEnabled(1);
        SetQuadDepthStep(data_0211654c->mUnk_80);
        func_02079674(a0);
        SetQuadDepthEnabled(0);
        SetQuadDepthStep(v1);
        ResetQuadDepth();
        return;
    }
    func_02079674(a0);
}

void func_02079170(struct Unk0207754c *a0) {
    s32 v1;

    if (data_0211654c->mUnk_80 != 0) {
        v1 = GetQuadDepthStep();
        SetQuadDepthEnabled(1);
        SetQuadDepthStep(data_0211654c->mUnk_80);
        func_020794fc(a0);
        SetQuadDepthEnabled(0);
        SetQuadDepthStep(v1);
        ResetQuadDepth();
        return;
    }
    func_020794fc(a0);
}

static inline BOOL func_02078f20_inline(s32 a0) {
    return (BOOL) (a0 < 0x20);
}

static inline void func_02078f20_inline2(s32 a0) {
    if (func_02078f20_inline(a0)) {
        if (data_02116548 != 0) {
            data_021166d4[a0].mUnk_10 = data_021166d4[data_02116550].mUnk_10;
            data_021166d4[a0].mUnk_14 = data_021166d4[data_02116550].mUnk_14;
            data_02116554[a0] = data_02116554[data_02116550];
        } else {
            data_021166d4[a0] = data_021166d4[data_02116550];
            data_021169d4[a0] = data_021169d4[data_02116550];
            data_02116554[a0] = data_02116554[data_02116550];
        }
        data_02116550 = a0;
    }
}

static inline s32 func_02078f20_inline3(void) {
    return *(const s32 *) &data_02116550;
}

void func_02078f20(void) {
    s32 v1;
    s32 v2;
    u16 v3;
    u16 v4;

    if ((data_0211654c->mUnk_7c & 1) == 0) {
        v3 = func_02078f20_inline3();
        v1 = func_02078f20_inline3() + 1;
        func_02078f20_inline2(v1);
        v4 = data_02116550;
        data_021165d4[v4] = data_021165d4[v3];
        if (data_021165d4[v3].mUnk_04 == 1) {
            data_021165d4[v4].mUnk_04 = 2;
        } else {
            data_021165d4[v4].mUnk_04 = data_021165d4[v3].mUnk_04;
        }
    } else {
        v2 = func_02078f20_inline3() + 1;
        func_02078f20_inline2(v2);
    }
}

struct Unk02116cd4 data_02116cd4[32];

struct Unk0207bd88T data_021169d4[32];
struct Unk0202e848 *data_0211654c;
u16 data_02116540;
struct Unk0207bd88T data_021166d4[32];

void func_02078ed0(void) {
    long v1;

    v1 = data_02116550 <= 0;
    if (v1 != 0) {
        return;
    }
    data_02116550--;
    if (data_020c2b10 > data_02116550) {
        data_020c2b10 = 0xfffe;
    }
}

void func_02078dc8(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    struct Unk0207bd88T *v2;
    struct Unk0207bd88T *v3;
    s32 v4;
    enum { INDEX_0 } v5;
    struct Unk0207bd88T b0;

    if (data_02116548 != 0) {
        v1 = data_02116550;
        data_021166d4[v1].mUnk_10 = data_021166d4[v1].mUnk_10 + a0;
        data_021166d4[v1].mUnk_14 = data_021166d4[v1].mUnk_14 + a1;
        data_02116554[v1] = data_02116554[v1] + a2;
        return;
    }
    b0.mUnk_00 = 0x1000;
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = 0x1000;
    b0.mUnk_10 = a0;
    b0.mUnk_14 = a1;
    v5 = data_02116550;
    v2 = &data_021166d4[v5];
    func_0207a240(&b0, v2, v2);
    v3 = &data_021169d4[data_02116550];
    func_0207a240(&b0, v3, v3);
    v4 = data_02116550;
    data_02116554[v4] = data_02116554[v4] + a2;
}

void func_02078c70(s32 a0, s32 a1) {
    struct Unk0207bd88T *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk021165d4 *v4;
    s32 v5;
    s32 v6;
    enum { INDEX_0 } v7;
    struct Unk0207bd88T b0;

    b0.mUnk_00 = a0;
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = a1;
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    v7 = data_02116550;
    v1 = &data_021166d4[v7];
    func_0207a240(&b0, v1, v1);
    b0.mUnk_00 = FX_Inv(a0);
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = FX_Inv(a1);
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    v2 = &data_021169d4[data_02116550];
    func_0207a240(&b0, v2, v2);
    v3 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
    if (v3 == 0) {
        data_020c2b10 = data_02116550;
    }
    v4 = &data_021165d4[(u16) data_02116550];
    v5 = v4->mUnk_04;
    switch (v5) {
        case 1:
            break;
        case 0:
        case 2:
        case 3:
            v6 = data_02116544;
            data_02116544 = v6 + 1;
            v4->mUnk_02 = v6;
            v4->mUnk_04 = 1;
            break;
    }
}

void func_02078b4c(s32 a0, s32 a1) {
    struct Unk0207bd88T *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk021165d4 *v4;
    s32 v5;
    s32 v6;
    enum { INDEX_0 } v7;
    struct Unk0207bd88T b0;

    b0.mUnk_00 = a1;
    b0.mUnk_04 = a0;
    b0.mUnk_08 = -a0;
    b0.mUnk_0c = a1;
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    v7 = data_02116550;
    v1 = &data_021166d4[v7];
    func_0207a240(&b0, v1, v1);
    v2 = &data_021169d4[data_02116550];
    func_0207a240(&b0, v2, v2);
    v3 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
    if (v3 == 0) {
        data_020c2b10 = data_02116550;
    }
    v4 = &data_021165d4[(u16) data_02116550];
    v5 = v4->mUnk_04;
    switch (v5) {
        case 1:
            break;
        case 0:
        case 2:
        case 3:
            v6 = data_02116544;
            data_02116544 = v6 + 1;
            v4->mUnk_02 = v6;
            v4->mUnk_04 = 1;
            break;
    }
}

void func_02078b40(struct Unk0207b900 *a0, s32 a1, s32 a2) {
    SetRendererFlip(a0, a1, a2);
}

u16 *func_02078b38(struct Unk0202e848 *a0) {
    return a0->mUnk_78;
}

void func_02078b2c(struct Unk0207ba00 *a0, struct Unk020781c0B *a1, struct Unk020780bcB *a2) {
    SetRendererProxies(a0, a1, a2);
}
