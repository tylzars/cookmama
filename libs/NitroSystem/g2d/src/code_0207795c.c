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
                func_02002d28(v1, a1, v2);
                func_02002cd0();
            } else {
                GX_LoadOBJPltt(v1, a1, v2);
            }
            break;
        case 2:
            if (a0->mUnk_04 != 0) {
                func_02002bc8();
                GXS_LoadOBJExtPltt(v1, a1, v2);
                func_02002b08();
            } else {
                GXS_LoadOBJPltt(v1, a1, v2);
            }
            break;
        case 0:
            GX_BeginLoadTexPltt();
            func_02003364(v1, a1, v2);
            func_0200330c();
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
    MIi_CpuClear16(0xc0, data_02115680, 0x400);
    MIi_CpuClear16(0xc0, data_02115bc0, 0x400);
    MIi_CpuClear16(0xc0, data_02116100, 0x400);
    MIi_CpuClear16(0xffff, data_02115580, 0x100);
    MIi_CpuClear16(0xffff, data_02115ac0, 0x100);
    MIi_CpuClear16(0xffff, data_02116000, 0x100);
    MIi_CpuClear16(0xffff, data_02115a80, 0x40);
    MIi_CpuClear16(0xffff, data_02115fc0, 0x40);
    MIi_CpuClear16(0xffff, data_02116500, 0x40);
}

// non-matching: size, frame: 28 bytes larger (0x184 vs 0x168); 67 words differ (first +0x0)
s32 func_02077e54(struct Unk02077e54 *a0, s32 a1, s32 a2, s32 a3) {
    s32 v13;
    u16 *v12;
    u16 *v11;
    u16 v10;
    u16 *v9;
    s32 v8;
    u32 v7;
    s32 v6;
    s32 v5;
    u16 *v4;
    u16 *v3;
    u16 v2;
    struct Unk02115580 *v1;

    v1 = &data_02115580[a3];
    v2 = a1 + (a2 - 1);
    v3 = &v1->mUnk_00[a1];
    v4 = &v1->mUnk_00[v2];
    if (v3 <= v4) {
        while (TRUE) {
            if (*v3 != 0xffff) {
                v5 = 0;
                break;
            }
            v3++;
            if (v3 <= v4) {
                continue;
            }
            v5 = 1;
            break;
        }
    } else {
        v5 = 1;
    }
    if (v5 != 0) {
        v6 = data_0211557c;
        data_0211557c = v6 + 1;
        a0->mUnk_10 = v6;
        a0->mUnk_04 = a1;
        a0->mUnk_06 = v2;
        a0->mUnk_08 = a1;
        MIi_CpuClear16(a0->mUnk_10, &v1->mUnk_00[a1], v2 - a1 << 1);
        v7 = a1 << 0xe;
        v8 = v7 >> 0x10;
        v9 = v1->mUnk_500;
        v10 = (u16) (a2 >> 2) - 1 + (v7 >> 0x10);
        v11 = &v9[v8];
        v12 = &v9[v10];
        if (v11 <= v12) {
            while (TRUE) {
                if (*v11 != 0xffff) {
                    v13 = 0;
                    break;
                }
                v11++;
                if (v11 <= v12) {
                    continue;
                }
                v13 = 1;
                break;
            }
        } else {
            v13 = 1;
        }
        if (v13 != 0) {
            a0->mUnk_0a = v8;
            a0->mUnk_0c = v10;
            a0->mUnk_0e = v8;
            MIi_CpuClear16(a0->mUnk_10, &v9[v8], v10 - v8 << 1);
            a0->mUnk_14 = 1;
            a0->mUnk_00 = a3;
            return 1;
        }
        return 0;
    }
    return 0;
}

// non-matching: size: 16 bytes smaller (0xd4 vs 0xe4); 30 words differ (first +0x4)
s32 func_02077d70(struct Unk02077e54 *a0, struct Unk02077978B *a1, s32 a2) {
    u32 v1;
    s32 v2;
    s32 v3;
    u16 v4;
    s32 v5;
    s32 v6;
    struct Unk02077978B *v7;
    struct Unk02077978B *v8;
    s32 v9;

    v1 = a0->mUnk_06;
    v2 = a0->mUnk_08;
    v3 = 0;
    if (v2 <= v1 + 1 && a0->mUnk_04 <= v1) {
        v3 = 1;
    }
    v4 = v3 != 0 ? v1 - v2 + 1 : 0;
    v5 = v4 >= 1;
    if (v5 != 0) {
        v6 = a0->mUnk_08;
        v7 = data_02115580[a0->mUnk_00].mUnk_100;
        v8 = &v7[v6];
        v7[v6].mUnk_00 = a1->mUnk_00;
        v8->mUnk_02 = a1->mUnk_02;
        v8->mUnk_04 = a1->mUnk_04;
        if (a2 != 0xfffe) {
            v9 = *(s32 *) v8;
            if (((u32) (v9 << 0x16) >> 0x1e & 1) != 0) {
                *(s32 *) v8 = (v9 & ~0x3e000000) | (a2 & 0x1f) << 0x19;
            }
        }
        a0->mUnk_08++;
        return 1;
    }
    return 0;
}

// non-matching: size: 16 bytes smaller (0xc4 vs 0xd4); 26 words differ (first +0xc)
s32 func_02077c9c(struct Unk02077e54 *a0, struct Unk02077c9cY *a1) {
    struct Unk02077c9cX *v7;
    s32 v6;
    s32 v5;
    u16 v4;
    s32 v3;
    s32 v2;
    u32 v1;

    v1 = a0->mUnk_0c;
    v2 = a0->mUnk_0e;
    v3 = 0;
    if (v2 <= v1 + 1 && a0->mUnk_0a <= v1) {
        v3 = 1;
    }
    if (v3 != 0) {
        v4 = v1 - v2 + 1;
    } else {
        v4 = 0;
    }
    if (v4 >= 1) {
        v5 = 1;
    } else {
        v5 = 0;
    }
    if (v5 == 0) {
        return 0xfffe;
    }
    v6 = a0->mUnk_0e;
    v7 = &((struct Unk02077c9cW *) data_02115580)[a0->mUnk_00].mUnk_100[v6];
    v7->mUnk_06 = a1->mUnk_00 >> 4;
    v7->mUnk_0e = a1->mUnk_04 >> 4;
    v7->mUnk_16 = a1->mUnk_08 >> 4;
    v7->mUnk_1e = a1->mUnk_0c >> 4;
    a0->mUnk_0e = a0->mUnk_0e + 1;
    return v6;
}

// non-matching: regs, order: 55 words differ (first +0x40)
void func_02077a88(struct Unk02077e54 *a0) {
    s32 v1;
    s32 v2;
    struct Unk02077978B *v3;
    u16 v4;
    u16 v5;
    s32 v6;
    s32 v7;
    struct Unk02077978B *v8;
    u16 v9;
    u16 v10;
    s32 (*v11)();
    u16 v12;
    u32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    struct Unk02077c9cX *v19;
    s32 (*v20)();
    u16 v21;
    u16 v22;
    u16 v23;

    if (a0->mUnk_14 != 0) {
        v1 = a0->mUnk_00;
        v2 = a0->mUnk_04;
        v3 = &data_02115580[v1].mUnk_100[v2];
        v4 = a0->mUnk_06 - v2 + 1 << 3;
        v5 = v2 << 3;
        DC_FlushRange(v3, v4);
        switch (v1) {
            case 0:
                GX_LoadOAM(v3, v5, v4);
                break;
            case 1:
                GXS_LoadOAM(v3, v5, v4);
                break;
        }
    } else {
        v6 = a0->mUnk_00;
        v7 = a0->mUnk_04;
        v8 = &data_02115580[v6].mUnk_100[v7];
        v9 = a0->mUnk_06 - v7 + 1;
        v10 = v7 << 3;
        v11 = data_020c2afc[v6];
        v12 = 0;
        switch (v9) {
            case 0:
                break;
            default:
                do {
                    v11(v8, v10, 6);
                    v12++;
                    v10 += 8;
                    v8++;
                } while (v12 < v9);
                break;
        }
        v13 = a0->mUnk_0c;
        v14 = 0;
        v15 = v13 + 1;
        v16 = a0->mUnk_0e;
        if (v16 <= v15 && a0->mUnk_0a <= v13) {
            v14 = 1;
        }
        if (v14 == 0) {
            return;
        }
        v17 = a0->mUnk_00;
        v18 = a0->mUnk_0a;
        v19 = &((struct Unk02077c9cW *) data_02115580)[v17].mUnk_100[v18];
        v20 = data_020c2afc[v17];
        v21 = a0->mUnk_0c - v18 + 1;
        v22 = v18 << 5;
        v23 = 0;
        if (v21 == 0) {
            return;
        }
        do {
            v20(&v19->mUnk_06, v22 + 6, 2);
            v20(&v19->mUnk_0e, v22 + 0xe, 2);
            v20(&v19->mUnk_16, v22 + 0x16, 2);
            v20(&v19->mUnk_1e, v22 + 0x1e, 2);
            v22 += 0x20;
            v19++;
            v23++;
        } while (v23 < v21);
    }
}

// non-matching: regs, order: 29 words differ (first +0x1c)
void func_02077978(struct Unk02077e54 *a0) {
    u16 v10;
    u16 v9;
    struct Unk02077978B *v8;
    s32 v7;
    struct Unk02077978B *v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    u32 v1;

    if (a0->mUnk_14 != 0) {
        v1 = a0->mUnk_06;
        v2 = 0;
        v3 = v1 + 1;
        v4 = a0->mUnk_08;
        if (v4 <= v3 && a0->mUnk_04 <= v1) {
            v2 = 1;
        }
        v5 = v2 == 0 ? 0 : (u16) (v1 - a0->mUnk_04 + 1) << 3;
        v6 = &data_02115580[a0->mUnk_00].mUnk_100[a0->mUnk_04];
        DC_InvalidateRange(v6, v5);
        MI_DmaFill32(GXi_DmaId, v6, 0xc0, v5);
    } else {
        v7 = a0->mUnk_04;
        v8 = &data_02115580[a0->mUnk_00].mUnk_100[v7];
        v9 = a0->mUnk_06 - v7 + 1;
        v10 = 0;
        switch (v9) {
            case 0:
                break;
            default:
                do {
                    v10++;
                    v8->mUnk_00 = 0xc0;
                    v8++;
                } while (v10 < v9);
                break;
        }
    }
    a0->mUnk_08 = a0->mUnk_04;
    a0->mUnk_0e = a0->mUnk_0a;
}

void func_0207795c(struct Unk02077e54 *a0) {
    func_02077a88(a0);
    func_02077978(a0);
}
