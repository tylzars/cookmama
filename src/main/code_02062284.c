#include "main/code_02062284.h"
#include "cell_data_unpack.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020590d4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: regs, order: 7 words differ (first +0x10)
void func_02062d18(void) {
    struct Unk02062d18T *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = func_0202f368();
    v2 = v1->mUnk_48;
    v3 = func_0206e770();
    if (v2 == 0) {
        for (v4 = 0; v4 < 4; v4++) {
            v5 = v4 + 7;
            v6 = v1->mUnk_1c[v5];
            if (v6->mUnk_1a != 0 && func_0202ac30(v6, 0) != 0) {
                func_0206dc78(2);
                func_0202ec14(0xb);
                v1->mUnk_48 = v4 + 1;
                v1->mUnk_50 = v1->mUnk_1c[v5]->mUnk_06 - v3->mUnk_00;
                v1->mUnk_54 = v1->mUnk_1c[v5]->mUnk_08 - v3->mUnk_02;
                v1->mUnk_1c[v5]->mUnk_0a = 0xa;
            }
        }
        return;
    }
    v7 = v2 + 6;
    if (v3->mUnk_04 == 1) {
        v1->mUnk_1c[v7]->mUnk_06 = v3->mUnk_00 + v1->mUnk_50;
        v1->mUnk_1c[v7]->mUnk_08 = v3->mUnk_02 + v1->mUnk_54;
        return;
    }
    v8 = v1->mUnk_1c[v7];
    v9 = v8->mUnk_08 - 0x58;
    v10 = v8->mUnk_06 - 0x44;
    if (v10 * v10 + v9 * v9 <= 0x400) {
        v8->mUnk_06 = 0x44;
        v1->mUnk_1c[v7]->mUnk_08 = 0x44;
        v1->mUnk_1c[v7]->mUnk_1a = 0;
        v1->mUnk_34->mUnk_1a = 0x1f;
        v1->mUnk_30->mUnk_1a = v1->mUnk_34->mUnk_1a;
        v1->mUnk_2c->mUnk_1a = v1->mUnk_30->mUnk_1a;
        v1->mUnk_28->mUnk_1a = v1->mUnk_2c->mUnk_1a;
        v1->mUnk_24->mUnk_1a = v1->mUnk_28->mUnk_1a;
        v1->mUnk_1c[0]->mUnk_20 = &data_02112854;
        func_0202c03c(v1->mUnk_1c[0], 0);
        v1->mUnk_68 = 1;
    } else {
        func_0206dc78(-1);
        v11 = ((v1->mUnk_48 - 1) & 1) != 0 ? 0x18 : -0x20;
        v1->mUnk_1c[v7]->mUnk_06 = v11 + 0xc0;
        v1->mUnk_1c[v7]->mUnk_08 = (v1->mUnk_48 - 1) * 0x24 + 0x29;
        v1->mUnk_1c[v7]->mUnk_0a = 0x23;
    }
    v1->mUnk_48 = 0;
}

// non-matching: size: 4 bytes smaller (0x2a0 vs 0x2a4); 98 words differ (first +0x8)
void func_02062a74(void) {
    struct Unk02062a74Z *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    u16 v13;
    s32 v14;
    s32 v15;
    s32 v16;

    v1 = func_0202f368();
    v2 = v1->mUnk_6c;
    v3 = func_0206e770();
    if (v2 < data_0211277c * 5) {
        v1->mUnk_6c = v2 + 1;
        v4 = data_0211277c;
        v5 = v1->mUnk_6c;
        if (v5 % v4 == 0) {
            v6 = v5 / v4;
            if (v6 < 5) {
                func_0202c03c(v1->mUnk_1c[0], v6);
            } else {
                v1->mUnk_4c = 0;
                v1->mUnk_68 = 3;
                v1->mUnk_6c = 0;
                v1->mUnk_48 = 0;
                return;
            }
        }
        func_02062548(v1->mUnk_6c);
    }
    v7 = v1->mUnk_48;
    if (v7 == 0) {
        for (v8 = 0; v8 < 4; v8++) {
            if ((v1->mUnk_4c & (1 << v8)) == 0 && func_0202acbc(v1->mUnk_1c[v8 + 3], 0) != 0) {
                v1->mUnk_48 = v8 + 1;
                v1->mUnk_58 = v3->mUnk_00;
                v1->mUnk_50 = v1->mUnk_58;
                v1->mUnk_5c = v3->mUnk_02;
                v1->mUnk_54 = v1->mUnk_5c;
            }
        }
        return;
    }
    v9 = v7 + 2;
    if (v3->mUnk_04 == 1) {
        v10 = v3->mUnk_02 - 0x58;
        v11 = v3->mUnk_00 - 0x44;
        if (v11 * v11 + v10 * v10 < 9) {
            return;
        }
        v12 = v1->mUnk_48;
        v13 = FX_Atan2Idx(v10, v11) + 0x4000;
        switch (v12) {
            case 2:
                v14 = v13 >= 0x1000 && v13 <= 0x3000;
                break;
            case 4:
                v14 = v13 >= 0x5000 && v13 <= 0x7000;
                break;
            case 3:
                v14 = v13 >= 0x9000 && v13 <= 0xb000;
                break;
            case 1:
                v14 = v13 >= 0xd000 && v13 <= 0xf000;
                break;
        }
        if (v14 == 1) {
            v15 = v3->mUnk_02 - v1->mUnk_5c;
            v16 = v3->mUnk_00 - v1->mUnk_58;
            if (v16 * v16 + v15 * v15 >= 0x240) {
                func_0202ec14(0x23);
                func_02062348(-v9);
                func_0202bfe4(v1->mUnk_1c[v9], v1->mUnk_48 - 1);
                v1->mUnk_4c = v1->mUnk_4c | (1 << v1->mUnk_48 - 1);
                v1->mUnk_48 = 0;
                if (v1->mUnk_4c == 0xf) {
                    v1->mUnk_4c = 0;
                    v1->mUnk_68 = 2;
                    v1->mUnk_6c = 0;
                }
            }
            v1->mUnk_50 = v3->mUnk_00;
            v1->mUnk_54 = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        return;
    }
    v1->mUnk_48 = 0;
}

void func_020628cc(void) {
    struct Unk020628ccS *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v1->mUnk_6c = v1->mUnk_6c + 1;
    v2 = v1->mUnk_6c;
    if (v2 < 0x28) {
        return;
    }
    v3 = v2 - 0x28;
    if (v3 <= 0x3c) {
        if (v3 == 0x1e) {
            func_0206ce88();
            v4 = 0;
            v5 = 6;
            do {
                v6 = v4 + 3;
                func_0202bda4(v1->mUnk_1c[v6]);
                func_0202c03c(v1->mUnk_1c[v6], v5);
                v4++;
                v1->mUnk_1c[v6]->mUnk_1a = 0;
                v5 += 7;
            } while (v4 < 4);
            v1->mUnk_24->mUnk_1a = 0;
            v1->mUnk_1c[0]->mUnk_20 = (struct Unk021127ec *) data_021127ec;
            func_0202c03c(v1->mUnk_1c[0], 3);
        }
        v7 = ((struct Unk020628cc_108 *) data_0207c53c)[(v3 << 0xf) / 0x3c >> 4].mUnk_00 << 7;
        v8 = v7 / 0x1000;
        v1->mUnk_20->mUnk_06 = 0x40 - v8;
        v1->mUnk_1c[0]->mUnk_06 = v1->mUnk_20->mUnk_06;
        v1->mUnk_34->mUnk_06 = 0x44 - v8;
        v1->mUnk_30->mUnk_06 = v1->mUnk_34->mUnk_06;
        v1->mUnk_2c->mUnk_06 = v1->mUnk_30->mUnk_06;
        v1->mUnk_28->mUnk_06 = v1->mUnk_2c->mUnk_06;
        v1->mUnk_24->mUnk_06 = v1->mUnk_28->mUnk_06;
        return;
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    v1->mUnk_68 = 0;
    v1->mUnk_6c = v1->mUnk_68;
    if (v1->mUnk_60 + v1->mUnk_64 == 4) {
        return;
    }
    func_0206dc78(1);
}

void func_020626dc(void) {
    struct Unk020626dcW *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    if (v1->mUnk_6c == 0) {
        func_0202ec14(0x25);
        func_0202c03c(v1->mUnk_20, 4);
        v1->mUnk_20->mUnk_0a = 0;
        func_0202c03c(v1->mUnk_24, 1);
        v1->mUnk_24->mUnk_06 = 0x64;
        v2 = 0;
        v1->mUnk_1c[0]->mUnk_1a = v2;
        v3 = 6;
        do {
            v4 = v2 + 3;
            func_0202bda4(v1->mUnk_1c[v4]);
            func_0202c03c(v1->mUnk_1c[v4], v3);
            v2++;
            v1->mUnk_1c[v4]->mUnk_1a = 0;
            v3 += 7;
        } while (v2 < 4);
    }
    v5 = v1->mUnk_6c;
    if (v5 % 0x12 == 0) {
        func_0202ec14(0x1a);
    }
    v1->mUnk_6c = v1->mUnk_6c + 1;
    v6 = v1->mUnk_6c;
    if (v6 <= 0xb4) {
        v7 = v6 * 0xa0000;
        v8 = ((struct Unk020626dcV *) data_0207c53c)[(u16) (v7 / 0xb4) >> 4].mUnk_00 << 6;
        v1->mUnk_20->mUnk_06 = v8 / 0x1000 + 0x40;
        return;
    }
    func_0202c03c(v1->mUnk_20, 2);
    v1->mUnk_20->mUnk_0a = 0x2d;
    func_0202c03c(v1->mUnk_24, 3);
    v1->mUnk_24->mUnk_06 = 0x44;
    v1->mUnk_24->mUnk_1a = 0;
    v1->mUnk_1c[0]->mUnk_20 = (struct Unk021127ec *) data_021127ec;
    func_0202c03c(v1->mUnk_1c[0], 3);
    v1->mUnk_1c[0]->mUnk_1a = 0x1f;
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v1->mUnk_68 = 0;
    v1->mUnk_6c = v1->mUnk_68;
    if (v1->mUnk_60 + v1->mUnk_64 == 4) {
        return;
    }
    func_0206dc78(1);
}

// non-matching: size: 4 bytes larger (0x198 vs 0x194); 31 words differ (first +0x100)
void func_02062548(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    void *v4;
    void *v5;
    struct Unk0210bc6c *v6;
    u8 b4[8];
    u8 b12[8];

    *(u16 *) ((u8 *) b4) = *(u16 *) ((u8 *) &data_020843b8);
    *(u16 *) ((u8 *) b4 + 2) = *(u16 *) ((u8 *) &data_020843b8 + 2);
    *(u16 *) ((u8 *) b4 + 4) = *(u16 *) ((u8 *) &data_020843b8 + 4);
    *(u16 *) ((u8 *) b4 + 6) = *(u16 *) ((u8 *) &data_020843b8 + 6);
    *(u16 *) ((u8 *) b12) = *(u16 *) ((u8 *) &data_020843b0);
    *(u16 *) ((u8 *) b12 + 2) = *(u16 *) ((u8 *) &data_020843b0 + 2);
    *(u16 *) ((u8 *) b12 + 4) = *(u16 *) ((u8 *) &data_020843b0 + 4);
    *(u16 *) ((u8 *) b12 + 6) = *(u16 *) ((u8 *) &data_020843b0 + 6);
    v1 = a0 / *(s32 *) ((u8 *) &data_0211277c);
    if (v1 == 2) {
        if (a0 % 0x1e != 0) {
            return;
        }
    } else if (v1 == 3) {
        if (a0 % 0x14 != 0) {
            return;
        }
    } else {
        if (v1 != 4) {
            return;
        }
        if (a0 % 0xa != 0) {
            return;
        }
    }
    v2 = v1 - 1 << 0xc;
    v3 = 0;
    v4 = b4;
    v5 = b12;
    do {
        v6 = func_0202b024(1, &data_02112854, 0, v3, 0x40);
        *(u16 *) ((u8 *) v6 + 6) = *(s16 *) ((u8 *) v4 + (v3 << 1));
        *(u16 *) ((u8 *) v6 + 8) = *(s16 *) ((u8 *) v5 + (v3 << 1));
        *(u16 *) ((u8 *) v6 + 0xa) = 0x28;
        func_0202bea8(v6, v2);
        v3++;
    } while (v3 < 4);
}

// non-matching: regs: 20 words differ (first +0x58)
void func_02062348(s32 a0) {
    s32 v1;
    struct Unk02062348X *v2;
    struct Unk021139dc *v3;
    s32 v4;
    struct Unk02062348Y *v5;
    struct Unk02062348V *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk02059408Z *v13;
    s32 v14;
    struct Unk021139dc *v15;
    u16 v16;
    s32 v17;
    struct Unk021139dc *v18;
    u16 v19;

    v1 = a0;
    v2 = func_0202f368();
    if (v1 >= 0) {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        if ((u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x64) >> 0x10) != 0) {
            return;
        }
        v4 = 1;
    } else {
        v1 *= -1;
        v4 = 5;
    }
    v5 = v2->mUnk_1c[v1];
    v6 = &((struct Unk02062348T *) NNS_G2dGetCellDataByIdx(v5->mUnk_20->mUnk_20, v5->mUnk_18))->mUnk_08;
    v7 = 0;
    if (v4 <= 0) {
        return;
    }
    v8 = 0x11;
    v9 = 1;
    v10 = 0x20;
    v11 = 0;
    v12 = -1;
    do {
        v13 = func_0202b024(1, &data_02112854, v10, v12, 1);
        v14 = v2->mUnk_1c[v1]->mUnk_14;
        v15 = func_0206eab8();
        v15->mUnk_00 = v15->mUnk_04 * v15->mUnk_00 + v15->mUnk_08;
        if (v14 == 0) {
            v16 = v15->mUnk_00 >> 0x10;
        } else {
            v16 = (u32) ((v15->mUnk_00 >> 0x10) * v14) >> 0x10;
        }
        v13->mUnk_06 = v6->mUnk_04 + v2->mUnk_1c[v1]->mUnk_06 + v16;
        v17 = v2->mUnk_1c[v1]->mUnk_16;
        v18 = func_0206eab8();
        v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
        if (v17 == 0) {
            v19 = v18->mUnk_00 >> 0x10;
        } else {
            v19 = (u32) ((v18->mUnk_00 >> 0x10) * v17) >> 0x10;
        }
        v13->mUnk_08 = v6->mUnk_06 + v2->mUnk_1c[v1]->mUnk_08 + v19;
        v13->mUnk_0a = 0;
        v13->mUnk_0e = 0;
        v13->mUnk_0c = v13->mUnk_0e;
        func_0202f564((s32(*)()) func_02062284, 0x11)->mUnk_1c = (s32 *) v13;
        v7++;
    } while (v7 < v4);
}

void func_02062284(void) {
    struct Unk02062284Y *v1;
    s32 v2;
    struct Unk0206dd7c *v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v1->mUnk_20 = v1->mUnk_20 + 1;
    v2 = v1->mUnk_20;
    if (v2 < 0x3c) {
        v1->mUnk_1c->mUnk_0e = (v2 << 0xc) / 0x3c;
        v3 = v1->mUnk_1c;
        v3->mUnk_0c = v3->mUnk_0e;
        v4 = v1->mUnk_20 * 0x1f;
        v1->mUnk_1c->mUnk_1a = 0x1f - v4 / 0x3c;
        v5 = v1->mUnk_20 * 5;
        v1->mUnk_1c->mUnk_0a = v5 / 0x3c;
        return;
    }
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}
