#include "main/code_0207b7cc.h"
#include "code_020015b0.h"
#include "code_020066a0.h"
#include "code_020781c0.h"
#include "code_02078f20.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207aba8.h"

// non-matching: size: 28 bytes smaller (0x2cc vs 0x2e8); 99 words differ (first +0x60)
void func_0207c1b8(struct Unk0207bd88_110 *a0, struct Unk0207bd88S *a1, struct Unk0207bd88_109 *a2) {
    s16 v1;
    s16 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s64 v9;
    s64 v10;
    s64 v11;
    s64 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    u8 b0[8];
    u8 b8[8];

    v1 = (u32) (*(s32 *) ((u8 *) a1) & 0x1ff0000) >> 0x10;
    if (v1 > 0xff) {
        v1 |= 0xff00;
    }
    *(s32 *) ((u8 *) b0) = v1 << 0xc;
    v2 = *(s32 *) ((u8 *) a1) & 0xff;
    if (v2 > 0x7f) {
        v2 |= 0xff00;
    }
    *(s32 *) ((u8 *) b0 + 4) = v2 << 0xc;
    v3 = *(s32 *) ((u8 *) a1);
    v4 = v3 & 0x300;
    if (v4 != 0x100 && v4 != 0x300) {
        v4 |= v3 & 0x30000000;
    }
    if (v4 == 0x300) {
        v5 = v3 & 0xc000c000;
        v6 = (v5 & 0xc000) >> 0xe;
        v7 = *(s32 *) ((u8 *) b0 + 4) +
             (*(u16 *) ((u8 *) data_02084cf4 + ((u32) (v5 & 0xc0000000) >> 0x1e << 1) + (v6 << 3)) << 0xb);
        *(s32 *) ((u8 *) b0) += *(u16 *) ((u8 *) data_02084d0c + ((u32) (v5 & 0xc0000000) >> 0x1e << 1) + (v6 << 3))
                                << 0xb;
        *(s32 *) ((u8 *) b0 + 4) = v7;
    }
    v8 = (s32) b0;
    v9 = (s64) * (s32 *) ((u8 *) a0 + 8) * *(s32 *) ((u8 *) b0 + 4);
    if (v8 == v8) {
        v8 = (s32) b8;
    }
    v10 = (((s64) (s32) ((v9 + 0x1000) >> 32) << 32 | (u32) ((s32) v9 + 0x1000)) +
           (s64) * (s32 *) ((u8 *) a0) * *(s32 *) ((u8 *) b0));
    *(s32 *) ((u8 *) v8) = (s32) (v10 >> 12);
    v11 = (s64) * (s32 *) ((u8 *) a0 + 0xc) * *(s32 *) ((u8 *) b0 + 4);
    v12 = (((s64) (s32) ((v11 + 0x1000) >> 32) << 32 | (u32) ((s32) v11 + 0x1000)) +
           (s64) * (s32 *) ((u8 *) a0 + 4) * *(s32 *) ((u8 *) b0));
    *(s32 *) ((u8 *) v8 + 4) = (s32) (v12 >> 12);
    if (v8 == (s32) b8) {
        *(s32 *) ((u8 *) b0 + 4) = *(s32 *) ((u8 *) b8 + 4);
        *(s32 *) ((u8 *) b0) = *(s32 *) ((u8 *) b8);
    }
    v13 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_021174f0) + 4);
    if (v13 != 0) {
        v14 = v13 == 2 ? 0x300 : 0x100;
        if (v14 == 0x100) {
            *(s32 *) ((u8 *) a1) = (*(s32 *) ((u8 *) a1) & 0xc1fffcff) | v14;
        } else {
            *(s32 *) ((u8 *) a1) = (*(s32 *) ((u8 *) a1) & 0xc1fffcff) | v14;
        }
    }
    v15 = *(s32 *) ((u8 *) a1);
    v16 = v15 & 0x300;
    if (v16 != 0x100 && v16 != 0x300) {
        v16 |= v15 & 0x30000000;
    }
    v17 = v15 & 0xc000c000;
    v18 = (v17 & 0xc000) >> 0xe;
    v19 = *(u16 *) ((u8 *) data_02084d0c + ((u32) (v17 & 0xc0000000) >> 0x1e << 1) + (v18 << 3)) >> 1;
    v20 = v19 << 0xc;
    v21 = *(u16 *) ((u8 *) data_02084cf4 + ((u32) (v17 & 0xc0000000) >> 0x1e << 1) + (v18 << 3)) >> 1;
    *(s32 *) ((u8 *) b0) += *(s32 *) ((u8 *) a0 + 8) * v21 + (*(s32 *) ((u8 *) a0) * v19 + -v20);
    v22 = v21 << 0xc;
    *(s32 *) ((u8 *) b0 + 4) += *(s32 *) ((u8 *) a0 + 0xc) * v21 + (*(s32 *) ((u8 *) a0 + 4) * v19 + -v22);
    if ((v16 == 0x300) != 0) {
        *(s32 *) ((u8 *) b0) -= v20;
        *(s32 *) ((u8 *) b0 + 4) -= v22;
    }
    v23 = *(s32 *) ((u8 *) b0) + *(s32 *) ((u8 *) a2);
    *(s32 *) ((u8 *) b0) = v23;
    v24 = *(s32 *) ((u8 *) b0 + 4) + *(s32 *) ((u8 *) a2 + 4);
    *(s32 *) ((u8 *) b0 + 4) = v24;
    *(s32 *) ((u8 *) a1) = (*(s32 *) ((u8 *) a1) & 0xfe00ff00) | (v24 >> 0xc) & 0xff | (0x1ff & (v23 >> 0xc)) << 0x10;
}

// non-matching: frame, regs, order: 75 words differ (first +0x88)
void func_0207bd88(struct Unk0202e848B *a0, struct Unk0207bd88X *a1) {
    struct Unk0202e848 *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk0202e848 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0207bd88S *v9;
    u16 v10;
    s32 v11;
    s32 v12;
    struct Unk0207bd88Y *v13;
    struct Unk0207bd88Y *v14;
    s32 (*v15)();
    s32 v16;
    s32 v17;
    struct Unk0202e848 *v18;
    s32 v19;
    struct Unk02116cd4 *v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    struct Unk0202e848 *v26;
    s32 v27;
    s32 v28;
    s32 v29;
    u32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 (*v34)();
    struct Unk0207bd88_109 b24;
    struct Unk0207bd88_110 b32;
    struct Unk0207bd88_111 b48;

    v1 = data_021174f0;
    v2 = v1->mUnk_2c;
    if (!v2) {
        v2 = &data_02084e44;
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
    v10 = 0;
    if (a1->mUnk_00 <= 0) {
        return;
    }
    v11 = 0;
    v12 = 1;
    do {
        data_021174f0->mUnk_30 = v12;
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
                v19 = v9->mUnk_00;
                v20 = v18->mUnk_28;
                v21 = (u32) (v19 << 2) >> 0x1f << 1 | (u32) (v19 << 3) >> 0x1f;
                v22 = v20->mUnk_10[v21].mUnk_00[a0->mUnk_14 - 1];
                v23 = v22;
                if (v22 == 0xffff) {
                    if (v21 == 0) {
                        v23 = v18->mUnk_20(v20);
                    } else {
                        b48.mUnk_00 = v20->mUnk_00;
                        if ((v21 & 1) != 0) {
                            v24 = b48.mUnk_00.mUnk_04;
                            b48.mUnk_00.mUnk_00 = -b48.mUnk_00.mUnk_00;
                            b48.mUnk_00.mUnk_04 = -v24;
                        }
                        if ((v21 & 2) != 0) {
                            v25 = b48.mUnk_00.mUnk_0c;
                            b48.mUnk_00.mUnk_08 = -b48.mUnk_00.mUnk_08;
                            b48.mUnk_00.mUnk_0c = -v25;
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
                v26 = data_021174f0;
                if (v26->mUnk_24 != 0) {
                    v27 = v9->mUnk_00;
                    v28 = v27 & 0xc000c000;
                    v29 = func_0207b950(v26) ^ (u32) (v27 << 3) >> 0x1f;
                    v30 = v9->mUnk_00 << 2;
                    v31 = func_0207b93c(data_021174f0) ^ (v30 >> 0x1f);
                    v9->mUnk_00 = v9->mUnk_00 & ~0x10000000;
                    v9->mUnk_00 = v9->mUnk_00 | (v29 << 0x1c);
                    v9->mUnk_00 = v9->mUnk_00 & ~0x20000000;
                    v9->mUnk_00 = v9->mUnk_00 | (v31 << 0x1d);
                    if (func_0207b950(data_021174f0) != 0) {
                        v32 = v9->mUnk_00;
                        v9->mUnk_00 =
                            (v32 & 0xfe00ffff) |
                            (-(data_02084d0c[(v28 & 0xc000) >> 0xe].mUnk_00[(u32) (v28 & 0xc0000000) >> 0x1e] +
                               ((u32) (v32 << 7) >> 0x17)) &
                             0x1ff)
                                << 0x10;
                    }
                    if (func_0207b93c(data_021174f0) != 0) {
                        *(u8 *) &v9->mUnk_00 =
                            -(*(u8 *) &v9->mUnk_00 +
                              data_02084cf4[(v28 & 0xc000) >> 0xe].mUnk_00[(u32) (v28 & 0xc0000000) >> 0x1e]);
                    }
                }
                v33 = v9->mUnk_00;
                v9->mUnk_00 = (v33 & 0xfe00ffff) | (((u32) (v33 << 7) >> 0x17) + (b24.mUnk_00 >> 0xc) & 0x1ff) << 0x10;
                *(u8 *) &v9->mUnk_00 = *(u8 *) &v9->mUnk_00 + (b24.mUnk_04 >> 0xc);
            }
            if (data_021174f0->mUnk_1c(v9, v23, v11) != 1) {
                return;
            }
            v34 = a0->mUnk_24;
            if (v34 != 0) {
                v34(data_021174f0, a1, v10);
            }
        }
        v10++;
    } while (v10 < a1->mUnk_00);
}

// non-matching: size: 4 bytes larger (0x264 vs 0x260); 54 words differ (first +0x14)
void func_0207bb28(s32 *a0) {
    struct Unk0207bb28Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    u16 v5;
    s32 v6;
    s16 v7;
    s32 v8;
    s32 v9;
    u16 v10;
    s32 v11;
    u32 v12;
    s32 v13;
    u32 v14;
    s32 v15;
    struct Unk0207bb28Z *v16;
    struct Unk0207bb28Z *v17;
    s32 v18;
    s32 v19;
    s32 v20;
    struct Unk0207a688B *v21;
    struct Unk0207a688B *v22;
    s32 v23;
    s32 v24;
    s32 v25;

    G3_LoadMtx43(data_021174f0->mUnk_40);
    v1 = (struct Unk0207bb28Z *) data_021174f0;
    if (v1->mUnk_24 != 0) {
        v2 = *a0 & 0xc000c000;
        if (func_0207b950((struct Unk0202e848 *) v1) != 0) {
            v3 = (u32) (*a0 << 7) >> 0x17;
            v4 = ((struct Unk0207bb28X *) data_02084d0c)[(v2 & 0xc000) >> 0xe].mUnk_00[(u32) (v2 & 0xc0000000) >> 0x1e];
            if (v3 > 0xff) {
                v3 = (s16) (v3 | 0xff00);
            }
            v5 = -(v3 + v4);
        } else {
            v6 = (u32) (*a0 << 7) >> 0x17;
            if (v6 > 0xff) {
                v6 = (s16) (v6 | 0xff00);
            }
            v5 = v6;
        }
        v7 = v5;
        if (func_0207b93c(data_021174f0) != 0) {
            v8 = *(u8 *) &*a0;
            v9 = ((struct Unk0207bb28Y *) data_02084cf4)[(v2 & 0xc000) >> 0xe].mUnk_00[(u32) (v2 & 0xc0000000) >> 0x1e];
            if (v8 > 0x7f) {
                v8 = (s16) (v8 | 0xff00);
            }
            v10 = -(v8 + v9);
        } else {
            v11 = *(u8 *) &*a0;
            if (v11 > 0x7f) {
                v11 = (s16) (v11 | 0xff00);
            }
            v10 = v11;
        }
        v12 = *a0 << 3;
        v13 = func_0207b950(data_021174f0) ^ (v12 >> 0x1f);
        v14 = *a0 << 2;
        v15 = func_0207b93c(data_021174f0) ^ (v14 >> 0x1f);
        *a0 = *a0 & ~0x10000000;
        *a0 = *a0 | (v13 << 0x1c);
        *a0 = *a0 & ~0x20000000;
        *a0 = *a0 | (v15 << 0x1d);
        v16 = (struct Unk0207bb28Z *) data_021174f0;
        func_0207a3a8(v7, (s16) v10, -1, a0, (struct Unk0207a688B *) (v16->mUnk_08 + 0xc), v16->mUnk_14, v16->mUnk_18);
        return;
    }
    v17 = (struct Unk0207bb28Z *) data_021174f0;
    v18 = v17->mUnk_08;
    v19 = (u32) (*a0 << 7) >> 0x17;
    if (v19 > 0xff) {
        v19 = (v19 | 0xff00) << 0x10;
    }
    v20 = *(u8 *) &*a0;
    v21 = (struct Unk0207a688B *) (v18 + 0xc);
    if (v19 > 0xff) {
        v19 >>= 0x10;
    }
    v22 = v21;
    v23 = v17->mUnk_14;
    if (v20 > 0x7f) {
        v20 = (v20 | 0xff00) << 0x10;
    }
    v24 = v23;
    v25 = v17->mUnk_18;
    if (v20 > 0x7f) {
        v20 >>= 0x10;
    }
    func_0207a3a8(v19, v20, -1, a0, v22, v24, v25);
}

// non-matching: regs, order: 14 words differ (first +0x18)
void func_0207ba54(struct Unk0202e848B *a0, struct Unk0207bd88X *a1) {
    s32 *v1;
    u16 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = (s32 *) (*(s32 *) ((u8 *) &data_021174f0) + 0x38);
    v2 = 0;
    if ((u32) * (u16 *) ((u8 *) a1) <= 0) {
        return;
    }
    do {
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_021174f0) + 0x30) = 1;
        v3 = *(s32 *) ((u8 *) a1 + 4);
        v4 = v3 + v2 * 6;
        *(u16 *) ((u8 *) v1) = *(u16 *) ((u8 *) v3 + v2 * 6);
        *(u16 *) ((u8 *) v1 + 2) = *(u16 *) ((u8 *) v4 + 2);
        *(u16 *) ((u8 *) v1 + 4) = *(u16 *) ((u8 *) v4 + 4);
        v5 = *(s32 *) ((u8 *) a0 + 0x20);
        if (v5 != 0) {
            ((s32(*)()) v5)(*(s32 *) ((u8 *) &data_021174f0), a1, v2);
        }
        if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_021174f0) + 0x30) != 0) {
            func_0207bb28(v1);
        }
        v6 = *(s32 *) ((u8 *) a0 + 0x24);
        if (v6 != 0) {
            ((s32(*)()) v6)(*(s32 *) ((u8 *) &data_021174f0), a1, v2);
        }
        v2++;
    } while (v2 < (u32) * (u16 *) ((u8 *) a1));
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

void func_0207ba00(struct Unk0207ba00 *a0, u8 *a1, u8 *a2) {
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

// non-matching: regs, order: 8 words differ (first +0x3c)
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
        *(volatile s32 *) 0x4000440 = 0;
        *(volatile s32 *) 0x4000444 = 0;
        v2 = a0->mUnk_00;
        v3 = v2->mUnk_00.mUnk_04;
        *(volatile s32 *) 0x4000470 = -v2->mUnk_00.mUnk_00;
        *(volatile s32 *) 0x4000470 = -v3;
        *(volatile s32 *) 0x4000470 = 0;
        *(volatile s32 *) 0x4000440 = 1;
        v4 = data_021174f0->mUnk_08;
        v5 = func_02078888(v4, 0) == 0 ? 0 : func_020788a0(v4, 0);
        a0->mUnk_14 = v5;
        v6 = data_021174f0->mUnk_0c;
        v7 = func_02078834(v6, 0) == 0 ? 0 : func_02078850(v6, 0);
        a0->mUnk_18 = v7;
        return;
    }
    v8 = a0->mUnk_08;
    v9 = func_02078888(v8, v1) == 0 ? 0 : func_020788a0(v8, v1) >> ((v8->mUnk_20 & 0x700000) >> 0x14) + 5;
    data_021174f0->mUnk_10 = v9;
}
