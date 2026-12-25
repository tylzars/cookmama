#include "code_020771b8.h"
#include "code_02077104.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "main/code_0202ae20.h"

// non-matching: regs, order: 44 words differ (first +0x10)
void func_020771b8(struct Unk020771b8 *a0, struct Unk020771b8B *a1, struct Unk020771b8C *a2) {
    s32 v20;
    u16 v23;
    s32 v3;
    s32 v2;
    s32 v13;
    s32 v11;
    s32 v8;
    s32 v19;
    u16 v24;
    s32 v5;
    u16 v21;
    s32 v7;
    s32 v16;
    s32 v1;
    s32 v15;
    s32 v4;
    s32 v9;
    struct Unk020771b8D *v18;
    s32 v6;
    u16 v22;
    struct Unk0207c53c *v12;
    struct Unk0207c53c *v10;
    struct Unk0207c53c *v14;
    s32 v17;

    v1 = 0;
    v2 = 0;
    v3 = a0->mUnk_04 << 0xc;
    v4 = a0->mUnk_06 << 0xc;
    if (func_02077118(8) != 0) {
        v1 = a2->mUnk_1c;
        v3 = a2->mUnk_24;
        v2 = a2->mUnk_20;
        v4 = a2->mUnk_28;
    }
    if (func_02077118(0x10) != 0) {
        if (a2->mUnk_2c != 0) {
            v5 = v1;
            v1 = v3;
            v3 = v5;
        }
        if (a2->mUnk_30 != 0) {
            v6 = v2;
            v2 = v4;
            v4 = v6;
        }
    }
    v7 = a0->mUnk_0a;
    v8 = a0->mUnk_02 + (a0->mUnk_06 >> 1);
    *(volatile s32 *) 0x4000470 = a0->mUnk_00 + (a0->mUnk_04 >> 1) << 0xc;
    *(volatile s32 *) 0x4000470 = v8 << 0xc;
    *(volatile s32 *) 0x4000470 = v7 << 0xc;
    if (func_02077118(0x20) != 0) {
        v9 = a2->mUnk_36;
        *(volatile s32 *) 0x4000470 = a2->mUnk_34 << 0xc;
        *(volatile s32 *) 0x4000470 = v9 << 0xc;
        *(volatile s32 *) 0x4000470 = 0;
    }
    if (func_02077118(0x40) != 0) {
        v10 = data_0207c53c;
        v11 = a2->mUnk_38 >> 4 << 1;
        MultRotationX(v10->mUnk_00[v11], v10->mUnk_00[v11 + 1]);
        v12 = data_0207c53c;
        v13 = a2->mUnk_3a >> 4 << 1;
        MultRotationY(v12->mUnk_00[v13], v12->mUnk_00[v13 + 1]);
    }
    v14 = data_0207c53c;
    v15 = a0->mUnk_08 >> 4 << 1;
    G3_RotZ(v14->mUnk_00[v15], v14->mUnk_00[v15 + 1]);
    if (func_02077118(0x20) != 0) {
        v16 = -a2->mUnk_36;
        *(volatile s32 *) 0x4000470 = -a2->mUnk_34 << 0xc;
        *(volatile s32 *) 0x4000470 = v16 << 0xc;
        *(volatile s32 *) 0x4000470 = 0;
    }
    v17 = a0->mUnk_06;
    *(volatile s32 *) 0x400046c = a0->mUnk_04 << 0xc;
    *(volatile s32 *) 0x400046c = v17 << 0xc;
    *(volatile s32 *) 0x400046c = 0x1000;
    if (func_02077118(2) != 0 && (v18 = a1->mUnk_0c)) {
        *(volatile s32 *) 0x40004a8 = (a1->mUnk_10 >> 3) | (v18->mUnk_08 << 0x1a) | 0x40000000 |
                                      (v18->mUnk_00 << 0x14) | (v18->mUnk_04 << 0x17) | (v18->mUnk_10 << 0x1d);
        v19 = v18->mUnk_08;
        if ((u32) (v19 - 2) <= 2) {
            v19 = v19 == 2;
            *(volatile s32 *) 0x40004ac = (u32) (a1->mUnk_14 + (a1->mUnk_18 << 5)) >> 4 - v19;
        }
    }
    if (func_02077118(1) != 0) {
        v20 = a0->mUnk_0b;
        if (v20 == 0) {
            return;
        }
        *(volatile s32 *) 0x40004a4 = (data_02115574 << 0x18) | 0xc0 | (v20 << 0x10);
    }
    if (func_02077118(4) != 0) {
        *(volatile s32 *) 0x4000480 = a1->mUnk_1a;
    }
    v21 = v4 << 8 >> 0x10;
    v22 = v1 << 8 >> 0x10;
    v23 = v3 << 8 >> 0x10;
    v24 = v2 << 8 >> 0x10;
    *(volatile s32 *) 0x4000500 = 1;
    *(volatile s32 *) 0x4000488 = v22 | (v21 << 0x10);
    *(volatile s32 *) 0x4000490 = 0x83e0;
    *(volatile s32 *) 0x4000488 = v23 | (v21 << 0x10);
    *(volatile s32 *) 0x4000490 = 0x8020;
    *(volatile s32 *) 0x4000488 = v23 | (v24 << 0x10);
    *(volatile s32 *) 0x4000490 = 0xf8020;
    *(volatile s32 *) 0x4000488 = v22 | (v24 << 0x10);
    *(volatile s32 *) 0x4000490 = 0xf83e0;
    *(volatile s32 *) 0x4000504 = 0;
}
