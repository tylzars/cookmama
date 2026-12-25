#include "main/code_0202d308.h"
#include "code_02076bd8.h"
#include "code_02076e84.h"
#include "code_02076fc8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

NNSG2dBinaryFileHeader *func_0202dfa0(u8 *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076e84(v1, a1);
    return v1;
}

NNSG2dBinaryFileHeader *func_0202df68(u8 *a0, u8 *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076d50(v1, (s32 *) a1);
    return v1;
}

struct Unk020d34c4 *func_0202df58(s32 a0) {
    return data_021008bc[a0];
}

// non-matching: regs: 3 words differ (first +0x0)
s32 func_0202df00(s32 a0) {
    struct Unk020e8fdcB *v1;
    s32 v2;

    v1 = &data_020e8fdc[a0 - 3].mUnk_00[1];
    v2 = 1;
    do {
        if (v1->mUnk_00 == 0 && v1->mUnk_0c[0].mUnk_03 == 0) {
            return v2;
        }
        v2++;
        v1++;
    } while (v2 < 0x14);
    return -1;
}

// non-matching: regs: 4 words differ (first +0x50)
void func_0202de6c(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020e8fdcB *v4;
    struct Unk0210bc6c *v6;

    v1 = a0 - 3;
    if (a1 < 0) {
        return;
    }
    v2 = 0;
    v3 = data_020e8fe6[v1].mUnk_00[a1].mUnk_00;
    if (v3 <= 0) {
        return;
    }
    v4 = &data_020e8fdc[v1].mUnk_00[a1];
    do {
        func_0202bb50(v4->mUnk_0c[v2].mUnk_10, 0);
        v6 = v4->mUnk_0c[v2].mUnk_10;
        v2++;
        v6->mUnk_04 |= a2;
    } while (v2 < v4->mUnk_0a);
}

// non-matching: regs, order: 18 words differ (first +0x8)
void func_0202ddc4(s32 a0, s32 a1) {
    struct Unk020e8fdcB *v1;
    s32 v2;
    s32 v4;
    u16 b0[2];

    v1 = data_020e8fdc[a0 - 3].mUnk_00;
    v2 = 0;
    b0[1] = data_02081994[1];
    b0[0] = data_02081994[0];
    do {
        if (v1->mUnk_00 != 0) {
            for (v4 = 0; v4 < v1->mUnk_0a; v4++) {
                v1->mUnk_0c[v4].mUnk_10->mUnk_1a = b0[a1];
            }
        }
        v2++;
        v1++;
    } while (v2 < 0x14);
}

void *func_0202dd68(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020e8fdcB *v4;
    void *v5;

    v1 = a0 + 1;
    v2 = a0 - 3;
    if (a0 >= v1) {
        return (void *) v1;
    }
    v3 = 0;
    v4 = data_020e8fdc[v2].mUnk_00;
    do {
        v5 = func_0202dcb0(a0, v3);
        v3++;
        v4->mUnk_00 = 0;
        v4++;
    } while (v3 < 0x14);
    return v5;
}

void func_0202dd48(void) {
    func_0202dd68(3);
    func_0202dd68(4);
}

// non-matching: size: 8 bytes smaller (0x90 vs 0x98); 21 words differ (first +0x10)
void *func_0202dcb0(s32 a0, s32 a1) {
    struct Unk020e8fdcB *v1;
    void *v2;
    struct Unk020e8fdcB *v3;
    s32 v4;
    s32 v5;

    v1 = data_020e8fdc[a0 - 3].mUnk_00;
    v2 = (void *) v1[a1].mUnk_00;
    v3 = &v1[a1];
    if (v2 == 0) {
        return v2;
    }
    v4 = 0;
    v5 = data_020e8fe6[a0 - 3].mUnk_00[a1].mUnk_00;
    if (v5 > 0) {
        do {
            func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_0c[v4].mUnk_10));
            v4++;
        } while (v4 < v3->mUnk_0a);
    }
    v1 = data_020e8fdc[a0 - 3].mUnk_00;
    v1[a1].mUnk_00 = 0;
    return func_020537c4(&v1[a1], 0, 0x96c);
}

void func_0202dc24(void) {
    struct Unk0202dc24W *v1;
    struct Unk020e8fdcB *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_0c;
    if (v2->mUnk_00 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v3 = v2->mUnk_08;
    v4 = v1->mUnk_1c;
    if (v4 < v3) {
        return;
    }
    v5 = v1->mUnk_20;
    v1->mUnk_20 = v5 + 1;
    v2->mUnk_0c[(s16) v5].mUnk_10->mUnk_1a = 0x1f;
    v6 = v2->mUnk_0a;
    v7 = v1->mUnk_20;
    if (v7 >= v6) {
        v1->mUnk_10 = 1;
        v2->mUnk_00 = 2;
    }
}

// non-matching: size: 8 bytes larger (0x108 vs 0x100); 39 words differ (first +0x8)
void func_0202db24(char *a0, s32 a1) {
    s32 v1;
    u32 v2;
    u32 v3;
    u8 *v4;
    s32 v5;
    u32 v6;
    u8 *v7;
    char *v8;
    u32 v9;
    u32 v10;
    s32 v11;
    s32 v12;
    u32 v13;
    s32 v14;
    u8 *v15;
    u8 b0[240];

    v1 = 0;
    v2 = func_020537a0(a0);
    func_020537c4(b0, v1, 0xf0);
    v3 = 0;
    if (v2 > 0) {
        v4 = b0;
        do {
            v5 = a0[v3];
            v3++;
            *v4 = v5;
            v4++;
        } while (v3 < v2);
    }
    v6 = 0;
    if (v2 <= 0) {
        return;
    }
    v7 = b0;
    while (*(s8 *) v7 != 0x6e) {
        v6++;
        v7++;
        if (v6 >= v2) {
            return;
        }
    }
    v8 = func_0202da0c(a1);
    v9 = func_020537a0(v8);
    v10 = 0;
    if (v9 > 0) {
        do {
            v11 = v8[v10];
            v12 = v6 + v10;
            v10++;
            a0[v12] = v11;
        } while (v10 < v9);
    }
    v13 = v6 + 1;
    v14 = v6 + v10;
    if (v13 >= v2) {
        return;
    }
    v15 = b0 + v13;
    do {
        v13++;
        a0[v14 + v1] = *(s8 *) v15;
        v1++;
        v15++;
    } while (v13 < v2);
}

// non-matching: size: 4 bytes smaller (0x114 vs 0x118); 28 words differ (first +0x30)
char *func_0202da0c(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v6;
    s32 v7;
    struct Unk0202da0cZ b0;

    b0 = data_02081998;
    v1 = 1;
    if (a0 > 0) {
        do {
            v2 = v1 * 0xa;
            v1 = v2;
        } while ((s32) a0 / v2 > 0);
    }
    v3 = v1;
    v4 = v3 / 0xa;
    func_020537c4(data_020afa78, 0, 4);
    if (a0 == 0) {
        func_020537b8(data_020afa78, (u8 *) b0.mUnk_00[0]);
    } else if (a0 > 0) {
        while (TRUE) {
            v6 = (s32) a0 / v4;
            func_020537b8(data_020afa78, (u8 *) b0.mUnk_00[v6 % 0xa]);
            if (v4 > 1) {
                v7 = v4;
                v4 = v7 / 0xa;
                continue;
            }
            break;
        }
    }
    return (char *) data_020afa78;
}

// non-matching: size: 20 bytes smaller (0xb0 vs 0xc4); 26 words differ (first +0xc)
void func_0202d948(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020e8fdcB *v4;

    v1 = a0 - 3;
    v2 = 0;
    v3 = data_020e8fe6[v1].mUnk_00[a1].mUnk_00;
    if (v3 > 0) {
        v4 = &data_020e8fdc[v1].mUnk_00[a1];
        do {
            func_0202d74c(v4, v2);
            v2++;
        } while (v2 < v4->mUnk_0a);
    }
    data_020e8fde[v1].mUnk_00[a1].mUnk_00 = 1;
    func_0202f488(func_0202d574, 0x10, &data_020e8fdc[v1].mUnk_00[a1])->mUnk_14 = (s32(*)()) func_0202d92c;
}

void func_0202d92c(struct Unk0202d92cZ *a0) {
    func_020537c4(a0->mUnk_0c->mUnk_0c, 0, 0x960);
}

// non-matching: size: 8 bytes smaller (0x1d8 vs 0x1e0); 9 words differ (first +0x15c)
void func_0202d74c(struct Unk020e8fdcB *a0, s32 a1) {
    struct Unk020e8fdcC *v2;
    struct Unk021139dc *v3;
    u16 v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;
    s32 v8;

    v2 = &a0->mUnk_0c[a1];
    v2->mUnk_00 = v2->mUnk_10->mUnk_08;
    v2->mUnk_01 = v2->mUnk_10->mUnk_08 - 6;
    v2->mUnk_02 = 1;
    v2->mUnk_08 = 0;
    v2->mUnk_05 = 1;
    v2->mUnk_0c = a1;
    if (v2->mUnk_04 != 0) {
        if (a1 == 0) {
            if (a0->mUnk_0c[a0->mUnk_0a - 1].mUnk_04 == 4) {
                v3 = func_0206eab8();
                v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
                v4 = (u32) ((v3->mUnk_00 >> 0x10) * 0xa) >> 0x10;
                if (v4 % 3 == 0) {
                    v5 = func_0206eab8();
                    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                    v2->mUnk_06 = (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0x3c) >> 0x10) + 0x10;
                    v6 = func_0206eab8();
                    v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                    if ((u16) ((u32) ((v6->mUnk_00 >> 0x10) * 3) >> 0x10) != 0) {
                        v2->mUnk_03 = 2;
                    } else {
                        v7 = func_0206eab8();
                        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
                        v2->mUnk_03 = (u16) (v7->mUnk_00 >> 0x10 >> 0xf) + 1;
                    }
                    v2->mUnk_08 = 0;
                    v2->mUnk_04 = 0;
                    return;
                }
            }
            v2->mUnk_06 = 0;
        } else {
            v8 = a0->mUnk_0c[0].mUnk_06;
            if (v8 != 0) {
                v2->mUnk_06 = v8 + (a1 << 2);
                v2->mUnk_03 = a0->mUnk_0c[0].mUnk_03;
                v2->mUnk_08 = 0;
                v2->mUnk_04 = 0;
                return;
            }
        }
        v2->mUnk_06 = 0;
        return;
    }
    v2->mUnk_06 = (a1 << 2) + 0xa;
}

// non-matching: regs: 37 words differ (first +0xc)
void func_0202d574(void) {
    struct Unk0202d574X *v1;
    struct Unk020e8fdcB *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    u32 v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    s32 v13;
    u32 v14;
    s32 v15;

    v1 = func_0202f368();
    v2 = v1->mUnk_0c;
    if (v2->mUnk_00 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    v3 = 0;
    v4 = v2->mUnk_0a;
    if (v4 > 0) {
        do {
            if (v2->mUnk_0c[v3].mUnk_04 == 4) {
                func_0202d74c(v2, v3);
            } else {
                if ((u32) v2->mUnk_0c[v3].mUnk_08 > v2->mUnk_0c[v3].mUnk_06 &&
                    v1->mUnk_1c % v2->mUnk_0c[v3].mUnk_03 == 0) {
                    if (v2->mUnk_0c[v3].mUnk_00 > v2->mUnk_0c[v3].mUnk_01) {
                        v6 = v2->mUnk_0c[v3].mUnk_10;
                        v6->mUnk_08 = v6->mUnk_08 - v2->mUnk_0c[v3].mUnk_02;
                        v7 = v2->mUnk_0c[v3].mUnk_10;
                        v8 = v2->mUnk_0c[v3].mUnk_01;
                        if (v7->mUnk_08 <= v8) {
                            v7->mUnk_08 = v8;
                            v9 = v2->mUnk_0c[v3].mUnk_04;
                            if (v9 >= 3) {
                                v2->mUnk_0c[v3].mUnk_04 = 4;
                                if (v2->mUnk_02 == 0) {
                                    if (v3 == v2->mUnk_0a - 1) {
                                        v1->mUnk_10 = 1;
                                    }
                                } else {
                                    func_0202d74c(v2, v3);
                                }
                            } else {
                                v2->mUnk_0c[v3].mUnk_04 = v9 + 1;
                                v10 = v2->mUnk_0c[v3].mUnk_00;
                                v2->mUnk_0c[v3].mUnk_00 = v2->mUnk_0c[v3].mUnk_01;
                                v2->mUnk_0c[v3].mUnk_01 = v10;
                            }
                        }
                    } else {
                        v11 = v2->mUnk_0c[v3].mUnk_10;
                        v11->mUnk_08 = v11->mUnk_08 + v2->mUnk_0c[v3].mUnk_02;
                        v12 = v2->mUnk_0c[v3].mUnk_10;
                        v13 = v2->mUnk_0c[v3].mUnk_01;
                        if (v12->mUnk_08 >= v13) {
                            v12->mUnk_08 = v13;
                            v14 = v2->mUnk_0c[v3].mUnk_04;
                            if (v14 >= 3) {
                                v2->mUnk_0c[v3].mUnk_04 = 4;
                                if (v2->mUnk_02 == 0) {
                                    if (v3 == v2->mUnk_0a - 1) {
                                        v1->mUnk_10 = 1;
                                    }
                                } else {
                                    func_0202d74c(v2, v3);
                                }
                            } else {
                                v2->mUnk_0c[v3].mUnk_04 = v14 + 1;
                                v15 = v2->mUnk_0c[v3].mUnk_00;
                                v2->mUnk_0c[v3].mUnk_00 = v2->mUnk_0c[v3].mUnk_01;
                                v2->mUnk_0c[v3].mUnk_01 = v15;
                            }
                        }
                    }
                }
                v2->mUnk_0c[v3].mUnk_08++;
            }
            v3++;
        } while (v3 < v2->mUnk_0a);
    }
    v1->mUnk_1c = v1->mUnk_1c + 1;
}

s32 func_0202d4f8(struct Unk0202d4f8 *a0, void *a1) {
    s32 v1;

    v1 = func_0202d308(a0->mUnk_00, a0->mUnk_04, a0->mUnk_06, a0->mUnk_08, a1, a0->mUnk_18, a0->mUnk_0a, a0->mUnk_0c,
                       a0->mUnk_10);
    if (a0->mUnk_14 == 1) {
        func_0202d948(a0->mUnk_00, v1);
    }
    func_0202de6c(a0->mUnk_00, v1, 0x800);
    return v1;
}

// non-matching: size, frame: 160 bytes larger (0x290 vs 0x1f0); 97 words differ (first +0x1c)
s32 func_0202d308(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, u8 *a5, s32 a6, s32 a7, s32 a8) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u8 *v7;
    s32 v8;
    s32 v9;
    struct Unk020e8fdcB *v13;
    s32 v14;
    u8 *v15;
    s32 v16;
    s32 v17;
    u8 *v18;
    s32 v19;
    s32 v20;
    u8 b44[240];

    v1 = a1;
    a4 = a4;
    v2 = 0;
    a7 = a7;
    v3 = a2;
    v4 = a3;
    v5 = v2;
    v6 = a0 - 3;
    v7 = a5;
    a8 = a8;
    v8 = func_0202df00(a0);
    v9 = v8;
    if (v8 == -1) {
        return v8;
    }
    v13 = &data_020e8fdc[v6].mUnk_00[v9];
    v13->mUnk_00 = 1;
    data_020e8fe4[v6].mUnk_00[v9].mUnk_00 = a6;
    data_020e8fe0[v6].mUnk_00[v9].mUnk_00 = a0;
    v14 = v2;
    data_020e8fe6[v6].mUnk_00[v9].mUnk_00 = v14;
    v15 = b44;
    v16 = 0xf0;
l49:;
    while (TRUE) {
        func_020537c4(v15, v14, v16);
        v17 = v14;
        if (v2 <= v5) {
            v18 = v15;
            while (TRUE) {
                v19 = *(s8 *) v7;
                switch (v19) {
                    default:
                        if (v19 == 0xa) {
                            v20 = *(s8 *) v18;
                            if (v19 == 0xa) {
                                v7++;
                            }
                            v2++;
                            v7++;
                            if (v20 == 0x20) {
                                *v18 = v14;
                            }
                        }
                        break;
                    case 0x24:
                        v20 = *(s8 *) v18;
                        if (v19 == 0xa) {
                            v7++;
                        }
                        v2++;
                        v7++;
                        if (v20 == 0x20) {
                            *v18 = v14;
                        }
                        break;
                    case 0:
                        if (v17 != 0) {
                            func_0202cfb4(a0, v1, v3, v4, a4, v15, a6, a7, a8, v9);
                            v3 = (s16) (v3 + 0x11);
                            v5++;
                            goto l49;
                        }
                        if (a6 >= 0) {
                            func_0202f488((void (*)()) func_0202dc24, 0x10, v13);
                            return v9;
                        }
                        return v9;
                }
                if (v2 == v5) {
                    if (v17 == 0 && *(s8 *) v7 == 0x20) {
                        v7++;
                        if (v2 <= v5) {
                            continue;
                        }
                        break;
                    }
                    v17++;
                    *v18 = *(s8 *) v7;
                    v18++;
                }
                if (v2 <= v5) {
                    v7++;
                    continue;
                }
                break;
            }
        }
        if (v17 != 0) {
            func_0202cfb4(a0, v1, v3, v4, a4, v15, a6, a7, a8, v9);
            v3 = (s16) (v3 + 0x11);
            v5++;
            continue;
        }
        break;
    }
    if (a6 >= 0) {
        func_0202f488((void (*)()) func_0202dc24, 0x10, v13);
    }
    return v9;
}
