#include "code_0207795c.h"
#include "code_020010ac.h"
#include "code_02002b08.h"
#include "code_02002b54.h"
#include "code_02002bc8.h"
#include "code_02002cac.h"
#include "code_02002d9c.h"
#include "code_0200330c.h"
#include "code_020066a0.h"
#include "code_0200c800.h"
#include "code_0200ca98.h"
#include "code_020781c0.h"
#include "main/code_020194b8.h"
#include "main/code_0202dfd8.h"
#include "vram_load_3d_graphics.h"

void (*data_020c2afc[5])(void *, s32, s32) = {
    func_02078088,
    func_02078098,
};

u16 data_0211557c;
struct Unk02115580 data_02115580[3];

void func_020780bc(struct Unk020780bc *a0, s32 a1, s32 a2, struct Unk020780bcB *a3) {
    void *v1;
    s32 v2;

    v1 = a0->mUnk_0c;
    v2 = a0->mUnk_08;
    DC_FlushRange(v1, v2);
    switch (a2) {
        case 1:
            if (a0->mUnk_04 != 0) {
                GX_BeginLoadOBJExtPltt();
                GX_LoadOBJExtPltt(v1, a1, v2);
                GX_EndLoadOBJExtPltt();
            } else {
                GX_LoadOBJPltt(v1, a1, v2);
            }
            break;
        case 2:
            if (a0->mUnk_04 != 0) {
                GXS_BeginLoadOBJExtPltt();
                GXS_LoadOBJExtPltt(v1, a1, v2);
                GXS_EndLoadOBJExtPltt();
            } else {
                GXS_LoadOBJPltt(v1, a1, v2);
            }
            break;
        case 0:
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(v1, a1, v2);
            GX_EndLoadTexPltt();
            break;
    }
    a3->mUnk_00 = a0->mUnk_00;
    a3->mUnk_04 = a0->mUnk_04;
    func_0207885c(a3, a2, a1);
}

s32 func_020780b0(u16 *a0, s32 a1) {
    return a0[a1];
}

void func_02078098(void *a0, s32 a1, s32 a2) {
    MIi_CpuCopy16(a0, (void *) (a1 + 0x7000400), a2);
}

void func_02078088(void *a0, s32 a1, s32 a2) {
    MIi_CpuCopy16(a0, (void *) (a1 + 0x7000000), a2);
}

void func_02077fbc(void) {
    MIi_CpuClear16(0xc0, data_02115580[0].mUnk_100, 0x400);
    MIi_CpuClear16(0xc0, data_02115580[1].mUnk_100, 0x400);
    MIi_CpuClear16(0xc0, data_02115580[2].mUnk_100, 0x400);
    MIi_CpuClear16(0xffff, data_02115580[0].mUnk_00, 0x100);
    MIi_CpuClear16(0xffff, data_02115580[1].mUnk_00, 0x100);
    MIi_CpuClear16(0xffff, data_02115580[2].mUnk_00, 0x100);
    MIi_CpuClear16(0xffff, data_02115580[0].mUnk_500, 0x40);
    MIi_CpuClear16(0xffff, data_02115580[1].mUnk_500, 0x40);
    MIi_CpuClear16(0xffff, data_02115580[2].mUnk_500, 0x40);
}

static inline BOOL func_0207795c_isFree(const u16 *a0, u16 a1, u16 a2, u16 a3) {
    const u16 *v1;
    const u16 *v2;

    v1 = &a0[a1];
    v2 = &a0[a2];
    for (; v1 <= v2; v1++) {
        if (*v1 != a3) {
            return FALSE;
        }
    }
    return TRUE;
}

static inline BOOL func_0207795c_isValid(const struct Unk02077e54B *a0) {
    BOOL v1;

    v1 = FALSE;
    if (a0->mUnk_04 <= a0->mUnk_02 + 1 && a0->mUnk_00 <= a0->mUnk_02) {
        v1 = TRUE;
    }
    return v1;
}

static inline u16 func_0207795c_getLeft(const struct Unk02077e54B *a0) {
    return func_0207795c_isValid(a0) ? (u16) (-a0->mUnk_04 + a0->mUnk_02 + 1) : (u16) 0;
}

static inline BOOL func_0207795c_hasLeft(u16 a0, u32 a1) {
    u32 v1;

    v1 = a0 >= a1;
    return v1;
}

static inline struct Unk02115580 *func_0207795c_getTable(enum Unk02077e54C a0) {
    return &data_02115580[a0];
}

static inline u16 *func_0207795c_getAffine(s32 a0) {
    return data_02115580[a0].mUnk_500;
}

static inline u16 *func_0207795c_getOam(s32 a0) {
    return data_02115580[a0].mUnk_00;
}

s32 func_02077e54(struct Unk02077e54 *a0, u16 a1, u16 a2, s32 a3) {
    u16 v2;
    u16 v3;
    u16 *v5;

    v2 = a1 + (a2 - 1);
    if (func_0207795c_isFree(func_0207795c_getOam(a3), a1, v2, 0xffff)) {
        a0->mUnk_10 = data_0211557c++;
        a0->mUnk_04.mUnk_00 = a1;
        a0->mUnk_04.mUnk_02 = v2;
        a0->mUnk_04.mUnk_04 = a1;
        MIi_CpuClear16(a0->mUnk_10, &func_0207795c_getOam(a3)[a1], (v2 - a1) * 2);
    } else {
        return 0;
    }
    v2 = a1 >> 2;
    v3 = a2 >> 2;
    v3 = (u16) (a1 >> 2) + (v3 - 1);
    v5 = func_0207795c_getAffine(a3);
    if (func_0207795c_isFree(v5, v2, v3, 0xffff)) {
        a0->mUnk_0a.mUnk_00 = v2;
        a0->mUnk_0a.mUnk_02 = v3;
        a0->mUnk_0a.mUnk_04 = v2;
        MIi_CpuClear16(a0->mUnk_10, &v5[v2], (v3 - v2) * 2);
    } else {
        return 0;
    }
    a0->mUnk_14 = 1;
    a0->mUnk_00 = a3;
    return 1;
}

s32 func_02077d70(struct Unk02077e54 *a0, struct Unk02077978B *a1, s32 a2) {
    struct Unk02077978B *v1;

    if (func_0207795c_hasLeft(func_0207795c_getLeft(&a0->mUnk_04), 1)) {
        v1 = &func_0207795c_getTable(a0->mUnk_00)->mUnk_100[a0->mUnk_04.mUnk_04];
        v1->mUnk_00 = a1->mUnk_00;
        v1->mUnk_02 = a1->mUnk_02;
        v1->mUnk_04 = a1->mUnk_04;
        if (a2 != 0xfffe) {
            if ((((struct Unk02077d70 *) v1)->mUnk_00_8 & 1) != 0) {
                ((struct Unk02077d70 *) v1)->mUnk_00_25 = a2;
            }
        }
        a0->mUnk_04.mUnk_04++;
        return 1;
    }
    return 0;
}

s32 func_02077c9c(struct Unk02077e54 *a0, struct Unk02077c9cY *a1) {
    struct Unk02077c9cX *v1;
    u16 v2;

    if (func_0207795c_hasLeft(func_0207795c_getLeft(&a0->mUnk_0a), 1)) {
        v2 = a0->mUnk_0a.mUnk_04;
        v1 = &((struct Unk02077c9cW *) func_0207795c_getTable(a0->mUnk_00))->mUnk_100[v2];
        v1->mUnk_06 = a1->mUnk_00 >> 4;
        v1->mUnk_0e = a1->mUnk_04 >> 4;
        v1->mUnk_16 = a1->mUnk_08 >> 4;
        v1->mUnk_1e = a1->mUnk_0c >> 4;
        a0->mUnk_0a.mUnk_04++;
        return v2;
    }
    return 0xfffe;
}

static inline void func_0207795c_loadOam(struct Unk02077e54 *a0) {
    enum Unk02077e54C v1;
    struct Unk02077978B *v2;
    u16 v4;
    u16 v3;

    v1 = a0->mUnk_00;
    v2 = &func_0207795c_getTable(v1)->mUnk_100[a0->mUnk_04.mUnk_00];
    v3 = (a0->mUnk_04.mUnk_02 - a0->mUnk_04.mUnk_00 + 1) * 8;
    v4 = a0->mUnk_04.mUnk_00 * 8;
    DC_FlushRange(v2, v3);
    switch (v1) {
        case 0:
            GX_LoadOAM(v2, v4, v3);
            break;
        case 1:
            GXS_LoadOAM(v2, v4, v3);
            break;
    }
}

static inline void func_0207795c_copyOam(struct Unk02077e54 *a0) {
    struct Unk02077978B *v1;
    u16 v2;
    u16 v3;
    u16 v5;
    void (*v4)(void *, s32, s32);

    v1 = &func_0207795c_getTable(a0->mUnk_00)->mUnk_100[a0->mUnk_04.mUnk_00];
    v2 = a0->mUnk_04.mUnk_02 - a0->mUnk_04.mUnk_00 + 1;
    v3 = a0->mUnk_04.mUnk_00 * 8;
    v4 = data_020c2afc[a0->mUnk_00];
    for (v5 = 0; v5 < v2; v5++) {
        v4(v1, v3, 6);
        v3 += 8;
        v1++;
    }
}

static inline void func_0207795c_copyAffine(struct Unk02077e54 *a0) {
    struct Unk02077c9cX *v1;
    u16 v2;
    u16 v3;
    u16 v5;
    void (*v4)(void *, s32, s32);

    v1 = &((struct Unk02077c9cW *) func_0207795c_getTable(a0->mUnk_00))->mUnk_100[a0->mUnk_0a.mUnk_00];
    v2 = a0->mUnk_0a.mUnk_02 - a0->mUnk_0a.mUnk_00 + 1;
    v3 = a0->mUnk_0a.mUnk_00 * 0x20;
    v4 = data_020c2afc[a0->mUnk_00];
    for (v5 = 0; v5 < v2; v5++) {
        v4(&v1->mUnk_06, v3 + 6, 2);
        v4(&v1->mUnk_0e, v3 + 0xe, 2);
        v4(&v1->mUnk_16, v3 + 0x16, 2);
        v4(&v1->mUnk_1e, v3 + 0x1e, 2);
        v3 += 0x20;
        v1++;
    }
}

void func_02077a88(struct Unk02077e54 *a0) {
    if (a0->mUnk_14 != 0) {
        func_0207795c_loadOam(a0);
    } else {
        func_0207795c_copyOam(a0);
        if (func_0207795c_isValid(&a0->mUnk_0a)) {
            func_0207795c_copyAffine(a0);
        }
    }
}

static inline u32 func_0207795c_getSize(const struct Unk02077e54B *a0) {
    return func_0207795c_isValid(a0) ? (u16) (a0->mUnk_02 - a0->mUnk_00 + 1) * 8 : 0;
}

void func_02077978(struct Unk02077e54 *a0) {
    struct Unk02077978B *v1;
    s32 v2;
    u16 v3;
    u16 v4;

    if (a0->mUnk_14 != 0) {
        v2 = func_0207795c_getSize(&a0->mUnk_04);
        v1 = &func_0207795c_getTable(a0->mUnk_00)->mUnk_100[a0->mUnk_04.mUnk_00];
        DC_InvalidateRange(v1, v2);
        MI_DmaFill32(GXi_DmaId, v1, 0xc0, v2);
    } else {
        v1 = &func_0207795c_getTable(a0->mUnk_00)->mUnk_100[a0->mUnk_04.mUnk_00];
        v3 = a0->mUnk_04.mUnk_02 - a0->mUnk_04.mUnk_00 + 1;
        for (v4 = 0; v4 < v3; v4++) {
            v1->mUnk_00 = 0xc0;
            v1++;
        }
    }
    a0->mUnk_04.mUnk_04 = a0->mUnk_04.mUnk_00;
    a0->mUnk_0a.mUnk_04 = a0->mUnk_0a.mUnk_00;
}

void func_0207795c(struct Unk02077e54 *a0) {
    func_02077a88(a0);
    func_02077978(a0);
}
