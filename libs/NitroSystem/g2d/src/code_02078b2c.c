#include "code_02078b2c.h"
#include "code_02000d1c.h"
#include "code_02079b5c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207b7cc.h"

// non-matching: size: 20 bytes smaller (0x3c vs 0x50); 11 words differ (first +0x0)
void func_02078ed0(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = data_02116550 <= 0;
    if (v1 != 0) {
        return;
    }
    v2 = data_02116550 - 1;
    v3 = data_020c2b10;
    data_02116550 = v2;
    if (v3 > v2) {
        data_020c2b10 = 0xfffe;
    }
}

// non-matching: regs: 6 words differ (first +0x6c)
void func_02078dc8(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    struct Unk0207bd88T *v2;
    struct Unk0207bd88T *v3;
    s32 v4;
    struct Unk02078dc8Z b0;

    if (data_02116548 != 0) {
        v1 = data_02116550;
        data_021166e4[v1].mUnk_00 = data_021166e4[v1].mUnk_00 + a0;
        data_021166e8[v1].mUnk_00 = data_021166e8[v1].mUnk_00 + a1;
        data_02116554[v1] = data_02116554[v1] + a2;
        return;
    }
    b0.mUnk_14 = a1;
    v2 = &data_021166d4[data_02116550];
    b0.mUnk_10 = a0;
    b0.mUnk_00 = 0x1000;
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = 0x1000;
    func_0207a240(&b0, v2, v2);
    v3 = &data_021169d4[data_02116550];
    func_0207a240(&b0, v3, v3);
    v4 = data_02116550;
    data_02116554[v4] = data_02116554[v4] + a2;
}

// non-matching: size: 4 bytes larger (0x15c vs 0x158); 34 words differ (first +0xc)
void func_02078c70(s32 a0, s32 a1) {
    struct Unk0207bd88T *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk021165d4 *v4;
    s32 v5;
    s32 v6;
    struct Unk02078c70Z b0;

    v1 = &data_021166d4[data_02116550];
    b0.mUnk_00 = a0;
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = a1;
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    func_0207a240(&b0, v1, v1);
    b0.mUnk_00 = func_02000d1c(a0);
    b0.mUnk_04 = 0;
    b0.mUnk_08 = 0;
    b0.mUnk_0c = func_02000d1c(a1);
    v2 = &data_021169d4[data_02116550];
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    func_0207a240(&b0, v2, v2);
    v3 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
    if (v3 == 0) {
        data_020c2b10 = data_02116550;
    }
    v4 = &data_021165d4[(u16) data_02116550];
    v5 = v4->mUnk_04;
    switch (v5) {
        case 0:
        case 2:
        case 3:
            v6 = data_02116544;
            data_02116544 = v6 + 1;
            v4->mUnk_02 = v6;
            v4->mUnk_04 = 1;
            break;
    }
}

// non-matching: size: 4 bytes larger (0x128 vs 0x124); 26 words differ (first +0xc)
void func_02078b4c(s32 a0, s32 a1) {
    struct Unk0207bd88T *v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    struct Unk021165d4 *v4;
    s32 v5;
    s32 v6;
    struct Unk02078b4cZ b0;

    b0.mUnk_00 = a1;
    b0.mUnk_0c = a1;
    v1 = &data_021166d4[data_02116550];
    b0.mUnk_04 = a0;
    b0.mUnk_08 = -a0;
    b0.mUnk_10 = 0;
    b0.mUnk_14 = 0;
    func_0207a240(&b0, v1, v1);
    v2 = &data_021169d4[data_02116550];
    func_0207a240(&b0, v2, v2);
    v3 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
    if (v3 == 0) {
        data_020c2b10 = data_02116550;
    }
    v4 = &data_021165d4[(u16) data_02116550];
    v5 = v4->mUnk_04;
    switch (v5) {
        case 0:
        case 2:
        case 3:
            v6 = data_02116544;
            data_02116544 = v6 + 1;
            v4->mUnk_02 = v6;
            v4->mUnk_04 = 1;
            break;
    }
}

void func_02078b40(struct Unk0207b900 *a0, s32 a1, s32 a2) {
    func_0207b900(a0, a1, a2);
}

u16 *func_02078b38(struct Unk0202e848 *a0) {
    return a0->mUnk_78;
}

void func_02078b2c(struct Unk0207ba00 *a0, u8 *a1, u8 *a2) {
    func_0207ba00(a0, a1, a2);
}
