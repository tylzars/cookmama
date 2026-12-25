#include "code_02079b5c.h"
#include "code_0200c800.h"
#include "code_0207795c.h"
#include "code_02078b2c.h"
#include "code_02078f20.h"
#include "main/code_0202dfd8.h"

// non-matching: size, frame: 36 bytes larger (0xec vs 0xc8); 46 words differ (first +0x0)
void func_0207a178(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    if (*(s32 *) ((u8 *) &data_02116548) != 0) {
        v1 = *(s32 *) ((u8 *) &data_02116550);
        *(s32 *) ((u8 *) data_021166e4 + v1 * 0x18) = 0;
        *(s32 *) ((u8 *) data_021166e8 + v1 * 0x18) = 0;
    } else {
        v2 = *(s32 *) ((u8 *) &data_02116550) * 0x18;
        *(s32 *) ((u8 *) data_021166d4 + v2) = 0x1000;
        v3 = v2 + (s32) data_021166d4;
        *(s32 *) ((u8 *) v3 + 4) = 0;
        *(s32 *) ((u8 *) v3 + 8) = 0;
        *(s32 *) ((u8 *) v3 + 0xc) = 0x1000;
        *(s32 *) ((u8 *) v3 + 0x10) = 0;
        *(s32 *) ((u8 *) v3 + 0x14) = 0;
        v1 = *(s32 *) ((u8 *) &data_02116550);
        v4 = v3;
        v5 = *(s32 *) ((u8 *) v4);
        v6 = *(s32 *) ((u8 *) v4 + 4);
        v7 = *(s32 *) ((u8 *) v4 + 8);
        v8 = *(s32 *) ((u8 *) v4 + 0xc);
        v9 = v4 + 0x10;
        v10 = v1 * 0x18 + (s32) data_021169d4;
        v11 = v10;
        *(s32 *) ((u8 *) v11) = v5;
        *(s32 *) ((u8 *) v11 + 4) = v6;
        *(s32 *) ((u8 *) v11 + 8) = v7;
        *(s32 *) ((u8 *) v11 + 0xc) = v8;
        v12 = v11 + 0x10;
        *(struct Unk0207a178Z *) ((u8 *) v12) = *(struct Unk0207a178Z *) ((u8 *) v9);
    }
    *(s32 *) ((u8 *) data_02116554 + (v1 << 2)) = 0;
}

// non-matching: size, frame: 12 bytes larger (0x184 vs 0x178); 50 words differ (first +0x0)
void func_0207a000(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    u32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = 1;
    v2 = ((u16) * (s32 *) ((u8 *) &data_02116550) << 3) + (s32) data_021165d4;
    v3 = *(u16 *) ((u8 *) v2 + 4);
    if (v3 != 1 && v3 != 2) {
        v1 = 0;
    }
    if (v1 == 0) {
        return;
    }
    v4 = *(u16 *) ((u8 *) &data_02116540);
    if (v4 < 0x1f) {
        *(u16 *) ((u8 *) &data_02116540) = v4 + 1;
    }
    v5 = *(u16 *) ((u8 *) v2 + 2);
    *(u16 *) ((u8 *) v2) = v4;
    MIi_CpuClearFast(-1, (void *) ((v4 << 5) + (s32) data_02116cd4 + 0x10), 0x10);
    v6 = *(s32 *) ((u8 *) &data_02116550);
    v7 = (*(u16 *) ((u8 *) data_021165d4 + ((u16) v6 << 3)) << 5) + (s32) data_02116cd4;
    if (*(s32 *) ((u8 *) &data_02116548) == 0) {
        v8 = v6 * 0x18 + (s32) data_021169d4;
    } else {
        v8 = (s32) data_020c2b18;
        v9 = *(s32 *) ((u8 *) data_021166e8 + v6 * 0x18);
        *(s32 *) ((u8 *) v8 + 0x10) = *(s32 *) ((u8 *) data_021166e4 + v6 * 0x18);
        *(s32 *) ((u8 *) v8 + 0x14) = v9;
    }
    *(s32 *) ((u8 *) v7) = *(s32 *) ((u8 *) v8);
    *(s32 *) ((u8 *) v7 + 4) = *(s32 *) ((u8 *) v8 + 4);
    *(s32 *) ((u8 *) v7 + 8) = *(s32 *) ((u8 *) v8 + 8);
    *(s32 *) ((u8 *) v7 + 0xc) = *(s32 *) ((u8 *) v8 + 0xc);
    v10 = (u16) * (s32 *) ((u8 *) &data_02116550);
    if (v10 < 0) {
        return;
    }
    do {
        v11 = (v10 << 3) + (s32) data_021165d4;
        if (v5 != *(u16 *) ((u8 *) v11 + 2)) {
            return;
        }
        *(u16 *) ((u8 *) v11 + 4) = 3;
        *(u16 *) ((u8 *) data_021165d4 + (v10 << 3)) = v4;
        v10--;
    } while (v10 >= 0);
}

// non-matching: size: 8 bytes larger (0x144 vs 0x13c); 25 words differ (first +0x30)
void func_02079ec4(s32 a0, s32 a1) {
    s32 v1;
    struct Unk0207bd88T *v2;
    s32 v3;
    s32 v4;
    struct Unk0207bd88T *v5;
    s32 v6;
    s32 v7;

    v1 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_0211654c) + 0x74);
    if (*(s32(**)())((u8 *) v1 + 0x34) != 0) {
        if (*(s32 *) ((u8 *) &data_02116548) == 0) {
            v2 = &data_021166d4[*(s32 *) ((u8 *) &data_02116550)];
        } else {
            v3 = *(s32 *) ((u8 *) &data_02116550) * 0x18;
            v2 = data_020c2b18;
            v4 = *(s32 *) ((u8 *) data_021166e8 + v3);
            *(s32 *) ((u8 *) v2 + 0x10) = *(s32 *) ((u8 *) data_021166e4 + v3);
            *(s32 *) ((u8 *) v2 + 0x14) = v4;
        }
        if ((*(s32(**)())((u8 *) v1 + 0x34))(a1, v2, v1) == 0) {
            *(s32 *) ((u8 *) a0 + 0x30) = 0;
            return;
        }
        *(s32 *) ((u8 *) a0 + 0x30) = 1;
    }
    if (*(s32(**)())((u8 *) v1 + 0x38) == 0) {
        return;
    }
    if (*(s32 *) ((u8 *) &data_02116548) == 0) {
        v5 = &data_021166d4[*(s32 *) ((u8 *) &data_02116550)];
    } else {
        v6 = *(s32 *) ((u8 *) &data_02116550) * 0x18;
        v5 = data_020c2b18;
        v7 = *(s32 *) ((u8 *) data_021166e8 + v6);
        *(s32 *) ((u8 *) v5 + 0x10) = *(s32 *) ((u8 *) data_021166e4 + v6);
        *(s32 *) ((u8 *) v5 + 0x14) = v7;
    }
    (*(s32(**)())((u8 *) v1 + 0x38))(*(s32 *) ((u8 *) &data_0211654c), v1, a1, v5);
}

// non-matching: size: 4 bytes larger (0xa4 vs 0xa0); 11 words differ (first +0x30)
void func_02079e24(s32 a0, s32 a1) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    struct Unk0207bd88T *v3;
    s32 v4;
    s32 v5;

    v1 = data_0211654c;
    v2 = v1->mUnk_74;
    if (v2->mUnk_3c == 0) {
        return;
    }
    if (data_02116548 == 0) {
        v3 = &data_021166d4[data_02116550];
    } else {
        v4 = data_02116550 * 0x18;
        v3 = data_020c2b18;
        v5 = *(s32 *) ((u8 *) data_021166e8 + v4);
        v3->mUnk_10 = *(s32 *) ((u8 *) data_021166e4 + v4);
        v3->mUnk_14 = v5;
    }
    v2->mUnk_3c(v1, v2, a1, v3);
}

// non-matching: size: 8 bytes smaller (0x208 vs 0x210); 32 words differ (first +0x64)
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
    s32 v13;
    s32 v14;

    v1 = &a0->mUnk_38;
    v2 = func_02078b38(data_0211654c);
    if (v2 != 0) {
        v1->mUnk_04 = (v1->mUnk_04 & ~0xf000) |
                      (func_020780b0(v2, (u16) ((*(u16 *) ((u8 *) v1 + 4) & 0xf000) >> 0xc)) & 0xf) << 0xc;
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
            v9 = *(u16 *) ((u8 *) v1 + 4);
            v1->mUnk_00 = (v1->mUnk_00 & ~0xc00) | (v8->mUnk_8c << 0xa);
            *(u16 *) ((u8 *) v1 + 4) = (*(u16 *) ((u8 *) v1 + 4) & ~0xf000) | (v9 & 0xf000) >> 0xc << 0xc;
        }
    }
    v10 = data_0211654c;
    v11 = v10->mUnk_74;
    if (v11->mUnk_40 == 0) {
        return;
    }
    if (data_02116548 == 0) {
        v12 = &data_021166d4[data_02116550];
    } else {
        v13 = data_02116550 * 0x18;
        v12 = data_020c2b18;
        v14 = *(s32 *) ((u8 *) data_021166e8 + v13);
        v12->mUnk_10 = *(s32 *) ((u8 *) data_021166e4 + v13);
        v12->mUnk_14 = v14;
    }
    v11->mUnk_40(v10, v11, a1, a2, v12);
}

// non-matching: size: 4 bytes larger (0xbc vs 0xb8); 15 words differ (first +0x3c)
void func_02079b5c(s32 a0, s32 a1, s32 a2) {
    struct Unk0202e848 *v1;
    struct Unk0202e848B *v2;
    struct Unk0207bd88T *v3;
    s32 v4;
    s32 v5;

    v1 = data_0211654c;
    v2 = v1->mUnk_74;
    if (v2->mUnk_44 == 0) {
        return;
    }
    if (data_02116548 == 0) {
        v3 = &data_021166d4[data_02116550];
    } else {
        v4 = data_02116550 * 0x18;
        v3 = data_020c2b18;
        v5 = *(s32 *) ((u8 *) data_021166e8 + v4);
        v3->mUnk_10 = *(s32 *) ((u8 *) data_021166e4 + v4);
        v3->mUnk_14 = v5;
    }
    v2->mUnk_44(v1, v2, a1, a2, v3);
}
