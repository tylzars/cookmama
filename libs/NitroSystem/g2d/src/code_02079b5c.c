#include "code_02079b5c.h"
#include "code_0200c800.h"
#include "code_0207795c.h"
#include "code_02078b2c.h"
#include "code_02078f20.h"
#include "main/code_0202dfd8.h"

static inline struct Unk0207bd88T *func_02079b5c_inline(void) {
    if (data_02116548 != 0) {
        data_020c2b18[0].mUnk_10 = data_021166d4[data_02116550].mUnk_10;
        data_020c2b18[0].mUnk_14 = data_021166d4[data_02116550].mUnk_14;
        return data_020c2b18;
    }
    return &data_021166d4[data_02116550];
}

static inline s32 func_02079c14_inline(const struct Unk0202e848 *a0, enum Unk0202e848_84 a1) {
    return a0->mUnk_84 & a1;
}

static inline s32 func_02079c14_inline2(const struct Unk02079c14B *a0) {
    return (a0->mUnk_04.h & 0xf000) >> 0xc;
}

static inline void func_02079c14_inline3(struct Unk02079c14B *a0, enum Unk0202e848_8c a1, s32 a2) {
    a0->mUnk_00 = (a0->mUnk_00 & ~0xc00) | (a1 << 0xa);
    a0->mUnk_04.h = (a0->mUnk_04.h & ~0xf000) | (a2 << 0xc);
}

void func_0207a240(const struct Unk0207bd88T *a0, const struct Unk0207bd88T *a1, struct Unk0207bd88T *a2) {
    struct Unk0207bd88T b0;
    struct Unk0207bd88T *v1;

    v1 = a2;
    if (a2 == a1) {
        v1 = &b0;
    }
    v1->mUnk_00 = ((s64) a0->mUnk_00 * a1->mUnk_00 + (s64) a0->mUnk_04 * a1->mUnk_08) >> 12;
    v1->mUnk_04 = ((s64) a0->mUnk_00 * a1->mUnk_04 + (s64) a0->mUnk_04 * a1->mUnk_0c) >> 12;
    v1->mUnk_08 = ((s64) a0->mUnk_08 * a1->mUnk_00 + (s64) a0->mUnk_0c * a1->mUnk_08) >> 12;
    v1->mUnk_0c = ((s64) a0->mUnk_08 * a1->mUnk_04 + (s64) a0->mUnk_0c * a1->mUnk_0c) >> 12;
    v1->mUnk_10 = (s32) (((s64) a0->mUnk_10 * a1->mUnk_00 + (s64) a0->mUnk_14 * a1->mUnk_08) >> 12) + a1->mUnk_10;
    v1->mUnk_14 = (s32) (((s64) a0->mUnk_10 * a1->mUnk_04 + (s64) a0->mUnk_14 * a1->mUnk_0c) >> 12) + a1->mUnk_14;
    if (v1 == &b0) {
        *a2 = b0;
    }
}

void func_0207a178(void) {
    struct Unk0207bd88T *v1;

    if (data_02116548 != 0) {
        data_021166d4[data_02116550].mUnk_10 = 0;
        data_021166d4[data_02116550].mUnk_14 = 0;
    } else {
        v1 = &data_021166d4[data_02116550];
        v1->mUnk_00 = 0x1000;
        v1->mUnk_04 = 0;
        v1->mUnk_08 = 0;
        v1->mUnk_0c = 0x1000;
        v1->mUnk_10 = 0;
        v1->mUnk_14 = 0;
        data_021169d4[data_02116550] = *v1;
    }
    data_02116554[data_02116550] = 0;
}

void func_0207a000(void) {
    s32 v1;
    struct Unk021165d4 *v2;
    s32 v3;
    u16 v5;
    u16 v4;
    struct Unk02116cd4 *v7;
    struct Unk0207bd88T *v8;
    s32 v10;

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
    v7 = &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
    if (data_02116548 != 0) {
        data_020c2b18[0].mUnk_10 = data_021166d4[data_02116550].mUnk_10;
        data_020c2b18[0].mUnk_14 = data_021166d4[data_02116550].mUnk_14;
        v8 = data_020c2b18;
    } else {
        v8 = &data_021169d4[data_02116550];
    }
    v7->mUnk_00.mUnk_00 = (s32) v8->mUnk_00;
    v7->mUnk_00.mUnk_04 = v8->mUnk_04;
    v7->mUnk_00.mUnk_08 = v8->mUnk_08;
    v7->mUnk_00.mUnk_0c = v8->mUnk_0c;
    for (v10 = (u16) data_02116550; v10 >= 0; v10--) {
        if (v5 != data_021165d4[v10].mUnk_02) {
            break;
        }
        data_021165d4[v10].mUnk_04 = 3;
        data_021165d4[v10].mUnk_00 = v4;
    }
}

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

void func_02079c14(struct Unk02079c14 *a0, s32 a1, s32 a2) {
    struct Unk02079c14B *v1;
    u16 *v2;
    struct Unk0202e848 *v3;
    struct Unk0202e848B *v4;
    struct Unk0207bd88T *v5;

    v1 = &a0->mUnk_38;
    v2 = func_02078b38(data_0211654c);
    if (v2 != 0) {
        v1->mUnk_04.b.mUnk_0c = func_020780b0(v2, (u16) func_02079c14_inline2(v1));
    }
    if (data_0211654c->mUnk_84 != UNK0202E848_84_0) {
        if (func_02079c14_inline(data_0211654c, UNK0202E848_84_1)) {
            v1->mUnk_04.b.mUnk_0a = data_0211654c->mUnk_88;
        }
        if (func_02079c14_inline(data_0211654c, UNK0202E848_84_2)) {
            v1->mUnk_04.b.mUnk_0c = data_0211654c->mUnk_8a;
        }
        if (func_02079c14_inline(data_0211654c, UNK0202E848_84_10)) {
            v1->mUnk_04.b.mUnk_0c = (v1->mUnk_04.b.mUnk_0c + data_0211654c->mUnk_94) & 0xf;
        }
        if (func_02079c14_inline(data_0211654c, UNK0202E848_84_4)) {
            if (data_0211654c->mUnk_90 != 0) {
                v1->mUnk_00 |= 0x1000;
            } else {
                v1->mUnk_00 &= ~0x1000;
            }
        }
        if (func_02079c14_inline(data_0211654c, UNK0202E848_84_8)) {
            func_02079c14_inline3(v1, data_0211654c->mUnk_8c, func_02079c14_inline2(v1));
        }
    }
    v3 = data_0211654c;
    v4 = v3->mUnk_74;
    if (v4->mUnk_40 == 0) {
        return;
    }
    v5 = func_02079b5c_inline();
    v4->mUnk_40(v3, v4, a1, a2, v5);
}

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
