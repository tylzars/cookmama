#include "code_02079b5c.h"
#include "code_0200c800.h"
#include "code_0207795c.h"
#include "code_02078b2c.h"
#include "code_02078f20.h"
#include "main/code_0202dfd8.h"

static inline struct Unk0207bd88T *func_02079b5c_inline(void) {
    struct Unk0207bd88T *v1;
    s32 v2;

    if (data_02116548 == 0) {
        return &data_021166d4[data_02116550];
    }
    v1 = data_020c2b18;
    v2 = data_021166e8[data_02116550].mUnk_00;
    v1->mUnk_10 = data_021166e4[data_02116550].mUnk_00;
    v1->mUnk_14 = v2;
    return v1;
}

// non-matching: size, frame: 28 bytes larger (0xe4 vs 0xc8); 44 words differ (first +0x0)
void func_0207a178(void) {
    s32 v1;
    struct Unk0207bd88T *v3;
    struct Unk0207bd88T *v11;

    if (data_02116548 != 0) {
        v1 = data_02116550;
        data_021166e4[v1].mUnk_00 = 0;
        data_021166e8[v1].mUnk_00 = 0;
    } else {
        v3 = &data_021166d4[data_02116550];
        v3->mUnk_00 = (void *) 0x1000;
        v3->mUnk_04 = 0;
        v3->mUnk_08 = 0;
        v3->mUnk_0c = 0x1000;
        v3->mUnk_10 = 0;
        v3->mUnk_14 = 0;
        v1 = data_02116550;
        v11 = &data_021169d4[v1];
        v11->mUnk_00 = v3->mUnk_00;
        v11->mUnk_04 = v3->mUnk_04;
        v11->mUnk_08 = v3->mUnk_08;
        v11->mUnk_0c = v3->mUnk_0c;
        *(struct Unk0207a178Z *) &v11->mUnk_10 = *(struct Unk0207a178Z *) &v3->mUnk_10;
    }
    data_02116554[v1] = 0;
}

// non-matching: size: 12 bytes larger (0x184 vs 0x178); 31 words differ (first +0x4c)
void func_0207a000(void) {
    s32 v1;
    struct Unk021165d4 *v2;
    s32 v3;
    u32 v4;
    s32 v5;
    s32 v6;
    struct Unk02116cd4 *v7;
    struct Unk0207bd88T *v8;
    s32 v9;
    s32 v10;
    struct Unk021165d4 *v11;

    v1 = 1;
    v2 = &data_021165d4[(u16) data_02116550];
    v3 = v2->mUnk_04;
    if (v3 != 1 && v3 != 2) {
        v1 = 0;
    }
    if (v1 == 0) {
        return;
    }
    v4 = data_02116540;
    if (v4 < 0x1f) {
        data_02116540 = v4 + 1;
    }
    v5 = v2->mUnk_02;
    v2->mUnk_00 = v4;
    MIi_CpuClearFast(-1, data_02116cd4[v4].mUnk_10, 0x10);
    v6 = data_02116550;
    v7 = &data_02116cd4[data_021165d4[(u16) v6].mUnk_00];
    if (data_02116548 == 0) {
        v8 = &data_021169d4[v6];
    } else {
        v8 = data_020c2b18;
        v9 = data_021166e8[v6].mUnk_00;
        v8->mUnk_10 = data_021166e4[v6].mUnk_00;
        v8->mUnk_14 = v9;
    }
    v7->mUnk_00.mUnk_00 = (s32) v8->mUnk_00;
    v7->mUnk_00.mUnk_04 = v8->mUnk_04;
    v7->mUnk_00.mUnk_08 = v8->mUnk_08;
    v7->mUnk_00.mUnk_0c = v8->mUnk_0c;
    v10 = (u16) data_02116550;
    if (v10 < 0) {
        return;
    }
    do {
        v11 = &data_021165d4[v10];
        if (v5 != v11->mUnk_02) {
            return;
        }
        v11->mUnk_04 = 3;
        data_021165d4[v10].mUnk_00 = v4;
        v10--;
    } while (v10 >= 0);
}

// non-matching: size: 8 bytes larger (0x144 vs 0x13c); 21 words differ (first +0x30)
void func_02079ec4(struct Unk0202e848 *a0, s32 a1) {
    struct Unk0202e848B *v1;
    struct Unk0207bd88T *v2;

    v1 = data_0211654c->mUnk_74;
    if (v1->mUnk_34 != 0) {
        v2 = func_02079b5c_inline();
        if (v1->mUnk_34(a1, v2, v1) == 0) {
            a0->mUnk_30 = 0;
            return;
        }
        a0->mUnk_30 = 1;
    }
    if (v1->mUnk_38 == 0) {
        return;
    }
    v2 = func_02079b5c_inline();
    v1->mUnk_38(data_0211654c, v1, a1, v2);
}

// non-matching: size: 4 bytes larger (0xa4 vs 0xa0); 9 words differ (first +0x30)
void func_02079e24(s32 a0, s32 a1) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    struct Unk0207bd88T *v3;

    v1 = data_0211654c;
    v2 = v1->mUnk_74;
    if (v2->mUnk_3c == 0) {
        return;
    }
    v3 = func_02079b5c_inline();
    v2->mUnk_3c(v1, v2, a1, v3);
}

// non-matching: size: 8 bytes smaller (0x208 vs 0x210); 30 words differ (first +0x64)
void func_02079c14(struct Unk02079c14 *a0, s32 a1, s32 a2) {
    struct Unk02079c14B *v1;
    u16 *v2;
    struct Unk0202e848 *v3;
    struct Unk0202e848 *v4;
    struct Unk0202e848 *v5;
    s32 v6;
    struct Unk0202e848 *v7;
    struct Unk0202e848 *v8;
    s32 v9;
    struct Unk0202e848 *v10;
    struct Unk0202e848B *v11;
    struct Unk0207bd88T *v12;

    v1 = &a0->mUnk_38;
    v2 = func_02078b38(data_0211654c);
    if (v2 != 0) {
        v1->mUnk_04 =
            (v1->mUnk_04 & ~0xf000) | (func_020780b0(v2, (u16) ((*(u16 *) &v1->mUnk_04 & 0xf000) >> 0xc)) & 0xf) << 0xc;
    }
    v3 = data_0211654c;
    if (v3->mUnk_84 != 0) {
        if ((v3->mUnk_84 & 1) != 0) {
            v1->mUnk_04 = (v1->mUnk_04 & ~0xc00) | (v3->mUnk_88 & 3) << 0xa;
        }
        v4 = data_0211654c;
        if ((v4->mUnk_84 & 2) != 0) {
            v1->mUnk_04 = (v1->mUnk_04 & ~0xf000) | (v4->mUnk_8a & 0xf) << 0xc;
        }
        v5 = data_0211654c;
        if ((v5->mUnk_84 & 0x10) != 0) {
            v6 = v1->mUnk_04;
            v1->mUnk_04 = (v6 & ~0xf000) | ((v5->mUnk_94 + ((u32) (v6 << 0x10) >> 0x1c)) & 0xf & 0xf) << 0xc;
        }
        v7 = data_0211654c;
        if ((v7->mUnk_84 & 4) != 0) {
            if (v7->mUnk_90 != 0) {
                v1->mUnk_00 = v1->mUnk_00 | 0x1000;
            } else {
                v1->mUnk_00 = v1->mUnk_00 & ~0x1000;
            }
        }
        v8 = data_0211654c;
        if ((v8->mUnk_84 & 8) != 0) {
            v9 = *(u16 *) &v1->mUnk_04;
            v1->mUnk_00 = (v1->mUnk_00 & ~0xc00) | (v8->mUnk_8c << 0xa);
            *(u16 *) &v1->mUnk_04 = (*(u16 *) &v1->mUnk_04 & ~0xf000) | (v9 & 0xf000) >> 0xc << 0xc;
        }
    }
    v10 = data_0211654c;
    v11 = v10->mUnk_74;
    if (v11->mUnk_40 == 0) {
        return;
    }
    v12 = func_02079b5c_inline();
    v11->mUnk_40(v10, v11, a1, a2, v12);
}

// non-matching: size: 4 bytes larger (0xbc vs 0xb8); 14 words differ (first +0x3c)
void func_02079b5c(s32 a0, s32 a1, s32 a2) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    struct Unk0207bd88T *v3;

    v1 = data_0211654c;
    v2 = v1->mUnk_74;
    if (v2->mUnk_44 == 0) {
        return;
    }
    v3 = func_02079b5c_inline();
    v2->mUnk_44(v1, v2, a1, a2, v3);
}
