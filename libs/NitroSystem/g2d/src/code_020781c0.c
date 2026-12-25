#include "code_020781c0.h"
#include "code_02002d9c.h"
#include "code_02003420.h"
#include "code_020035f4.h"
#include "code_020066a0.h"
#include "code_0200c800.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202dfd8.h"
#include "sprite_animation_control.h"
#include "registers.h"

void func_020788cc(NNSG2dSRTControl *a0) {
    struct Unk020788f8 *v1;
    v1 = (struct Unk020788f8 *) a0;
    MIi_CpuClear16(0, &v1->mUnk_04, 0x18);
    v1->mUnk_04 = 0x1000;
    v1->mUnk_08 = 0x1000;
}

void func_020788b0(struct Unk020781c0B *a0) {
    s32 v1;

    for (v1 = 0; v1 < 3; v1++) {
        a0->mUnk_00[v1] = -1;
    }
}

void func_020788a8(struct Unk020781c0B *a0, s32 a1, s32 a2) {
    a0->mUnk_00[a1] = a2;
}

s32 func_020788a0(struct Unk02078888 *a0, s32 a1) {
    return a0->mUnk_00[a1];
}

s32 func_02078888(struct Unk02078888 *a0, s32 a1) {
    return a0->mUnk_00[a1] != -1;
}

void func_02078868(struct Unk020780bcB *a0) {
    s32 v1;

    for (v1 = 0; v1 < 3; v1++) {
        a0->mUnk_08[v1] = -1;
    }
}

void func_0207885c(struct Unk020780bcB *a0, s32 a1, s32 a2) {
    a0->mUnk_08[a1] = a2;
}

s32 func_02078850(struct Unk02078850 *a0, s32 a1) {
    return a0->mUnk_08[a1];
}

s32 func_02078834(struct Unk02078834 *a0, s32 a1) {
    return a0->mUnk_08[a1] != -1;
}

static inline s32 func_020781c0_inline(s32 a0) {
    switch (a0) {
        case 1:
            return 0;
        case 2:
            return 1;
        case 4:
            return 2;
        case 8:
            return 3;
        case 0x10:
            return 4;
        case 0x20:
            return 5;
        default:
            return 0;
    }
}

// non-matching: size: 4 bytes smaller (0x240 vs 0x244); 10 words differ (first +0xc)
void func_020785f0(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3) {
    s32 v1;

    v1 = a0->mUnk_08;
    switch (a2) {
        case 1:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | v1;
            break;
        case 2:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | v1;
            break;
    }
    DC_FlushRange(a0->mUnk_14, a0->mUnk_10);
    switch (a2) {
        case 0:
            GX_BeginLoadTex();
            GX_LoadTex(a0->mUnk_14, a1, a0->mUnk_10);
            GX_EndLoadTex();
            break;
        case 1:
            GX_LoadOBJ(a0->mUnk_14, a1, a0->mUnk_10);
            break;
        case 2:
            GXS_LoadOBJ(a0->mUnk_14, a1, a0->mUnk_10);
            break;
    }
    if (a0->mUnk_08 == 0) {
        a3->mUnk_0c = func_020781c0_inline(a0->mUnk_02);
        a3->mUnk_10 = func_020781c0_inline(a0->mUnk_00);
    } else {
        a3->mUnk_0c = a0->mUnk_02;
        a3->mUnk_10 = a0->mUnk_00;
    }
    a3->mUnk_14 = a0->mUnk_04;
    a3->mUnk_18 = 0;
    a3->mUnk_1c = 1;
    a3->mUnk_20 = a0->mUnk_08;
    func_020788a8(a3, a2, a1);
}

// non-matching: size: 4 bytes smaller (0x240 vs 0x244); 10 words differ (first +0xc)
void func_020783ac(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3) {
    s32 v1;

    v1 = a0->mUnk_08;
    switch (a2) {
        case 1:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | v1;
            break;
        case 2:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | v1;
            break;
    }
    DC_FlushRange(a0->mUnk_14, a0->mUnk_10);
    switch (a2) {
        case 0:
            GX_BeginLoadTex();
            GX_LoadTex(a0->mUnk_14, a1, a0->mUnk_10);
            GX_EndLoadTex();
            break;
        case 1:
            GX_LoadOBJ(a0->mUnk_14, a1, a0->mUnk_10);
            break;
        case 2:
            GXS_LoadOBJ(a0->mUnk_14, a1, a0->mUnk_10);
            break;
    }
    if (a0->mUnk_08 == 0) {
        a3->mUnk_0c = func_020781c0_inline(a0->mUnk_02);
        a3->mUnk_10 = func_020781c0_inline(a0->mUnk_00);
    } else {
        a3->mUnk_0c = a0->mUnk_02;
        a3->mUnk_10 = a0->mUnk_00;
    }
    a3->mUnk_14 = a0->mUnk_04;
    a3->mUnk_18 = 0;
    a3->mUnk_1c = 1;
    a3->mUnk_20 = a0->mUnk_08;
    func_020788a8(a3, a2, a1);
}

// non-matching: size: 8 bytes smaller (0x1e4 vs 0x1ec); 5 words differ (first +0x24)
void func_020781c0(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3) {
    s32 v1;

    DC_FlushRange(a0->mUnk_14, a0->mUnk_10);
    v1 = a0->mUnk_08;
    switch (a2) {
        case 1:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | v1;
            break;
        case 2:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | v1;
            break;
    }
    if (a0->mUnk_08 == 0) {
        a3->mUnk_0c = func_020781c0_inline(a0->mUnk_02);
        a3->mUnk_10 = func_020781c0_inline(a0->mUnk_00);
    } else {
        a3->mUnk_0c = a0->mUnk_02;
        a3->mUnk_10 = a0->mUnk_00;
    }
    a3->mUnk_14 = a0->mUnk_04;
    a3->mUnk_18 = 0;
    a3->mUnk_1c = 1;
    a3->mUnk_20 = a0->mUnk_08;
    func_020788a8(a3, a2, a1);
}
