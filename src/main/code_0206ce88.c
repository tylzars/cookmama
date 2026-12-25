#include "main/code_0206ce88.h"
#include "code_02003d08.h"
#include "code_02006440.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02062f34.h"

void func_0206da44(struct Unk0206da44 *a0) {
    func_0202b1a0((struct Unk0206dd7c **) a0->mUnk_20);
    data_02113844[a0->mUnk_2c] = 0;
}

void func_0206da04(struct Unk0206da04 *a0) {
    func_0202b1a0((struct Unk0206dd7c **) a0->mUnk_20);
    if (a0->mUnk_2c == 0) {
        func_0202e5e0((struct Unk020d34c4 *) data_0211386c);
    }
    data_02113844[a0->mUnk_2c] = 0;
}

// non-matching: size, frame: 4 bytes smaller (0xec vs 0xf0); 45 words differ (first +0x0)
void func_0206d914(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    s32 v1;

    if (a0 >= 0x10) {
        return;
    }
    if (*(s32 *) ((u8 *) data_02113804 + (a0 << 2)) != 0) {
        return;
    }
    *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) = (s32) func_0202f564((s32(*)())((s32) func_0206d734), 0x12);
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c) = (s32) func_0202b024(1, a1, a4, -1, 1);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c) + 6) = a2;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c) + 8) = a3;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c) + 0xa) = 0xa;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c) + 0xe) = 0;
    v1 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x1c);
    *(u16 *) ((u8 *) v1 + 0xc) = *(u16 *) ((u8 *) v1 + 0xe);
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x20) = a0;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x24) = a0 * 3;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_02113804 + ((s32) a0 << 2)) + 0x14) = (s32) func_0206d580;
}

struct Unk02113804 *func_0206d8e0(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    struct Unk02113804 *v1;

    func_0206d914(a0, a1, a2, a3, a4);
    v1 = data_02113804[a0];
    v1->mUnk_28 = 2;
    return v1;
}

void func_0206d8ac(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    func_0206d914(a0, a1, a2, a3, a4);
    data_02113804[a0]->mUnk_2c = 1;
}

s32 func_0206d878(s32 a0) {
    s32 v1;

    for (v1 = 0; v1 < 0x10; v1++) {
        if (!data_02113804[v1]) {
            a0 = v1;
            break;
        }
    }
    if (a0 == 0x10) {
        a0 = -1;
    }
    return a0;
}

// non-matching: regs, order: 19 words differ (first +0x8)
s32 func_0206d7c8(void) {
    s32 v1;
    s32 v2;
    struct Unk02113804 *v3;
    struct Unk02113804 *v4;

    v1 = -1;
    for (v2 = 0; v2 < 0x10; v2++) {
        v3 = data_02113804[v2];
        if (v3 && v3->mUnk_28 != 1 && v3->mUnk_2c != 1 && func_0202ac30(v3->mUnk_1c, 0) != 0) {
            v4 = data_02113804[v2];
            if (v4->mUnk_28 != 2) {
                v4->mUnk_24 = 0;
                data_02113804[v2]->mUnk_00 = (s32(*)()) func_0206d598;
                data_02113804[v2]->mUnk_28 = 1;
                v1 = v2;
                break;
            }
            v1 = v2;
            break;
        }
    }
    return v1;
}

// non-matching: size: 12 bytes smaller (0x34 vs 0x40); 12 words differ (first +0x0)
void func_0206d788(s32 a0) {
    struct Unk02113804 *v1;

    v1 = data_02113804[a0];
    if (!v1) {
        return;
    }
    v1->mUnk_24 = 0;
    data_02113804[a0]->mUnk_00 = (s32(*)()) func_0206d598;
    data_02113804[a0]->mUnk_28 = 1;
}

void func_0206d76c(s32 a0) {
    struct Unk02113804 *v1;

    v1 = data_02113804[a0];
    if (v1) {
        v1->mUnk_2c = 0;
    }
}

void func_0206d734(void) {
    struct Unk02034c84Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2 > 0) {
        v1->mUnk_24 = v2 - 1;
    } else {
        v1->mUnk_00 = (s32(*)()) func_0206d6a4;
    }
}

// non-matching: regs, order: 10 words differ (first +0x2c)
void func_0206d6a4(void) {
    struct Unk0206d6a4Y *v1;
    s32 v2;
    struct Unk0206d6a4Z *v3;

    v1 = func_0202f368();
    if (v1->mUnk_2c == 1 && v1->mUnk_24 == 8) {
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24 << 0xe;
    v1->mUnk_1c->mUnk_0e = ((struct Unk0206d6a4X *) data_0207c53c)[v2 + ((u32) (v2 >> 3) >> 0x1c) >> 8].mUnk_00;
    v3 = v1->mUnk_1c;
    v3->mUnk_0c = v3->mUnk_0e;
    if (v1->mUnk_24 == 0x10) {
        v1->mUnk_24 = 0;
        v1->mUnk_00 = (s32(*)()) func_0206d60c;
    }
}

void func_0206d60c(void) {
    struct Unk0206d60cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0206d60cZ *v4;

    v1 = func_0202f368();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 == 0x1e) {
        v1->mUnk_24 = 0;
    }
    v2 = v1->mUnk_24;
    v3 = ((s16 *) data_0207c53c)[((v2 << 0x10) / 0x1e >> 4 << 1) + 1] << 0xa;
    v1->mUnk_1c->mUnk_0e = v3 / 0x1000 + 0xc00;
    v4 = v1->mUnk_1c;
    v4->mUnk_0c = v4->mUnk_0e;
}

void func_0206d598(void) {
    struct Unk02063b84Y *v1;
    s32 v2;
    struct Unk0206dd7c *v3;

    v1 = func_0202f368();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24;
    v1->mUnk_1c->mUnk_0e = 0x1000 - (v2 << 0xc) / 0x1e;
    v3 = v1->mUnk_1c;
    v3->mUnk_0c = v3->mUnk_0e;
    if (v1->mUnk_24 != 0x1e) {
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_0206d580(struct Unk0206d580 *a0) {
    data_02113804[a0->mUnk_20] = 0;
}

// non-matching: order: 6 words differ (first +0x8)
void func_0206d550(s32 a0, s32 a1) {
    s32 v1;

    v1 = 0;
    if (a0 != 0x3e && a0 != 0x24) {
        if (a0 == 0x36) {
            v1 = 1;
        }
    } else {
        v1 = 2;
    }
    func_0206d4f0(a0, a1, v1);
}

void func_0206d4f0(s32 a0, s32 a1, s32 a2) {
    struct Unk0202f35c *v1;

    if (a1 > 0x14) {
        func_02006440();
    }
    func_0206d3c4(a0);
    v1 = func_0202f564((s32(*)()) func_0206d384, 0x10);
    data_02113798 = v1;
    v1->mUnk_6c = a1;
    data_02113798->mUnk_74 = a2;
    data_02113798->mUnk_14 = (s32(*)()) func_0206d4c8;
}

void func_0206d4c8(void) {
    data_02113798 = 0;
    func_0202b0f0();
    func_0206d3b0();
}

// non-matching: size: 4 bytes larger (0x108 vs 0x104); 15 words differ (first +0x8)
void func_0206d3c4(s32 a0) {
    struct Unk020d3328 *v3;
    s32 v2;
    struct Unk0206d3c4Z *v1;
    struct Unk0206d3c4Z b4;
    u8 b44[40];

    v1 = &b4;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_020849fc.mUnk_00;
    }
    v3 = func_020197fc();
    if (a0 != 0) {
        OS_SPrintf((char *) (b4.mUnk_00.mUnk_04 + 0x11), (char *) data_020bee5c, a0, v3->mUnk_14);
        OS_SPrintf((char *) (b4.mUnk_00.mUnk_0c + 0x11), (char *) data_020bee70, a0, v3->mUnk_14);
        OS_SPrintf((char *) (data_020bedb8 + 0x11), (char *) data_020bee84, a0, v3->mUnk_14);
        func_0202e0b8((struct Unk020226d0 *) (&b4), (struct Unk020d34c4 *) data_0211379c);
        func_0202e404(1, 2, 8, 1, (void *) data_020bedb8);
        return;
    }
    func_0202e0b8((struct Unk020226d0 *) b44, (struct Unk020d34c4 *) data_0211379c);
    func_0202e404(1, 2, 8, 1, (void *) data_020bedb8);
}

void func_0206d3b0(void) {
    func_0202e5e0((struct Unk020d34c4 *) data_0211379c);
}

void func_0206d384(void) {
    func_0206d0c0();
    data_02113798->mUnk_00 = (s32(*)()) func_0206d0bc;
}

// non-matching: size, frame: 20 bytes larger (0x2d8 vs 0x2c4); 70 words differ (first +0x4)
void func_0206d0c0(void) {
    void *v1;
    void *v2;
    void *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;

    if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x74) == 2) {
        return;
    }
    v1 = func_0202b024(4, func_020383b0(), 5, -1, 0);
    *(u16 *) ((u8 *) v1 + 6) = 0x80;
    *(u16 *) ((u8 *) v1 + 8) = 0x60;
    *(u16 *) ((u8 *) v1 + 0xa) = 1;
    if (*(s16 *) ((u8 *) func_020197fc() + 0x16) == 4) {
        v2 = func_0202b024(4, (void *) ((s32) data_0211379c), 0, -1, 0);
        *(u16 *) ((u8 *) v2 + 6) = 0x28;
        *(u16 *) ((u8 *) v2 + 8) = 0x8c;
        v3 = func_0202b024(4, func_020383b0(), 0x10, -1, 0);
        *(u16 *) ((u8 *) v3 + 6) = 0x48;
        *(u16 *) ((u8 *) v3 + 8) = 0x8c;
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x1c) = (s32) func_0202b024(4, func_020383b0(), 6, -1, 0);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x1c) + 6) = 0x6c;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x1c) + 8) = 0x8c;
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x20) = (s32) func_0202b024(4, func_020383b0(), 6, -1, 0);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x20) + 6) = 0x60;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x20) + 8) = 0x8c;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x20) + 0x1a) = 0;
        return;
    }
    v4 = *(s32 *) ((u8 *) &data_02113798);
    if (*(s32 *) ((u8 *) v4 + 0x74) != 0) {
        return;
    }
    v5 = 0;
    if (*(s32 *) ((u8 *) v4 + 0x6c) <= 0) {
        return;
    }
    v6 = 0;
    v7 = 0;
    v8 = 0x94;
    do {
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + (v5 << 2) + 0x1c) =
            (s32) func_0202b024(4, (void *) ((s32) data_0211379c), 0, -1, 0);
        v9 = *(s32 *) ((u8 *) &data_02113798);
        v10 = *(s32 *) ((u8 *) v9 + 0x6c);
        if (v10 <= 5) {
            v11 = 0x8c;
            v12 = 0x80 / (v10 + 1) * (v5 + 1) + 8;
        } else {
            v13 = (v10 + 1) & ~1;
            v14 = v13 / 2;
            if (v5 < v14) {
                v11 = 0x80;
                v12 = (v5 * 0x70 + 0x70) / (v14 + 1) + 0x10;
            } else {
                v11 = 0x94;
                v12 = (v5 - v14 + 1) * 0x70 / (v10 / 2 + 1) + 0x10;
            }
        }
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v9 + (v5 << 2) + 0x1c) + 6) = v12;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + (v5 << 2) + 0x1c) + 8) = v11;
        v15 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + (v5 << 2) + 0x1c);
        v5++;
        *(u16 *) ((u8 *) v15 + 0xa) = v6;
    } while (v5 < *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113798) + 0x6c));
}

void func_0206d0bc(void) {}

// non-matching: regs: 9 words differ (first +0x138)
s32 func_0206ce88(void) {
    s32 v1;
    struct Unk0206ce88X *v2;
    s32 v3;
    struct Unk0206ce88X *v4;
    struct Unk0206ce88X *v5;
    s32 v6;
    struct Unk0206ce88X *v7;
    s32 v8;
    struct Unk0206ce88X *v9;
    struct Unk0206ce88X *v10;
    s32 v11;
    struct Unk0206ce88X *v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    struct Unk0206ce88X *v19;
    struct Unk0206ce88X *v20;
    struct Unk0206ce88X *v21;
    s32 v22;

    v1 = data_02113798->mUnk_74;
    if (v1 == 2) {
        return v1;
    }
    if (func_020197fc()->mUnk_16 == 4) {
        v2 = (struct Unk0206ce88X *) data_02113798;
        v3 = v2->mUnk_70;
        if (v3 < 0x63) {
            v2->mUnk_70 = v3 + 1;
        }
        v4 = (struct Unk0206ce88X *) data_02113798;
        if (v4->mUnk_70 == 0xa) {
            v4->mUnk_20->mUnk_1a = 0x1f;
        }
        v5 = (struct Unk0206ce88X *) data_02113798;
        v6 = v5->mUnk_70;
        func_0202c03c(v5->mUnk_1c[0], v6 % 0xa + 6);
        v7 = (struct Unk0206ce88X *) data_02113798;
        v8 = v7->mUnk_70;
        return func_0202c03c(v7->mUnk_20, v8 / 0xa + 6);
    }
    v9 = (struct Unk0206ce88X *) data_02113798;
    if (v9->mUnk_74 == 0) {
        v9->mUnk_1c[v9->mUnk_70]->mUnk_1a = 0;
        v10 = (struct Unk0206ce88X *) data_02113798;
        v11 = v10->mUnk_70 + 1;
        v10->mUnk_70 = v11;
        return v11;
    }
    v9->mUnk_1c[v9->mUnk_70] = func_0202b024(4, data_0211379c, 0, -1, 0);
    v12 = (struct Unk0206ce88X *) data_02113798;
    v13 = v12->mUnk_6c;
    if (v13 <= 5) {
        v14 = v12->mUnk_70;
        v15 = 0x80 / (v13 + 1) * (v14 + 1) + 8;
        v16 = 0x8c;
    } else {
        v17 = (v13 + 1) & ~1;
        v14 = v12->mUnk_70;
        v18 = v17 / 2;
        if (v14 < v18) {
            v15 = (v14 + 1) * 0x70 / (v18 + 1) + 0x10;
            v16 = 0x80;
        } else {
            v15 = (v14 - v18 + 1) * 0x70 / (v13 / 2 + 1) + 0x10;
            v16 = 0x94;
        }
    }
    v12->mUnk_1c[v14]->mUnk_06 = v15;
    v19 = (struct Unk0206ce88X *) data_02113798;
    v19->mUnk_1c[v19->mUnk_70]->mUnk_08 = v16;
    v20 = (struct Unk0206ce88X *) data_02113798;
    v20->mUnk_1c[v20->mUnk_70]->mUnk_0a = 0;
    v21 = (struct Unk0206ce88X *) data_02113798;
    v22 = v21->mUnk_70 + 1;
    v21->mUnk_70 = v22;
    return v22;
}
