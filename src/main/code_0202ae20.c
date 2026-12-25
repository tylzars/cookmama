#include "main/code_0202ae20.h"
#include "cell_data_unpack.h"
#include "code_02006440.h"
#include "code_02077104.h"
#include "code_02078964.h"
#include "code_02078b2c.h"
#include "code_02078f20.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202bb04.h"
#include "main/code_02053080.h"
#include "sprite_animation_control.h"

// non-matching: size: 4 bytes smaller (0x50 vs 0x54); 3 words differ (first +0x2c)
void func_0202bab0(s32 a0, s32 a1) {
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (a0 == v1->mUnk_00 && v1->mUnk_28 != 0) {
            v1->mUnk_04 = a1 != 0 ? v1->mUnk_04 | 0x100 : v1->mUnk_04 & ~0x100;
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

// non-matching: size: 4 bytes smaller (0x54 vs 0x58); 7 words differ (first +0x1c)
void func_0202ba58(s32 a0, s32 a1) {
    s32 v3;
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 != 0) {
            v3 = v1->mUnk_04;
            if ((a0 & v3) != 0) {
                v1->mUnk_04 = a1 != 0 ? v3 | 0x200 : v3 & ~0x200;
            }
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

void func_0202ba04(void) {
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 3) {
            func_0202b694(3, data_02100a74, (struct Unk0210bc6c *) v1);
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

void func_0202b9b0(void) {
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 4) {
            func_0202b694(4, data_021009dc, (struct Unk0210bc6c *) v1);
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

void func_0202b95c(void) {
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 1) {
            func_0202b694(1, data_02100b0c, (struct Unk0210bc6c *) v1);
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

void func_0202b910(void) {
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 2 && v1->mUnk_24) {
            func_0202b544(v1);
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
}

// non-matching: size, frame: 16 bytes smaller (0x26c vs 0x27c); 56 words differ (first +0x4)
void func_0202b694(s32 a0, u8 *a1, struct Unk0210bc6c *a2) {
    struct Unk0202b694Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk021127ec *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0207754c *v12;
    struct Unk0210bc6c *v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    struct Unk0202b694Z b0;

    v1 = &b0;
    v1->mUnk_00 = 0;
    v1->mUnk_04 = 0;
    if (func_0202b5ec(a2) != 0) {
        v2 = a2;
        if ((v2->mUnk_04 & 0x40) != 0 && func_0202bdf4(v2) == 1) {
            v3 = a2;
            v3->mUnk_04 = v3->mUnk_04 | 4;
        } else {
            v4 = a2->mUnk_20;
            func_02078b2c((struct Unk0207ba00 *) a1, (u8 *) (&v4->mUnk_28), v4->mUnk_4c);
            func_02078f20();
            switch (a0) {
                case 1:
                    v5 = a2->mUnk_04;
                    if ((v5 & 0x30) != 0) {
                        if ((v5 & 0x10) != 0) {
                            b0.mUnk_00 = 1;
                        } else if ((v5 & 0x20) != 0) {
                            b0.mUnk_04 = 1;
                        }
                    }
                    func_02078b40((struct Unk0207b900 *) a1, b0.mUnk_00, b0.mUnk_04);
                    v6 = a2;
                    v7 = v6->mUnk_0a << 0x18;
                    *(volatile s32 *) 0x4000480 = v6->mUnk_1c;
                    *(volatile s32 *) 0x40004a4 = v7 | 0x80 | (a2->mUnk_1a << 0x10);
                    v8 = a2;
                    func_02078dc8(v8->mUnk_06 << 0xc, v8->mUnk_08 << 0xc, 0x3f - v8->mUnk_0a << 0xc);
                    func_0202b634(a2);
                    break;
                case 3:
                    v9 = a2;
                    func_02078dc8(v9->mUnk_06 << 0xc, v9->mUnk_08 << 0xc, 0);
                    func_0202b634(a2);
                    break;
                case 4:
                    v10 = a2;
                    func_02078dc8(v10->mUnk_06 << 0xc, v10->mUnk_08 + 0xc0 << 0xc, 0);
                    func_0202b634(a2);
                    break;
            }
            v11 = a2;
            v12 = v11->mUnk_28;
            if (v12 != 0) {
                if ((v11->mUnk_04 & 0x200) == 0) {
                    func_02079170(v12);
                }
                v13 = a2;
                v14 = v13->mUnk_04;
                if ((v14 & 0x100) != 0) {
                    if (a0 == 4 && func_020197fc()->mUnk_1a != 0) {
                        func_0202bb50(a2, 1);
                    }
                } else {
                    if (a0 == 4 && (v14 & 8) != 0) {
                        func_0202bb50(v13, 1);
                    }
                    func_0207898c((NNSG2dCellAnimation *) a2->mUnk_28, 0x1000);
                }
                func_0202bbc0(a2);
            } else {
                func_0202bbc0(v11);
                v15 = a2;
                if ((v15->mUnk_04 & 0x200) == 0) {
                    func_020791ec(NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) v15->mUnk_20->mUnk_20, v15->mUnk_18));
                }
            }
            func_02078ed0();
        }
    }
    if ((a2->mUnk_04 & 4) == 0) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&a2));
}

void func_0202b634(struct Unk0210bc6c *a0) {
    struct Unk0207c53c *v1;
    s32 v2;

    if ((a0->mUnk_04 & 2) != 0) {
        v1 = data_0207c53c;
        v2 = a0->mUnk_10 >> 4 << 1;
        func_02078b4c(v1->mUnk_00[v2], v1->mUnk_00[v2 + 1]);
    }
    if ((a0->mUnk_04 & 1) == 0) {
        return;
    }
    func_02078c70(a0->mUnk_0c, a0->mUnk_0e, 0x1000);
}

s32 func_0202b5ec(struct Unk0210bc6c *a0) {
    if (!a0->mUnk_20) {
        return 0;
    }
    if (a0->mUnk_1a == 0) {
        return 0;
    }
    if (a0->mUnk_0c == 0 || a0->mUnk_0e == 0) {
        return 0;
    }
    return 1;
}

void func_0202b544(struct Unk0206dd7c *a0) {
    s32 v1;
    struct Unk0202b544 *v2;

    v1 = 0xf;
    if ((a0->mUnk_04 & 2) != 0) {
        v1 |= 0x40;
    }
    func_0207712c(v1);
    a0->mUnk_24->mUnk_1a = a0->mUnk_1c;
    a0->mUnk_24->mUnk_00 = a0->mUnk_06;
    a0->mUnk_24->mUnk_02 = a0->mUnk_08;
    a0->mUnk_24->mUnk_04 = a0->mUnk_14;
    a0->mUnk_24->mUnk_06 = a0->mUnk_16;
    a0->mUnk_24->mUnk_08 = 0;
    a0->mUnk_24->mUnk_0a = 0x3f - a0->mUnk_0a;
    a0->mUnk_24->mUnk_0b = a0->mUnk_1a;
    v2 = a0->mUnk_24;
    *(volatile s32 *) 0x4000444 = 0;
    func_02077104(v2);
    *(volatile s32 *) 0x4000448 = 1;
}

void func_0202b4b8(struct Unk0202b4b8W *a0) {
    a0->mUnk_24 = func_0202b3f8();
    func_020537c4(a0->mUnk_24, 0, 0x3c);
    a0->mUnk_24->mUnk_1a = 0x7fff;
    a0->mUnk_24->mUnk_2c = 0;
    a0->mUnk_24->mUnk_30 = 0;
    a0->mUnk_24->mUnk_0c = &a0->mUnk_20->mUnk_34;
    a0->mUnk_24->mUnk_10 = a0->mUnk_20->mUnk_28;
    a0->mUnk_24->mUnk_14 = a0->mUnk_20->mUnk_54;
    a0->mUnk_24->mUnk_18 = 0;
    a0->mUnk_24->mUnk_0b = 0x1f;
}

void func_0202b464(struct Unk0210c0bc *a0, s32 a1, s32 a2, s32 a3, u16 a4) {
    a0->mUnk_14 = a3;
    a0->mUnk_16 = a4;
    a0->mUnk_24->mUnk_1c = a1 << 0xc;
    a0->mUnk_24->mUnk_20 = a2 << 0xc;
    a0->mUnk_24->mUnk_24 = a1 + a3 << 0xc;
    a0->mUnk_24->mUnk_28 = a2 + a4 << 0xc;
}

// non-matching: size: 8 bytes larger (0x34 vs 0x2c); 6 words differ (first +0x0)
void func_0202b438(void) {
    s32 v1;
    u32 v2;

    v1 = (s32) data_020e0aa0;
    v2 = 0;
    do {
        *(s32 *) ((u8 *) data_020d56a0 + (v2 << 2)) = v1;
        v2++;
        v1 += 0x3c;
    } while (v2 < 0x200);
}

struct Unk0202b4b8X *func_0202b3f8(void) {
    s32 v1;
    struct Unk0202b4b8X *v2;
    s32 v3;

    if (*(s32 *) ((u8 *) data_020afa44) == (s32) data_020d5e9c) {
        func_02006440();
    }
    v1 = *(s32 *) ((u8 *) data_020afa44);
    v2 = (struct Unk0202b4b8X *) (*(s32 *) ((u8 *) v1));
    v3 = v1 + 4;
    *(s32 *) ((u8 *) data_020afa44) = v3;
    return v2;
}

// non-matching: regs, order: 3 words differ (first +0xc)
void func_0202b3d0(s32 *a0) {
    s32 v1;

    v1 = *(s32 *) ((u8 *) data_020afa44) - 4;
    *(s32 *) ((u8 *) data_020afa44) = v1;
    *(s32 *) ((u8 *) v1) = *(s32 *) ((u8 *) a0);
    *(s32 *) ((u8 *) a0) = 0;
}

// non-matching: size: 8 bytes larger (0x34 vs 0x2c); 6 words differ (first +0x0)
s32 func_0202b3a4(void) {
    s32 v1;
    u32 v2;

    v1 = (s32) data_020d5ea0;
    v2 = 0;
    do {
        *(s32 *) ((u8 *) data_020d52a0 + (v2 << 2)) = v1;
        v2++;
        v1 += 0x54;
    } while (v2 < 0x100);
    return (s32) data_020d52a0;
}

struct Unk0207754c *func_0202b364(void) {
    s32 v1;
    struct Unk0207754c *v2;
    s32 v3;

    if (*(s32 *) ((u8 *) data_020afa48) == (s32) data_020d569c) {
        func_02006440();
    }
    v1 = *(s32 *) ((u8 *) data_020afa48);
    v2 = (struct Unk0207754c *) (*(s32 *) ((u8 *) v1));
    v3 = v1 + 4;
    *(s32 *) ((u8 *) data_020afa48) = v3;
    return v2;
}

// non-matching: regs, order: 3 words differ (first +0xc)
void *func_0202b33c(void *a0) {
    s32 v1;

    v1 = *(s32 *) ((u8 *) data_020afa48) - 4;
    *(s32 *) ((u8 *) data_020afa48) = v1;
    *(s32 *) ((u8 *) v1) = *(s32 *) ((u8 *) a0);
    *(s32 *) ((u8 *) a0) = 0;
    return a0;
}

void func_0202b2e8(void) {
    data_020d529c = data_020db2a0;
    data_020d5298 = data_020db2a0;
    data_020d5294 = data_020e0aa0;
    data_020d5290 = 0;
    func_0202b3a4();
    func_0202b438();
}

// non-matching: regs, order: 10 words differ (first +0x8)
void func_0202b284(s32 a0) {
    s32 v1;
    struct Unk0206dd7c **v2;
    struct Unk0206dd7c *v3;
    struct Unk0206dd7c *v4;
    struct Unk0206dd7c *b0;

    v1 = 0;
    v2 = &b0;
    do {
        v3 = data_020d5298;
        v4 = &v3[v1];
        b0 = v4;
        if (v3[v1].mUnk_00 != 0 && (v4->mUnk_04 & a0) != 0) {
            func_0202b1a0(v2);
        }
        v1++;
    } while (v1 < 0x200);
}

// non-matching: frame, regs, order: 16 words differ (first +0x0)
struct Unk0206dd7c *func_0202b220(s32 a0) {
    s32 v1;
    struct Unk0202b220Z **v2;
    struct Unk0202b220Z *v3;
    struct Unk0202b220Z *v4;
    struct Unk0206dd7c *v5;
    s32 v6;
    struct Unk0202b220Z *b0;

    v1 = 0;
    v2 = &b0;
    do {
        v3 = (struct Unk0202b220Z *) data_020d5298;
        v4 = &v3[v1];
        b0 = v4;
        v5 = v3[v1].mUnk_00;
        if (v6 != 0 && (v5 = (struct Unk0206dd7c *) (v4->mUnk_04 & a0)) == 0) {
            v5 = func_0202b1a0((struct Unk0206dd7c **) v2);
        }
        v1++;
    } while (v1 < 0x200);
    return v5;
}

struct Unk0206dd7c *func_0202b1a0(struct Unk0206dd7c **a0) {
    struct Unk0206dd7c *v1;
    struct Unk0206dd7c *v2;
    struct Unk0206dd7c *v3;

    v1 = *a0;
    if (!v1) {
        return v1;
    }
    if ((u32) (v1->mUnk_00 - 3) <= 1) {
        data_020d5290 = data_020d5290 - 1;
    }
    v2 = *a0;
    if (v2->mUnk_28 != 0) {
        func_0202b33c(&v2->mUnk_28);
    }
    v3 = *a0;
    if (v3->mUnk_24 != 0) {
        func_0202b3d0((s32 *) (&v3->mUnk_24));
    }
    func_020537c4(*a0, 0, 0x2c);
    *a0 = 0;
    return 0;
}

// non-matching: regs, order: 13 words differ (first +0x8)
s32 func_0202b148(s32 a0) {
    s32 v1;
    struct Unk0206dd7c **v2;
    struct Unk0206dd7c *v3;
    s32 v4;
    struct Unk0206dd7c *b0;

    v1 = 0;
    v2 = &b0;
    do {
        v3 = data_020d5298;
        b0 = &v3[v1];
        v4 = v3[v1].mUnk_00;
        if (v4 == a0) {
            v4 = (s32) func_0202b1a0(v2);
        }
        v1++;
    } while (v1 < 0x200);
    return v4;
}

// non-matching: regs, order: 6 words differ (first +0xc)
void func_0202b0f0(void) {
    s32 v1;
    struct Unk0206dd7c **v2;
    struct Unk0206dd7c *b0;

    v1 = 0;
    v2 = &b0;
    do {
        b0 = &data_020d5298[v1];
        func_0202b1a0(v2);
        v1++;
    } while (v1 < 0x200);
    data_020d5290 = 0;
}

struct Unk0210bc6c *func_0202b014(struct Unk0210bc6c *a0, s32 a1, s32 a2, s32 a3) {
    a0->mUnk_06 = a1;
    a0->mUnk_08 = a2;
    a0->mUnk_0a = a3;
    return a0;
}

struct Unk0210bc6c *func_0202b004(struct Unk0210bc6c *a0, s32 a1, s32 a2, s32 a3) {
    a0->mUnk_1c = a1 | (a2 << 5) | (a3 << 0xa);
    return a0;
}

void func_0202afa0(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;

    for (v1 = 0; v1 < 0x200; v1++) {
        v2 = *(s32 *) ((u8 *) &data_020d5298);
        v3 = v2 + v1 * 0x2c;
        if (*(s32 *) ((u8 *) v2 + v1 * 0x2c) != 0) {
            if ((*(u16 *) ((u8 *) v3 + 4) & a0) == 0) {
                *(u16 *) ((u8 *) v3 + 6) = *(s16 *) ((u8 *) v3 + 6) + a1;
            }
            *(u16 *) ((u8 *) v3 + 8) = *(s16 *) ((u8 *) v3 + 8) + a2;
        }
    }
}

// non-matching: regs: 10 words differ (first +0x98)
void func_0202ae20(struct Unk0202ae20 *a0, struct Unk0202add4 *a1) {
    u32 v1;
    u32 v2;
    struct Unk0202bf38 *v3;
    s32 v4;
    s32 v5;

    if (a0->mUnk_00 == 2) {
        a1->mUnk_00 = a0->mUnk_06;
        func_0202ad9c((s16 *) a1, 0, 0x100);
        a1->mUnk_02 = a0->mUnk_08;
        func_0202ad9c(&a1->mUnk_02, 0, 0xc0);
        a1->mUnk_04 = a0->mUnk_06 + a0->mUnk_14;
        func_0202ad9c(&a1->mUnk_04, 0, 0x100);
        a1->mUnk_06 = a0->mUnk_08 + a0->mUnk_16;
        func_0202ad9c(&a1->mUnk_06, 0, 0xc0);
        return;
    }
    v1 = a0->mUnk_14;
    v2 = a0->mUnk_16;
    if ((a0->mUnk_04 & 0x80) != 0) {
        v3 = &((struct Unk02076e58 *) NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) a0->mUnk_20->mUnk_20, a0->mUnk_18))
                  ->mUnk_08;
        a1->mUnk_00 = a0->mUnk_06 + v3->mUnk_04;
        a1->mUnk_02 = a0->mUnk_08 + v3->mUnk_06;
        a1->mUnk_04 = a1->mUnk_00 + a0->mUnk_14;
        a1->mUnk_06 = a1->mUnk_02 + a0->mUnk_16;
    } else {
        v4 = v1 + (v1 >> 0x1f);
        v5 = v2 + (v2 >> 0x1f);
        a1->mUnk_00 = a0->mUnk_06 - (v4 >> 1);
        a1->mUnk_02 = a0->mUnk_08 - (v5 >> 1);
        a1->mUnk_04 = a0->mUnk_06 + (v4 >> 1);
        a1->mUnk_06 = a0->mUnk_08 + (v5 >> 1);
    }
    func_0202ad9c((s16 *) a1, 0, 0x100);
    func_0202ad9c(&a1->mUnk_02, 0, 0xc0);
    func_0202ad9c(&a1->mUnk_04, 0, 0x100);
    func_0202ad9c(&a1->mUnk_06, 0, 0xc0);
}
