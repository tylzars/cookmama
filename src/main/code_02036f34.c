#include "main/code_02036f34.h"
#include "cell_data_unpack.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_020365a4.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_020379c8(struct Unk020379c8 *a0, s32 a1, s32 a2) {
    s32 v1;
    u8 *v2;
    u8 *v3;
    u8 *v4;
    u8 *v5;
    u8 *v6;

    v1 = a1;
    if (a2 < 0) {
        return;
    }
    v2 = (u8 *) a0->mUnk_00.mUnk_08;
    if (a2 < 0xa) {
        v1++;
    }
    if (v2 != 0) {
        if (!func_02053788(v2, data_020b5df4)) {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_08 + v1), (char *) data_020b5df8, a2);
        } else {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_08 + v1), (char *) data_020b5e00, a2);
        }
    }
    v3 = (u8 *) a0->mUnk_00.mUnk_04;
    if (v3 != 0) {
        if (!func_02053788(v3, data_020b5e0c)) {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_04 + v1), (char *) data_020b5e10, a2);
        } else {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_04 + v1), (char *) data_020b5e18, a2);
        }
    }
    v4 = (u8 *) a0->mUnk_00.mUnk_0c;
    if (v4 != 0) {
        if (!func_02053788(v4, data_020b5e24)) {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_0c + v1), (char *) data_020b5e28, a2);
        } else {
            OS_SPrintf((char *) (a0->mUnk_00.mUnk_0c + v1), (char *) data_020b5e30, a2);
        }
    }
    v5 = (u8 *) a0->mUnk_10;
    if (v5 != 0) {
        if (!func_02053788(v5, data_020b5e3c)) {
            OS_SPrintf((char *) (a0->mUnk_10 + v1), (char *) data_020b5e40, a2);
        } else {
            OS_SPrintf((char *) (a0->mUnk_10 + v1), (char *) data_020b5e48, a2);
        }
    }
    v6 = (u8 *) a0->mUnk_14;
    if (v6 == 0) {
        return;
    }
    if (!func_02053788(v6, data_020b5e54)) {
        OS_SPrintf((char *) (a0->mUnk_14 + v1), (char *) data_020b5e58, a2);
        return;
    }
    OS_SPrintf((char *) (a0->mUnk_14 + v1), (char *) data_020b5e60, a2);
}

// non-matching: regs: 16 words differ (first +0x3c)
s32 func_020378e0(struct Unk0210bc6c *a0, s32 a1, s32 a2) {
    s32 v14;
    s32 v13;
    s16 v12;
    s32 v11;
    s16 v10;
    s32 v9;
    s32 v8;
    s32 v7;
    s32 v6;
    s32 v5;
    s32 v4;
    struct Unk0202bf38 *v3;
    struct Unk02076e58 *v2;
    struct Unk0211399c *v1;

    v1 = func_0206e770();
    if ((a0->mUnk_04 & 0x80) != 0) {
        v2 = (struct Unk02076e58 *) NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) a0->mUnk_20->mUnk_20, a0->mUnk_18);
        v3 = &v2->mUnk_08;
        v4 = v3->mUnk_04;
        v5 = v3->mUnk_06;
        v6 = v3->mUnk_02;
        v7 = v2->mUnk_08.mUnk_00 - v4;
        v8 = a0->mUnk_06;
        if (v7 < 0) {
            v7 = -v7;
        }
        v9 = v6 - v5;
        v10 = v8 + v4 + v7;
        v11 = a0->mUnk_08;
        if (v9 < 0) {
            v9 = -v9;
        }
        v12 = v11 + v5 + v9;
    } else {
        v10 = a0->mUnk_06;
        v12 = a0->mUnk_08;
    }
    v13 = v1->mUnk_00;
    if (v10 - a1 <= v13 && v13 <= v10 + a1) {
        v14 = v1->mUnk_02;
        if (v12 - a2 <= v14 && v14 <= v12 + a2 && v1->mUnk_04 == 1) {
            return 1;
        }
    }
    return 0;
}

// non-matching: size: 4 bytes smaller (0xc0 vs 0xc4); 7 words differ (first +0x40)
s32 func_0203781c(struct Unk0210bc6c *a0, s32 a1, s32 a2) {
    struct Unk021139ac *v1;
    s16 v2;
    s16 v3;
    struct Unk02076e58 *v4;
    s32 v5;
    s32 v6;

    v1 = func_0206e764();
    if ((a0->mUnk_04 & 0x80) == 0) {
        v2 = a0->mUnk_06;
        v3 = a0->mUnk_08;
    } else {
        v4 = (struct Unk02076e58 *) NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) a0->mUnk_20->mUnk_20, a0->mUnk_18);
        v2 = a0->mUnk_06 + v4->mUnk_08.mUnk_00;
        v3 = a0->mUnk_08 + v4->mUnk_08.mUnk_02;
    }
    v5 = v1->mUnk_00;
    if (v2 - a1 <= v5 && v5 <= v2 + a1) {
        v6 = v1->mUnk_02;
        if (v3 - a2 <= v6 && v6 <= v3 + a2 && v1->mUnk_04 == 1) {
            return 1;
        }
    }
    return 0;
}

// non-matching: size, frame: 8 bytes larger (0xdc vs 0xd4); 28 words differ (first +0x0)
void func_02037748(struct Unk0210bc6c **a0, s32 a1, s32 a2, s32 a3) {
    s32 v1;
    s32 *v2;
    s32 v3;
    s32 *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 *v10;
    s32 v11;
    s32 b0[50];

    v1 = 0;
    if (a1 > 0) {
        v2 = b0;
        do {
            v2[v1] = v1;
            v1++;
        } while (v1 < a1);
    }
    v3 = 0;
    if (a1 - 1 > 0) {
        v4 = b0;
        do {
            v5 = v3 + 1;
            while (v5 < a1) {
                v6 = v4[v5];
                v7 = v4[v3];
                v8 = v5 << 2;
                v5++;
                if (a0[a2 + v7]->mUnk_08 < a0[a2 + v6]->mUnk_08) {
                    v4[v3] = v6;
                    *(s32 *) ((u8 *) v4 + v8) = v7;
                }
            }
            v3++;
        } while (v3 < a1 - 1);
    }
    v9 = 0;
    if (a1 <= 0) {
        return;
    }
    v10 = b0;
    do {
        v11 = v10[v9];
        v9++;
        a0[a2 + v11]->mUnk_0a = a3;
        a3++;
    } while (v9 < a1);
}

void func_0203773c(s32 a0) {
    func_02019818(a0);
}

void func_02037694(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 3) {
        v2 = 2;
    }
    data_0210c0ac = v2;
    func_02037578();
    func_020374ac();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02037400, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02037620;
    func_0202c1a0(1);
}

// non-matching: size: 4 bytes larger (0x78 vs 0x74); 13 words differ (first +0x10)
void func_02037620(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    func_0202dd48();
    func_0202b0f0();
    v1 = 0;
    v2 = 0;
    do {
        ((s32 *) &data_0210c0b0)[v1] = v2;
        v1++;
    } while (v1 < 3);
    v3 = 0;
    do {
        ((s32 *) data_0210c344)[v2] = v3;
        v2++;
    } while (v2 < 0x168);
    do {
        ((s32 *) data_0210c0bc)[v3] = 0;
        v3++;
    } while (v3 < 0x12);
    func_02037478();
}

s32 func_02037578(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02037578Z *) ((u8 *) b4) = *(struct Unk02037578Z *) ((u8 *) data_02082070);
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_02038554();
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b5b40));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0xd0 vs 0xcc); 15 words differ (first +0x8)
void func_020374ac(void) {
    s32 v2;
    struct Unk020379c8 *v1;
    struct Unk020379c8 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020820a8.mUnk_00;
    }
    func_020379c8(&b0, 0x15, data_020b5914[data_0210c0ac].mUnk_00);
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_020b5916[data_0210c0ac].mUnk_00);
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_0210c1a4);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210c20c);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210c274);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210c2dc);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02037478(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210c1a4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

// non-matching: size: 4 bytes larger (0x7c vs 0x78); 11 words differ (first +0x8)
void func_02037400(void) {
    struct Unk02037400Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_30 = v2;
    v1->mUnk_34 = v2;
    v1->mUnk_38 = v2;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210c104 + v3) = 0;
    } while (v2 < 0x50);
    func_020373ac();
    func_020372f8();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x12c);
    v1->mUnk_00 = (s32(*)()) func_020373c0;
}

void func_020373c0(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202ec14(0x35);
    func_0202ec14(0x27);
    *v1 = (s32(*)()) func_02036f34;
}

s32 func_020373ac(void) {
    return func_02019b4c(data_0210c2dc);
}

void func_020372f8(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    void *v3;

    v1 = func_0202b024(1, &data_0210c20c, 2, -1, 1);
    data_0210c0b0.mUnk_00 = v1;
    func_0202b014(v1, 0x80, 0x60, 2);
    v2 = func_0202b024(1, &data_0210c1a4, 2, -1, 0);
    data_0210c0b0.mUnk_04 = v2;
    func_0202b014(v2, 0x80, 0x58, 0xa);
    v3 = func_0202b024(1, &data_0210c20c, -1, 2, 0);
    data_0210c0b0.mUnk_08 = v3;
    func_0202b014(v3, 0x80, 0x60, 3);
}

// non-matching: regs, sched: 85 words differ (first +0xc)
void func_02036f34(void) {
    struct Unk0210c0b0 *v40;
    s32 v39;
    s32 v38;
    struct Unk02036f34 *v37;
    struct Unk0210c0b0 *v36;
    s32 v35;
    s32 v34;
    s32 v33;
    s32 v32;
    s32 v31;
    struct Unk0207c53c *v30;
    s32 v29;
    s32 v28;
    s32 v27;
    s32 v26;
    s32 v25;
    s16 v24;
    s16 v23;
    s32 v22;
    s32 v21;
    s32 v20;
    s32 v19;
    struct Unk02036f34 *v18;
    struct Unk0210c0b0 *v17;
    s32 v16;
    s32 v15;
    struct Unk0207c53c *v14;
    s32 v13;
    s16 v12;
    s16 v11;
    s16 v10;
    s16 v9;
    s32 v8;
    s32 v7;
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    struct Unk0211399c *v2;
    struct Unk02036f34Z *v1;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = 0;
    if (func_0202acbc(data_0210c0b0.mUnk_00, v3) != 0 && (v1->mUnk_24 & 1) == 0) {
        v1->mUnk_2c = v2->mUnk_00;
        v1->mUnk_2e = v2->mUnk_02;
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if (v2->mUnk_04 != 1) {
        v4 = v1->mUnk_24;
        if ((v4 & 1) != 0) {
            v1->mUnk_24 = v4 & 0xfffe;
        }
    }
    if (func_02038374() == 2) {
        v5 = 0;
        do {
            v6 = data_0210c104[v5];
            v5++;
            if (v6 == 1) {
                v3++;
            }
        } while (v5 < 0x50);
        if (v3 >= 0x4f) {
            func_0203773c(0);
        } else if (v3 >= 0x28) {
            func_0203773c(1);
        } else {
            func_0203773c(2);
        }
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02036eb8;
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v7 = v2->mUnk_02;
    v8 = v2->mUnk_00;
    v9 = v7 - 0x58;
    v10 = v8 - 0x80;
    if (v10 * v10 + v9 * v9 < 0xe10) {
        v11 = v8;
        v12 = v7;
    } else {
        v13 = FX_Atan2Idx(v9, v10) >> 4 << 1;
        v14 = data_0207c53c;
        v15 = (s16) v14->mUnk_00[v13 + 1] * 0x3c;
        v16 = (s16) v14->mUnk_00[v13] * 0x3c;
        v11 = v15 / 0x1000 + 0x80;
        v12 = v16 / 0x1000 + 0x58;
    }
    v17 = &data_0210c0b0;
    v17->mUnk_00->mUnk_06 = v11;
    v17->mUnk_00->mUnk_08 = v12;
    v17->mUnk_08->mUnk_06 = v11;
    v17->mUnk_08->mUnk_08 = v12;
    v18 = v17->mUnk_00;
    v19 = v1->mUnk_2e;
    v20 = v18->mUnk_08;
    if (v19 < v20 + 6 && v19 > v20 - 6) {
        v21 = v18->mUnk_06;
        v22 = v1->mUnk_2c;
        if (v22 < v21 + 6 && v22 > v21 - 6) {
            return;
        }
    }
    v23 = v20 - v19;
    v24 = v18->mUnk_06 - v1->mUnk_2c;
    v25 = v24 * v24 + v23 * v23;
    v26 = FX_Atan2Idx(v23, v24);
    v27 = 1;
    v28 = v1->mUnk_2c;
    v29 = v1->mUnk_2e;
    if (v25 > 1) {
        v30 = data_0207c53c;
        v31 = v30->mUnk_00[(v26 >> 4 << 1) + 1];
        v32 = v30->mUnk_00[v26 >> 4 << 1];
        if (v25 > 1) {
            v33 = v31 * 6;
            v34 = v32 * 6;
            do {
                v1->mUnk_2c = v28 + v31 / 0x1000;
                v1->mUnk_2e = v29 + v32 / 0x1000;
                func_02036b74();
                v27 += 6;
                v31 += v33;
                v32 += v34;
            } while (v27 * v27 < v25);
        }
    }
    v35 = v1->mUnk_30;
    v36 = &data_0210c0b0;
    v36->mUnk_00->mUnk_0e = 0x1000 - (v35 << 0xc) / 0x168;
    v37 = v36->mUnk_00;
    v37->mUnk_0c = v37->mUnk_0e;
    if (v1->mUnk_30 >= 0x168) {
        v38 = 0;
        do {
            v39 = data_0210c104[v38];
            v38++;
            if (v39 == 1) {
                v3++;
            }
        } while (v38 < 0x50);
        if (v3 >= 0x4f) {
            func_0203773c(0);
        } else if (v3 >= 0x28) {
            func_0203773c(1);
        } else {
            func_0203773c(2);
        }
        v1->mUnk_24 = v1->mUnk_24 | 2;
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_02036eb8;
    }
    v40 = &data_0210c0b0;
    v1->mUnk_2c = v40->mUnk_00->mUnk_06;
    v1->mUnk_2e = v40->mUnk_00->mUnk_08;
}
