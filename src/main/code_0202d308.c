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
    s32 v1;
    s32 v2;

    v1 = (a0 - 3) * 0xbc70 + (s32) data_020e8fdc + 0x96c;
    v2 = 1;
    do {
        if (*(u16 *) ((u8 *) v1) == 0 && *(u8 *) ((u8 *) v1 + 0xf) == 0) {
            return v2;
        }
        v2++;
        v1 += 0x96c;
    } while (v2 < 0x14);
    return -1;
}

// non-matching: regs, sched: 8 words differ (first +0x1c)
void func_0202de6c(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = a0 - 3;
    if (a1 < 0) {
        return;
    }
    v2 = 0;
    v3 = *(u16 *) ((u8 *) data_020e8fe6 + a1 * 0x96c + v1 * 0xbc70);
    if (v3 <= 0) {
        return;
    }
    v4 = v1 * 0xbc70 + (s32) data_020e8fdc + a1 * 0x96c;
    v5 = v4;
    do {
        func_0202bb50((void *) (*(s32 *) ((u8 *) v4 + 0x1c)), 0);
        v6 = *(s32 *) ((u8 *) v4 + 0x1c);
        v2++;
        v4 += 0x14;
        *(u16 *) ((u8 *) v6 + 4) |= a2;
    } while (v2 < *(u16 *) ((u8 *) v5 + 0xa));
}

// non-matching: size, frame: 8 bytes larger (0xb0 vs 0xa8); 27 words differ (first +0x0)
void func_0202ddc4(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u8 b0[4];

    v1 = (a0 - 3) * 0xbc70 + (s32) data_020e8fdc;
    v2 = 0;
    v3 = (s32) b0;
    *(u16 *) ((u8 *) b0 + 2) = *(u16 *) ((u8 *) data_02081994 + 2);
    *(u16 *) ((u8 *) b0) = *(u16 *) ((u8 *) data_02081994);
    do {
        if (*(u16 *) ((u8 *) v1) != 0) {
            v4 = 0;
            v5 = *(u16 *) ((u8 *) v1 + 0xa);
            if (v5 > 0) {
                v6 = *(u16 *) ((u8 *) v3 + (a1 << 1));
                v7 = v1;
                do {
                    v4++;
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v7 + 0x1c) + 0x1a) = v6;
                    v7 += 0x14;
                } while (v4 < *(u16 *) ((u8 *) v1 + 0xa));
            }
        }
        v2++;
        v1 += 0x96c;
    } while (v2 < 0x14);
}

void *func_0202dd68(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    void *v5;

    v1 = a0 + 1;
    v2 = a0 - 3;
    if (a0 >= v1) {
        return (void *) v1;
    }
    v3 = 0;
    v4 = v2 * 0xbc70 + (s32) data_020e8fdc;
    do {
        v5 = func_0202dcb0(a0, v3);
        v3++;
        *(u16 *) ((u8 *) v4) = 0;
        v4 += 0x96c;
    } while (v3 < 0x14);
    return v5;
}

void func_0202dd48(void) {
    func_0202dd68(3);
    func_0202dd68(4);
}

// non-matching: size: 8 bytes smaller (0x90 vs 0x98); 22 words differ (first +0x10)
void *func_0202dcb0(s32 a0, s32 a1) {
    s32 v1;
    void *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = (a0 - 3) * 0xbc70 + (s32) data_020e8fdc;
    v2 = (void *) (*(u16 *) ((u8 *) v1 + a1 * 0x96c));
    v3 = v1 + a1 * 0x96c;
    if (v2 == 0) {
        return v2;
    }
    v4 = 0;
    v5 = *(u16 *) ((u8 *) data_020e8fe6 + a1 * 0x96c + (a0 - 3) * 0xbc70);
    if (v5 > 0) {
        v6 = v3 + 0x1c;
        do {
            func_0202b1a0((struct Unk0206dd7c **) v6);
            v4++;
            v6 += 0x14;
        } while (v4 < *(u16 *) ((u8 *) v3 + 0xa));
    }
    v7 = (a0 - 3) * 0xbc70 + (s32) data_020e8fdc;
    *(u16 *) ((u8 *) v7 + a1 * 0x96c) = 0;
    return func_020537c4((void *) (v7 + a1 * 0x96c), 0, 0x96c);
}

void func_0202dc24(void) {
    struct Unk0202dc24W *v1;
    struct Unk0202dc24X *v2;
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
    v2->mUnk_1c[(s16) v5].mUnk_00->mUnk_1a = 0x1f;
    v6 = v2->mUnk_0a;
    v7 = v1->mUnk_20;
    if (v7 >= v6) {
        v1->mUnk_10 = 1;
        v2->mUnk_00 = 2;
    }
}

// non-matching: size: 8 bytes larger (0x108 vs 0x100); 46 words differ (first +0x8)
void func_0202db24(char *a0, s32 a1) {
    s32 v1;
    u32 v2;
    u32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    s32 v7;
    char *v8;
    u32 v9;
    u32 v10;
    s32 v11;
    s32 v12;
    u32 v13;
    s32 v14;
    s32 v15;
    u8 b0[240];

    v1 = 0;
    v2 = func_020537a0(a0);
    func_020537c4((void *) ((s32) b0), v1, 0xf0);
    v3 = 0;
    if (v2 > 0) {
        v4 = (s32) b0;
        do {
            v5 = *(s8 *) ((u8 *) a0 + v3);
            v3++;
            *(u8 *) ((u8 *) v4) = v5;
            v4++;
        } while (v3 < v2);
    }
    v6 = 0;
    if (v2 <= 0) {
        return;
    }
    v7 = (s32) b0;
    while (*(s8 *) ((u8 *) v7) != 0x6e) {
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
            v11 = *(s8 *) ((u8 *) v8 + v10);
            v12 = v6 + v10;
            v10++;
            *(u8 *) ((u8 *) a0 + v12) = v11;
        } while (v10 < v9);
    }
    v13 = v6 + 1;
    v14 = v6 + v10;
    if (v13 >= v2) {
        return;
    }
    v15 = (s32) b0 + v13;
    do {
        v13++;
        *(u8 *) ((u8 *) a0 + v14 + v1) = *(s8 *) ((u8 *) v15);
        v1++;
        v15++;
    } while (v13 < v2);
}

// non-matching: size: 4 bytes smaller (0x114 vs 0x118); 30 words differ (first +0x30)
char *func_0202da0c(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u8 b0[44];

    *(struct Unk0202da0cZ *) ((u8 *) b0) = *(struct Unk0202da0cZ *) ((u8 *) data_02081998);
    v1 = 1;
    if (a0 > 0) {
        do {
            v2 = v1 * 0xa;
            v1 = v2;
        } while ((s32) a0 / v2 > 0);
    }
    v3 = v1;
    v4 = v3 / 0xa;
    func_020537c4((void *) ((s32) data_020afa78), 0, 4);
    if (a0 == 0) {
        func_020537b8((u8 *) ((s32) data_020afa78), (u8 *) (*(s32 *) ((u8 *) b0)));
    } else if (a0 > 0) {
        v5 = (s32) b0;
        while (TRUE) {
            v6 = (s32) a0 / v4;
            func_020537b8((u8 *) ((s32) data_020afa78), (u8 *) (*(s32 *) ((u8 *) v5 + (v6 % 0xa << 2))));
            if (v4 > 1) {
                v7 = v4;
                v4 = v7 / 0xa;
                continue;
            }
            break;
        }
    }
    return (char *) ((s32) data_020afa78);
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
        v4 = &((struct Unk020e8fdc *) data_020e8fdc)[v1].mUnk_00[a1];
        do {
            func_0202d74c((s32) v4, v2);
            v2++;
        } while (v2 < v4->mUnk_0a);
    }
    data_020e8fde[v1].mUnk_00[a1].mUnk_00 = 1;
    func_0202f488(func_0202d574, 0x10, &((struct Unk020e8fdc *) data_020e8fdc)[v1].mUnk_00[a1])->mUnk_14 =
        (s32(*)()) func_0202d92c;
}

void func_0202d92c(struct Unk0202d92cZ *a0) {
    func_020537c4((void *) (a0->mUnk_0c + 0xc), 0, 0x960);
}

// non-matching: size: 8 bytes smaller (0x1d8 vs 0x1e0); 9 words differ (first +0x15c)
void func_0202d74c(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    u16 v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;
    s32 v8;

    v1 = a0 + 0xc;
    v2 = v1 + a1 * 0x14;
    *(u8 *) ((u8 *) v1 + a1 * 0x14) = *(s16 *) ((u8 *) *(s32 *) ((u8 *) v2 + 0x10) + 8);
    *(u8 *) ((u8 *) v2 + 1) = *(s16 *) ((u8 *) *(s32 *) ((u8 *) v2 + 0x10) + 8) - 6;
    *(u8 *) ((u8 *) v2 + 2) = 1;
    *(u16 *) ((u8 *) v2 + 8) = 0;
    *(u8 *) ((u8 *) v2 + 5) = 1;
    *(s32 *) ((u8 *) v2 + 0xc) = a1;
    if (*(u8 *) ((u8 *) v2 + 4) != 0) {
        if (a1 == 0) {
            if (*(u8 *) ((u8 *) a0 + (*(u16 *) ((u8 *) a0 + 0xa) - 1) * 0x14 + 0x10) == 4) {
                v3 = func_0206eab8();
                *(s32 *) ((u8 *) v3) = *(s32 *) ((u8 *) v3 + 4) * *(s32 *) ((u8 *) v3) + *(s32 *) ((u8 *) v3 + 8);
                v4 = (u32) (((u32) * (s32 *) ((u8 *) v3) >> 0x10) * 0xa) >> 0x10;
                if (v4 % 3 == 0) {
                    v5 = func_0206eab8();
                    *(s32 *) ((u8 *) v5) = *(s32 *) ((u8 *) v5 + 4) * *(s32 *) ((u8 *) v5) + *(s32 *) ((u8 *) v5 + 8);
                    *(u16 *) ((u8 *) v2 + 6) =
                        (u16) ((u32) (((u32) * (s32 *) ((u8 *) v5) >> 0x10) * 0x3c) >> 0x10) + 0x10;
                    v6 = func_0206eab8();
                    *(s32 *) ((u8 *) v6) = *(s32 *) ((u8 *) v6 + 4) * *(s32 *) ((u8 *) v6) + *(s32 *) ((u8 *) v6 + 8);
                    if ((u16) ((u32) (((u32) * (s32 *) ((u8 *) v6) >> 0x10) * 3) >> 0x10) != 0) {
                        *(u8 *) ((u8 *) v2 + 3) = 2;
                    } else {
                        v7 = func_0206eab8();
                        *(s32 *) ((u8 *) v7) =
                            *(s32 *) ((u8 *) v7 + 4) * *(s32 *) ((u8 *) v7) + *(s32 *) ((u8 *) v7 + 8);
                        *(u8 *) ((u8 *) v2 + 3) = (u16) ((u32) * (s32 *) ((u8 *) v7) >> 0x10 >> 0xf) + 1;
                    }
                    *(u16 *) ((u8 *) v2 + 8) = 0;
                    *(u8 *) ((u8 *) v2 + 4) = 0;
                    return;
                }
            }
            *(u16 *) ((u8 *) v2 + 6) = 0;
        } else {
            v8 = *(u16 *) ((u8 *) a0 + 0x12);
            if (v8 != 0) {
                *(u16 *) ((u8 *) v2 + 6) = v8 + (a1 << 2);
                *(u8 *) ((u8 *) v2 + 3) = *(u8 *) ((u8 *) a0 + 0xf);
                *(u16 *) ((u8 *) v2 + 8) = 0;
                *(u8 *) ((u8 *) v2 + 4) = 0;
                return;
            }
        }
        *(u16 *) ((u8 *) v2 + 6) = 0;
        return;
    }
    *(u16 *) ((u8 *) v2 + 6) = (a1 << 2) + 0xa;
}

// non-matching: regs: 37 words differ (first +0xc)
void func_0202d574(void) {
    struct Unk0202d574X *v1;
    struct Unk0202d574Y *v2;
    s32 v3;
    s32 v4;
    struct Unk0202d574Y *v5;
    struct Unk0202d574Z *v6;
    struct Unk0202d574Z *v7;
    s32 v8;
    u32 v9;
    s32 v10;
    struct Unk0202d574Z *v11;
    struct Unk0202d574Z *v12;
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
        v5 = v2;
        do {
            if (v5->mUnk_10 == 4) {
                func_0202d74c((s32) v2, v3);
            } else {
                if ((u32) * (u16 *) ((u8 *) v5 + 0x14) > v5->mUnk_12 && v1->mUnk_1c % v5->mUnk_0f == 0) {
                    if (v5->mUnk_0c > v5->mUnk_0d) {
                        v6 = *(struct Unk0202d574Z **) ((u8 *) v5 + 0x1c);
                        v6->mUnk_08 = v6->mUnk_08 - v5->mUnk_0e;
                        v7 = *(struct Unk0202d574Z **) ((u8 *) v5 + 0x1c);
                        v8 = v5->mUnk_0d;
                        if (v7->mUnk_08 <= v8) {
                            v7->mUnk_08 = v8;
                            v9 = v5->mUnk_10;
                            if (v9 >= 3) {
                                v5->mUnk_10 = 4;
                                if (v2->mUnk_02 == 0) {
                                    if (v3 == v2->mUnk_0a - 1) {
                                        v1->mUnk_10 = 1;
                                    }
                                } else {
                                    func_0202d74c((s32) v2, v3);
                                }
                            } else {
                                v5->mUnk_10 = v9 + 1;
                                v10 = v5->mUnk_0c;
                                v5->mUnk_0c = v5->mUnk_0d;
                                v5->mUnk_0d = v10;
                            }
                        }
                    } else {
                        v11 = *(struct Unk0202d574Z **) ((u8 *) v5 + 0x1c);
                        v11->mUnk_08 = v11->mUnk_08 + v5->mUnk_0e;
                        v12 = *(struct Unk0202d574Z **) ((u8 *) v5 + 0x1c);
                        v13 = v5->mUnk_0d;
                        if (v12->mUnk_08 >= v13) {
                            v12->mUnk_08 = v13;
                            v14 = v5->mUnk_10;
                            if (v14 >= 3) {
                                v5->mUnk_10 = 4;
                                if (v2->mUnk_02 == 0) {
                                    if (v3 == v2->mUnk_0a - 1) {
                                        v1->mUnk_10 = 1;
                                    }
                                } else {
                                    func_0202d74c((s32) v2, v3);
                                }
                            } else {
                                v5->mUnk_10 = v14 + 1;
                                v15 = v5->mUnk_0c;
                                v5->mUnk_0c = v5->mUnk_0d;
                                v5->mUnk_0d = v15;
                            }
                        }
                    }
                }
                (*(u16 *) ((u8 *) v5 + 0x14))++;
            }
            v3++;
            v5++;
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

// non-matching: size, frame: 160 bytes larger (0x290 vs 0x1f0); 101 words differ (first +0x1c)
s32 func_0202d308(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, u8 *a5, s32 a6, s32 a7, s32 a8) {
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
    struct Unk020e8fdcB *v13;
    s32 v14;
    void *v15;
    s32 v16;
    s32 v17;
    s32 v18;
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
    v7 = (s32) a5;
    a8 = a8;
    v8 = func_0202df00(a0);
    v9 = v8;
    if (v8 == -1) {
        return v8;
    }
    v10 = v6 * 0xbc70;
    v11 = v9 * 0x96c;
    v12 = v10 + (s32) data_020e8fdc;
    *(u16 *) ((u8 *) v12 + v11) = 1;
    v13 = (struct Unk020e8fdcB *) (v12 + v11);
    *(u16 *) ((u8 *) data_020e8fe4 + v11 + v10) = a6;
    *(s32 *) ((u8 *) data_020e8fe0 + v11 + v10) = a0;
    v14 = v2;
    *(u16 *) ((u8 *) data_020e8fe6 + v11 + v10) = v14;
    v15 = (void *) ((s32) b44);
    v16 = 0xf0;
l49:;
    while (TRUE) {
        func_020537c4(v15, v14, v16);
        v17 = v14;
        if (v2 <= v5) {
            v18 = (s32) v15;
            while (TRUE) {
                v19 = *(s8 *) ((u8 *) v7);
                switch (v19) {
                    default:
                        if (v19 == 0xa) {
                            v20 = *(s8 *) ((u8 *) v18);
                            if (v19 == 0xa) {
                                v7++;
                            }
                            v2++;
                            v7++;
                            if (v20 == 0x20) {
                                *(u8 *) ((u8 *) v18) = v14;
                            }
                        }
                        break;
                    case 0x24:
                        v20 = *(s8 *) ((u8 *) v18);
                        if (v19 == 0xa) {
                            v7++;
                        }
                        v2++;
                        v7++;
                        if (v20 == 0x20) {
                            *(u8 *) ((u8 *) v18) = v14;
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
                            func_0202f488((void (*)())((s32) func_0202dc24), 0x10, v13);
                            return v9;
                        }
                        return v9;
                }
                if (v2 == v5) {
                    if (v17 == 0 && *(s8 *) ((u8 *) v7) == 0x20) {
                        v7++;
                        if (v2 <= v5) {
                            continue;
                        }
                        break;
                    }
                    v17++;
                    *(u8 *) ((u8 *) v18) = *(s8 *) ((u8 *) v7);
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
        func_0202f488((void (*)())((s32) func_0202dc24), 0x10, v13);
    }
    return v9;
}
