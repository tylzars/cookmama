#include "main/code_0207b7cc.h"
#include "code_020015b0.h"
#include "code_020066a0.h"
#include "code_020781c0.h"
#include "code_02078f20.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207aba8.h"
#include "registers.h"

const struct Unk0207bd88T data_02084e44 = {0x1000, 0, 0, 0x1000, 0, 0};

static inline u16 GetOamSizeX_inline(s32 a0) {
    return data_02084d0c[(a0 & 0xc000) >> 0xe].mUnk_00[(u32) (a0 & 0xc0000000) >> 0x1e];
}

static inline u16 GetOamSizeY_inline(s32 a0) {
    return data_02084cf4[(a0 & 0xc000) >> 0xe].mUnk_00[(u32) (a0 & 0xc0000000) >> 0x1e];
}

static inline void MulVecMtx22_inline(const struct Unk0207bd88_110 *a0, const struct Unk0207bd88_109 *a1,
                                      struct Unk0207bd88_109 *a2) {
    struct Unk0207bd88_109 b0;
    struct Unk0207bd88_109 *v1;

    v1 = a2;
    if (a1 == a2) {
        v1 = &b0;
    }
    v1->mUnk_00 = ((s64) a0->mUnk_08 * a1->mUnk_04 + 0x1000 + (s64) a0->mUnk_00 * a1->mUnk_00) >> 12;
    v1->mUnk_04 = ((s64) a0->mUnk_0c * a1->mUnk_04 + 0x1000 + (s64) a0->mUnk_04 * a1->mUnk_00) >> 12;
    if (v1 == &b0) {
        *a2 = b0;
    }
}

static inline s32 GetOamEffect_inline(const struct Unk0207bd88S *a0) {
    s32 v1;

    v1 = a0->mUnk_00 & 0x300;
    if (v1 == 0x100 || v1 == 0x300) {
        return v1;
    }
    return v1 | (a0->mUnk_00 & 0x30000000);
}

static inline s32 GetOamShapeAndSize_inline(const struct Unk0207bd88S *a0) {
    return a0->mUnk_00 & 0xc000c000;
}

static inline void AdjustOamOrigin_inline(const struct Unk0207bd88_110 *a0, s32 a1, s32 a2,
                                          struct Unk0207bd88_109 *a3) {
    u32 v1;
    u32 v2;
    s32 v3;
    s32 v4;

    v1 = GetOamSizeX_inline(a1) >> 1;
    v2 = GetOamSizeY_inline(a1) >> 1;
    v3 = v1 << 0xc;
    v4 = v2 << 0xc;
    a3->mUnk_00 += -v3 + a0->mUnk_00 * v1 + a0->mUnk_08 * v2;
    a3->mUnk_04 += -v4 + a0->mUnk_04 * v1 + a0->mUnk_0c * v2;
    if ((u32) (a2 == 0x300) != 0) {
        a3->mUnk_00 -= v3;
        a3->mUnk_04 -= v4;
    }
}

void func_0207c1b8(struct Unk0207bd88_110 *a0, struct Unk0207bd88S *a1, struct Unk0207bd88_109 *a2) {
    s16 v1;
    s16 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0207bd88_109 b0;

    v1 = (u32) (a1->mUnk_00 & 0x1ff0000) >> 0x10;
    if (v1 > 0xff) {
        v1 |= 0xff00;
    }
    b0.mUnk_00 = v1 << 0xc;
    v2 = a1->mUnk_00 & 0xff;
    if (v2 > 0x7f) {
        v2 |= 0xff00;
    }
    b0.mUnk_04 = v2 << 0xc;
    if (GetOamEffect_inline(a1) == 0x300) {
        v3 = GetOamShapeAndSize_inline(a1);
        b0.mUnk_00 += GetOamSizeX_inline(v3) << 0xb;
        b0.mUnk_04 += GetOamSizeY_inline(v3) << 0xb;
    }
    MulVecMtx22_inline(a0, &b0, &b0);
    if (data_021174f0->mUnk_04 != 0) {
        v4 = data_021174f0->mUnk_04 == 2 ? 0x300 : 0x100;
        if (v4 != 0x100) {
            a1->mUnk_00 = (a1->mUnk_00 & 0xc1fffcff) | (u32) v4;
        } else {
            a1->mUnk_00 = (a1->mUnk_00 & 0xc1fffcff) | v4;
        }
    }
    v5 = GetOamEffect_inline(a1);
    v3 = GetOamShapeAndSize_inline(a1);
    AdjustOamOrigin_inline(a0, v3, v5, &b0);
    b0.mUnk_00 += a2->mUnk_00;
    b0.mUnk_04 += a2->mUnk_04;
    a1->mUnk_00 = (a1->mUnk_00 & 0xfe00ff00) | (b0.mUnk_04 >> 0xc) & 0xff | (0x1ff & (b0.mUnk_00 >> 0xc)) << 0x10;
}

void func_0207bd88(struct Unk0202e848B *a0, struct Unk0207bd88X *a1) {
    struct Unk0202e848 *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk0202e848 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    u16 v10;
    struct Unk0207bd88S *v9;
    struct Unk0207bd88Y *v13;
    struct Unk0207bd88Y *v14;
    void (*v15)();
    s32 v16;
    s32 v17;
    struct Unk0202e848 *v18;
    struct Unk02116cd4 *v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v28;
    s32 v29;
    s32 v31;
    s32 v32;
    void (*v34)();
    struct Unk0207bd88_109 b24;
    struct Unk0207bd88_110 b32;
    struct Unk0207bd88_111 b48;

    v1 = data_021174f0;
    v2 = v1->mUnk_2c;
    if (!v2) {
        v2 = (struct Unk0207bd88T *) &data_02084e44;
    }
    v3 = v2->mUnk_10;
    v4 = data_021174f0;
    b24.mUnk_00 = v3;
    v5 = v2->mUnk_14;
    b24.mUnk_04 = v5;
    b24.mUnk_00 = v3 - a0->mUnk_00.mUnk_00;
    b24.mUnk_04 = v5 - a0->mUnk_00.mUnk_04;
    v6 = v4->mUnk_24;
    v7 = v4->mUnk_10;
    v8 = v6 == 0 && v4->mUnk_28;
    v9 = &v1->mUnk_38;
    for (v10 = 0; v10 < a1->mUnk_00; v10++) {
        data_021174f0->mUnk_30 = 1;
        v13 = a1->mUnk_04;
        v14 = &v13[v10];
        *(u16 *) &v9->mUnk_00 = v13[v10].mUnk_00;
        *(u16 *) ((u8 *) v9 + 2) = v14->mUnk_02;
        *(u16 *) &v9->mUnk_04 = v14->mUnk_04;
        v15 = a0->mUnk_20;
        if (v15 != 0) {
            v15(data_021174f0, a1, v10);
        }
        if (data_021174f0->mUnk_30 != 0) {
            v16 = v9->mUnk_04;
            v17 = v8;
            v9->mUnk_04 = (v16 & ~0x3ff) | (v7 + ((u32) (v16 << 0x16) >> 0x16)) & 0x3ff;
            if (v17 != 0) {
                v18 = data_021174f0;
                v22 = a0->mUnk_14;
                v20 = v18->mUnk_28;
                v21 = ((struct Unk0207bd88_114 *) v9)->mUnk_00_29 << 1 | ((struct Unk0207bd88_114 *) v9)->mUnk_00_28;
                v22 = v20->mUnk_10[v21].mUnk_00[v22 - 1];
                v23 = v22;
                if (v22 == 0xffff) {
                    if (v21 == 0) {
                        v23 = v18->mUnk_20(v20);
                    } else {
                        b48.mUnk_00 = v20->mUnk_00;
                        if ((v21 & 1) != 0) {
                            b48.mUnk_00.mUnk_00 = -b48.mUnk_00.mUnk_00;
                            b48.mUnk_00.mUnk_04 = -b48.mUnk_00.mUnk_04;
                        }
                        if ((v21 & 2) != 0) {
                            b48.mUnk_00.mUnk_08 = -b48.mUnk_00.mUnk_08;
                            b48.mUnk_00.mUnk_0c = -b48.mUnk_00.mUnk_0c;
                        }
                        v23 = v18->mUnk_20(&b48);
                    }
                    v20->mUnk_10[v21].mUnk_00[a0->mUnk_14 - 1] = v23;
                }
                b32.mUnk_00 = v2->mUnk_00;
                b32.mUnk_04 = v2->mUnk_04;
                b32.mUnk_08 = v2->mUnk_08;
                b32.mUnk_0c = v2->mUnk_0c;
                func_0207c1b8(&b32, v9, &b24);
            } else {
                v23 = 0xfffe;
                if (data_021174f0->mUnk_24 != 0) {
                    v28 = v9->mUnk_00 & 0xc000c000;
                    v29 = (u32) (v9->mUnk_00 << 3) >> 0x1f;
                    v29 = func_0207b950(data_021174f0) ^ v29;
                    v31 = (u32) (v9->mUnk_00 << 2) >> 0x1f;
                    v31 = func_0207b93c(data_021174f0) ^ v31;
                    v9->mUnk_00 = v9->mUnk_00 & ~0x10000000;
                    v9->mUnk_00 = v9->mUnk_00 | (v29 << 0x1c);
                    v9->mUnk_00 = v9->mUnk_00 & ~0x20000000;
                    v9->mUnk_00 = v9->mUnk_00 | (v31 << 0x1d);
                    if (func_0207b950(data_021174f0) != 0) {
                        v32 = v9->mUnk_00;
                        v9->mUnk_00 = (v32 & 0xfe00ffff) |
                                      (-(data_02084d0c[(v28 & 0xc000) >> 0xe].mUnk_00[(v28 & 0xc0000000) >> 0x1e] +
                                         ((u32) (v32 << 7) >> 0x17)) &
                                       0x1ff)
                                          << 0x10;
                    }
                    if (func_0207b93c(data_021174f0) != 0) {
                        *(u8 *) &v9->mUnk_00 =
                            -(*(u8 *) &v9->mUnk_00 +
                              data_02084cf4[(v28 & 0xc000) >> 0xe].mUnk_00[(v28 & 0xc0000000) >> 0x1e]);
                    }
                }
                ((struct Unk0207bd88_114 *) v9)->mUnk_00_16 += b24.mUnk_00 >> 0xc;
                *(u8 *) &v9->mUnk_00 = *(u8 *) &v9->mUnk_00 + (b24.mUnk_04 >> 0xc);
            }
            if (data_021174f0->mUnk_1c(v9, v23, 0) != 1) {
                return;
            }
            v34 = a0->mUnk_24;
            if (v34 != 0) {
                v34(data_021174f0, a1, v10);
            }
        }
    }
}

static inline s32 GetOamX_inline(const s32 *a0) {
    s32 v1;

    v1 = (u32) (*a0 << 7) >> 0x17;
    if (v1 > 0xff) {
        v1 = (s16) (v1 | 0xff00);
    }
    return v1;
}

static inline s32 GetOamY_inline(const s32 *a0) {
    s32 v1;

    v1 = *(u8 *) a0;
    if (v1 > 0x7f) {
        v1 = (s16) (v1 | 0xff00);
    }
    return v1;
}

void func_0207bb28(s32 *a0) {
    s32 v1;
    u16 v2;
    s16 v3;
    s32 v5;
    s32 v6;
    u32 v7;
    u32 v8;
    u16 v4;

    G3_LoadMtx43(&data_021174f0->mUnk_40);
    if (data_021174f0->mUnk_24 != 0) {
        v1 = *a0 & 0xc000c000;
        if (func_0207b950(data_021174f0) != 0) {
            v2 = -(GetOamX_inline(a0) + GetOamSizeX_inline(v1));
        } else {
            v2 = GetOamX_inline(a0);
        }
        v3 = v2;
        if (func_0207b93c(data_021174f0) != 0) {
            v4 = -(GetOamY_inline(a0) + GetOamSizeY_inline(v1));
        } else {
            v4 = GetOamY_inline(a0);
        }
        v7 = *a0 << 3;
        v5 = func_0207b950(data_021174f0) ^ (v7 >> 0x1f);
        v8 = *a0 << 2;
        v6 = func_0207b93c(data_021174f0) ^ (v8 >> 0x1f);
        *a0 = *a0 & ~0x10000000;
        *a0 = *a0 | (v5 << 0x1c);
        *a0 = *a0 & ~0x20000000;
        *a0 = *a0 | (v6 << 0x1d);
        func_0207a3a8(v3, (s16) v4, -1, a0, (struct Unk0207a688B *) &data_021174f0->mUnk_08->mUnk_00[3],
                      data_021174f0->mUnk_14, data_021174f0->mUnk_18);
    } else {
        func_0207a3a8(GetOamX_inline(a0), GetOamY_inline(a0), -1, a0,
                      (struct Unk0207a688B *) &data_021174f0->mUnk_08->mUnk_00[3], data_021174f0->mUnk_14,
                      data_021174f0->mUnk_18);
    }
}

void func_0207ba54(struct Unk0202e848B *a0, struct Unk0207bd88X *a1) {
    u16 v1;
    struct Unk0207bd88S *v2;
    struct Unk0207bd88Y *v3;

    v2 = &data_021174f0->mUnk_38;
    for (v1 = 0; v1 < a1->mUnk_00; v1++) {
        data_021174f0->mUnk_30 = 1;
        v3 = &a1->mUnk_04[v1];
        *(u16 *) &v2->mUnk_00 = v3->mUnk_00;
        *(u16 *) ((u8 *) v2 + 2) = v3->mUnk_02;
        *(u16 *) &v2->mUnk_04 = v3->mUnk_04;
        if (a0->mUnk_20 != 0) {
            a0->mUnk_20(data_021174f0, a1, v1);
        }
        if (data_021174f0->mUnk_30 != 0) {
            func_0207bb28(&v2->mUnk_00);
        }
        if (a0->mUnk_24 != 0) {
            a0->mUnk_24(data_021174f0, a1, v1);
        }
    }
}

void func_0207ba0c(struct Unk0202e848 *a0) {
    MIi_CpuClear16(0, a0, 0x70);
    a0->mUnk_00 = 0;
    a0->mUnk_04 = 2;
    a0->mUnk_08 = 0;
    a0->mUnk_0c = 0;
    a0->mUnk_24 = 0;
    a0->mUnk_30 = 1;
    a0->mUnk_28 = 0;
}

void func_0207ba00(struct Unk0207ba00 *a0, struct Unk020781c0B *a1, struct Unk020780bcB *a2) {
    a0->mUnk_08 = a1;
    a0->mUnk_0c = a2;
}

void func_0207b9f4(struct Unk0202e848 *a0, s32 (*a1)(), s32 (*a2)()) {
    a0->mUnk_1c = a1;
    a0->mUnk_20 = a2;
}

void func_0207b98c(struct Unk0207bd88T *a0) {
    struct Unk0202e848 *v1;

    v1 = data_021174f0;
    v1->mUnk_2c = a0;
    v1->mUnk_40 = a0->mUnk_00;
    v1->mUnk_44 = a0->mUnk_04;
    v1->mUnk_48 = 0;
    v1->mUnk_4c = a0->mUnk_08;
    v1->mUnk_50 = a0->mUnk_0c;
    v1->mUnk_54 = 0;
    v1->mUnk_58 = 0;
    v1->mUnk_5c = 0;
    v1->mUnk_60 = 0x1000;
    v1->mUnk_64 = a0->mUnk_10;
    v1->mUnk_68 = a0->mUnk_14;
    v1->mUnk_6c = v1->mUnk_34;
}

void func_0207b974(struct Unk0207bd88T *a0, struct Unk02116cd4 *a1) {
    struct Unk0202e848 *v1;

    v1 = data_021174f0;
    v1->mUnk_2c = a0;
    v1->mUnk_28 = a1;
}

void func_0207b96c(struct Unk0202e848 *a0, s32 a1) {
    a0->mUnk_34 = a1;
}

void func_0207b964(struct Unk0202e848 *a0, struct Unk0202e848B *a1) {
    a0->mUnk_00 = a1;
}

s32 func_0207b950(struct Unk0202e848 *a0) {
    return (a0->mUnk_24 & 1) != 0;
}

s32 func_0207b93c(struct Unk0202e848 *a0) {
    return (a0->mUnk_24 & 2) != 0;
}

void func_0207b900(struct Unk0207b900 *a0, s32 a1, s32 a2) {
    if (a1 != 0) {
        a0->mUnk_24 = a0->mUnk_24 | 1;
    } else {
        a0->mUnk_24 = a0->mUnk_24 & ~1;
    }
    if (a2 != 0) {
        a0->mUnk_24 = a0->mUnk_24 | 2;
    } else {
        a0->mUnk_24 = a0->mUnk_24 & ~2;
    }
}

static inline void TranslateMtx_inline(s32 a0, s32 a1, s32 a2) {
    reg_G3_MTX_TRANS = a0;
    reg_G3_MTX_TRANS = a1;
    reg_G3_MTX_TRANS = a2;
}

void func_0207b7cc(struct Unk0202e848 *a0) {
    s32 v1;
    struct Unk0202e848B *v2;
    s32 v3;
    struct Unk02078888 *v4;
    s32 v5;
    void *v6;
    s32 v7;
    struct Unk02078888 *v8;
    s32 v9;

    data_021174f0 = a0;
    v1 = a0->mUnk_00->mUnk_14;
    if (v1 == 0) {
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_PUSH = 0;
        v2 = a0->mUnk_00;
        TranslateMtx_inline(-v2->mUnk_00.mUnk_00, -v2->mUnk_00.mUnk_04, 0);
        reg_G3_MTX_MODE = 1;
        v4 = data_021174f0->mUnk_08;
        v5 = func_02078888(v4, 0) == 0 ? 0 : func_020788a0(v4, 0);
        a0->mUnk_14 = v5;
        v6 = data_021174f0->mUnk_0c;
        v7 = func_02078834(v6, 0) == 0 ? 0 : func_02078850(v6, 0);
        a0->mUnk_18 = v7;
        return;
    }
    v8 = a0->mUnk_08;
    v9 = func_02078888(v8, v1) == 0 ? 0 : (u32) func_020788a0(v8, v1) >> ((v8->mUnk_20 & 0x700000) >> 0x14) + 5;
    data_021174f0->mUnk_10 = v9;
}
