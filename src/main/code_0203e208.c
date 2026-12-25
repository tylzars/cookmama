#include "main/code_0203e208.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203d760.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0203edf4(void) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;

    func_0202f368();
    for (v1 = 0; v1 < 0xa; v1++) {
        v2 = v1 + 0xb;
        if (func_0202bdf4((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v2]) != 0) {
            v3 = func_0206eab8();
            v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
            if ((u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x1e) >> 0x10) == 0) {
                func_0202bfe4((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v2], 6);
                v4 = func_0206eab8();
                v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
                (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_00[v2]->mUnk_06 =
                    (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x26;
            }
        }
    }
}

// non-matching: regs, order: 32 words differ (first +0x18)
s32 func_0203ed34(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = *(s32 *) ((u8 *) data_0210ddc4 + 0x28);
    v2 = a0 - *(s16 *) ((u8 *) v1 + 6);
    v3 = (s16) *
         (s16 *) ((u8 *) data_0207c53c + ((FX_Atan2Idx(a1 - *(s16 *) ((u8 *) v1 + 8) << 1, v2) >> 4 << 1) + 1 << 1)) *
         0x30;
    v4 = a1 - *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210ddc4 + 0x28) + 8);
    v5 = (s16) * (s16 *) ((u8 *) data_0207c53c + (FX_Atan2Idx(v4, v2) >> 4 << 2)) * 0x18;
    v6 = v5 / 0x1000;
    v7 = v3 / 0x1000;
    return v2 * v2 + v4 * v4 < v7 * v7 + v6 * v6;
}

void func_0203ec70(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 9) {
        v2 = 8;
    }
    data_0210db50 = v2;
    if (v2 == 0 || v2 == 4) {
        data_0210db50 = 8;
    }
    func_0203eb8c();
    func_0203eaa0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0203e9b4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203ec34;
    func_0202c1a0(1);
}

void func_0203ec34(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0xf; v1++) {
        data_0210db6c.mUnk_00[v1] = 0;
    }
    func_0203ea6c();
}

s32 func_0203eb8c(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0203eb8cZ *) ((u8 *) b4) = *(struct Unk0203eb8cZ *) ((u8 *) data_02082708);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b77e8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0xf8 vs 0xec); 25 words differ (first +0x14)
void func_0203eaa0(void) {
    struct Unk02082740 *v1;
    struct Unk020379c8 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk020379c8 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];

    v1 = &data_02082740;
    v2 = &b0;
    for (v3 = 0xc; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v4 = v1->mUnk_00.mUnk_04;
    v5 = data_0210db50 * 6;
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    v2->mUnk_00.mUnk_04 = v4;
    func_020379c8((struct Unk020379c8 *) b40, 0x18, *(s16 *) ((u8 *) data_020b77b2 + v5));
    func_020379c8(&b0, 0x18, data_020b77b4[data_0210db50].mUnk_00);
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_0210dba8);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210dc10);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0210dce0);
    func_0202e0b8((struct Unk020226d0 *) b160, (struct Unk020d34c4 *) data_0210dd48);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210dc78);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0203ea6c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210dba8;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0203e9b4(void) {
    struct Unk0203e9b4Z *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_2c = ((struct Unk020b77b0 *) data_020b77b0)[data_0210db50].mUnk_00 << 2;
    v1->mUnk_2e = 0;
    func_0203e904();
    func_0203e768();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    if (((struct Unk020b77b0 *) data_020b77b0)[data_0210db50].mUnk_00 == 1) {
        func_02038394(0x384);
    } else {
        func_02038394(0x5dc);
    }
    func_0206d550(9, v1->mUnk_2c);
    v1->mUnk_00 = (s32(*)()) func_0203e984;
}

void func_0203e984(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0203e42c;
}

struct Unk0210bc6c *func_0203e904(void) {
    s32 v1;
    struct Unk0210bc6c *v2;

    func_02019b4c(data_0210dd48);
    for (v1 = 0; v1 < 8; v1++) {
        ((s32 *) &data_0210db6c)[v1] = (s32) func_0202b024(4, &data_0210dc78, 4, -1, 0);
        v2 = func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210db6c)[v1], -0x32, -0x50, 0);
    }
    return v2;
}

void func_0203e768(void) {
    struct Unk0210bc6c *v6;
    struct Unk0203e42cV *v9;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v1;
    s32 v3;
    s32 v7;
    s32 v8;
    s32 v2;

    v1 = func_0202b024(1, &data_0210dba8, 0, -1, 0);
    data_0210db6c.mUnk_38 = v1;
    func_0202b014(v1, 0x80, 0x60, 0xa);
    for (v2 = 0; v2 < 6; v2++) {
        v3 = v2 + 8;
        data_0210db6c.mUnk_00[v3] = func_0202b024(1, &data_0210dba8, -1, 0, 0);
        func_0202b014(data_0210db6c.mUnk_00[v3], -0x32, 0x60, 4);
    }
    v4 = func_0202b024(1, &data_0210dc10, 4, -1, 0);
    v5 = ((struct Unk0203e768Y *) data_020b77b0)[data_0210db50].mUnk_00;
    (*(struct Unk0203e42cV *) data_0210db54).mUnk_00 = v4;
    if (v5 == 2) {
        func_0202b014(v4, 0x80, 0x42, 5);
        v6 = func_0202b024(1, &data_0210dc10, 0x24, -1, 0);
        *(s32 *) ((u8 *) data_0210db54 + 0xc) = (s32) v6;
        func_0202b014(v6, 0x80, 0x7e, 5);
    } else {
        func_0202b014(v4, 0x80, 0x60, 5);
    }
    v7 = ((struct Unk0203e768Y *) data_020b77b0)[data_0210db50].mUnk_00;
    v8 = 0;
    if (v7 <= 0) {
        return;
    }
    v9 = data_0210db54;
    do {
        v9->mUnk_08 = 0;
        v8++;
        v9->mUnk_04 = 0;
        v9++;
    } while (v8 < v7);
}

// non-matching: size: 8 bytes larger (0x344 vs 0x33c); 57 words differ (first +0xa8)
void func_0203e42c(void) {
    struct Unk0203e42cY *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s16 v5;
    struct Unk0203e42cV *v6;
    s32 *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s16 v20;
    struct Unk0203e42cU *v21;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_24 == v1->mUnk_2c || func_02038374() == 2) {
        if (v1->mUnk_2e != 0) {
            return;
        }
        v3 = v1->mUnk_24;
        if (v3 == v1->mUnk_2c) {
            v4 = 0;
        } else if (v3 > 1) {
            v4 = 1;
        } else {
            v4 = 2;
        }
        func_0203773c(v4);
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0203e040;
        return;
    }
    v5 = 0;
    if (data_020b77b0[data_0210db50].mUnk_00 > 0) {
        v6 = data_0210db54;
        v7 = &v1->mUnk_1c;
        do {
            if (func_0202acbc(v6->mUnk_00, 0) != 0 && (v1->mUnk_1c & 4) == 0 && v6->mUnk_08 == 0) {
                v1->mUnk_20 = 0;
                v1->mUnk_2a = v2->mUnk_00;
                *v7 = *v7 | 4;
                v1->mUnk_28 = v5;
            }
            v6++;
            v5++;
        } while (v5 < data_020b77b0[data_0210db50].mUnk_00);
    }
    v8 = v1->mUnk_1c;
    if ((v8 & 4) == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_1c = v8 & 0xfffb;
        return;
    }
    v9 = (s16) v1->mUnk_28 * 0xc;
    if (*(s16 *) ((u8 *) data_0210db5c + v9) != 0) {
        return;
    }
    v10 = v1->mUnk_2a;
    v11 = v2->mUnk_00;
    if (v11 > v10 - 5 || (*(struct Unk0203e42cZ **) ((u8 *) data_0210db54 + v9))->mUnk_06 < 0x80) {
        if (v10 + 5 > v11) {
            return;
        }
        if ((*(struct Unk0203e42cZ **) ((u8 *) data_0210db54 + v9))->mUnk_06 > 0x80) {
            return;
        }
    }
    v1->mUnk_1c = v1->mUnk_1c & 0xfffb;
    v12 = v1->mUnk_28;
    v13 = v1->mUnk_2a - 5;
    v14 = v2->mUnk_00;
    if (v14 <= v13) {
        v9 = 1;
    }
    if (v14 > v13) {
        v9 = 0;
    }
    data_0210db5a[(s16) v12].mUnk_00 = v9;
    v15 = v1->mUnk_28;
    if (v15 == 0) {
        v12 = 0;
    }
    v16 = data_0210db54[(s16) v15].mUnk_00;
    if (v15 != 0) {
        v12 = 8;
    }
    v17 = v16->mUnk_06;
    if (v17 <= 0x76) {
        v20 = v12 + (data_0210db58[(s16) v15].mUnk_00 + 4);
    } else if (v17 <= 0x8a) {
        v18 = v1->mUnk_2a - 5;
        v19 = v2->mUnk_00;
        if (v19 <= v18) {
            v20 = v12 + (data_0210db58[(s16) v15].mUnk_00 + 4);
        } else {
            v20 = v12 + data_0210db58[(s16) v15].mUnk_00;
        }
    } else {
        v20 = v12 + data_0210db58[(s16) v15].mUnk_00;
    }
    func_0202bfe4(v16, v20);
    data_0210db5c[(s16) v1->mUnk_28].mUnk_00 = 1;
    func_0202ec14(0x34);
    v1->mUnk_2e = v1->mUnk_2e + 1;
    v21 = (struct Unk0203e42cU *) func_0202f564((s32(*)()) func_0203e208, 0x15);
    v21->mUnk_24 = v1->mUnk_28;
    v21->mUnk_1c = 0;
    v21->mUnk_20 = &v1->mUnk_24;
    v21->mUnk_26 = v1->mUnk_2c;
    v21->mUnk_2c = &v1->mUnk_2e;
}

// non-matching: size: 4 bytes smaller (0x220 vs 0x224); 42 words differ (first +0x34)
void func_0203e208(void) {
    struct Unk0203e208X *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0203e208Z *v7;
    struct Unk0203e208Y **v8;
    s32 v9;
    s16 *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk021139dc *v16;
    u32 v17;
    struct Unk021139dc *v18;
    struct Unk0203e208Y *v19;
    s32 *v20;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    v3 = v2 * 0xc;
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v4 = *(s16 *) ((u8 *) data_0210db5a + v3);
    v5 = v3;
    if (v4 == 1) {
        v6 = -1;
    }
    v7 = *(struct Unk0203e208Z **) ((u8 *) data_0210db54 + v5);
    v8 = (struct Unk0203e208Y **) ((u8 *) data_0210db54 + v5);
    v9 = v7->mUnk_06;
    if (v4 != 1) {
        v6 = 1;
    }
    v7->mUnk_06 = v9 + v6;
    if (v1->mUnk_1c <= 0x1e) {
        return;
    }
    v1->mUnk_1c = 0;
    ((struct Unk0210db58 *) data_0210db58)[v2].mUnk_00 = ((struct Unk0210db58 *) data_0210db58)[v2].mUnk_00 + 1;
    v10 = v1->mUnk_2c;
    *v10 = *v10 - 1;
    if (((struct Unk0210db58 *) data_0210db58)[v2].mUnk_00 < 4) {
        v11 = v2 * 6;
        v12 = (v2 + 1) * 6;
        v13 = v11 / 2;
        v14 = v12 / 2;
        while (v13 < v14) {
            v15 = v13 + 8;
            func_0202bfe4(data_0210db6c.mUnk_00[v15], 0);
            v16 = func_0206eab8();
            v16->mUnk_00 = v16->mUnk_04 * v16->mUnk_00 + v16->mUnk_08;
            v17 = (u16) (v16->mUnk_00 >> 0x10 >> 0xb) << 0x10;
            v18 = func_0206eab8();
            v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
            v19 = *v8;
            func_0202b014(data_0210db6c.mUnk_00[v15], (s16) (v19->mUnk_06 - 0x10 + (v17 >> 0x10)),
                          (s16) (v19->mUnk_08 - 0x10 + (u16) (v18->mUnk_00 >> 0x10 >> 0xb)), 2);
            v13++;
        }
        *(u16 *) ((u8 *) data_0210db5c + v3) = 0;
        v1->mUnk_10 = 1;
        return;
    }
    if (*v1->mUnk_20 < v1->mUnk_26) {
        if (func_02038374() != 2) {
            func_0206ce88();
        }
        v20 = v1->mUnk_20;
        *v20 = *v20 + 1;
    }
    v1->mUnk_28 = *v1->mUnk_20;
    (*v8)->mUnk_0a = 0;
    v1->mUnk_00 = (s32(*)()) func_0203e074;
}
