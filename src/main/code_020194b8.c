#include "main/code_020194b8.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201f1a4.h"
#include "main/code_02021b44.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"

// non-matching: frame, pool, regs, order: 231 words differ (first +0x0)
void func_02019c34(void) {
    s16 *v22;
    s32 v21;
    s32 v20;
    s32 v19;
    struct Unk020a7358 *v18;
    s32 v17;
    s32 v16;
    s32 v15;
    s16 *v14;
    s32 v13;
    s32 v12;
    s16 *v11;
    s32 v10;
    s32 v9;
    struct Unk020a7358 *v8;
    s32 v7;
    u16 *v6;
    s16 *v5;
    s32 v4;
    s32 v3;
    struct Unk02019c34W *v2;
    s32 (**v1)();

    v1 = func_0202f368();
    v2 = (struct Unk02019c34W *) func_020197fc();
    data_020d3318 = (s32(*)()) func_0201c8e8;
    if (v2->mUnk_18 == 0) {
        v3 = v2->mUnk_16;
        if ((u16) (s16) (v3 - 1) <= 2) {
            if (v3 == 3) {
                v2->mUnk_08 = v2->mUnk_00;
                v2->mUnk_00 = v2->mUnk_04;
            }
            v2->mUnk_24 = func_02019758(v2->mUnk_00);
            v4 = 0;
            v2->mUnk_3a = v4;
            v2->mUnk_22 = v2->mUnk_3a;
            if (v2->mUnk_24->mUnk_18[0] != 0) {
                v5 = &v2->mUnk_3a;
                v6 = &v2->mUnk_22;
                do {
                    *v6 = (s16) *v6 + 1;
                    v7 = v2->mUnk_24->mUnk_18[v4];
                    if (v7 < 0x128) {
                        v2->mUnk_3c[v2->mUnk_38 + v2->mUnk_3a].mUnk_00 = v7;
                        *v5 = *v5 + 1;
                    }
                    v4++;
                } while (v2->mUnk_24->mUnk_18[v4] != 0);
            }
            if (v2->mUnk_16 == 3) {
                v8 = func_02019758(v2->mUnk_08);
                v9 = 0;
                v10 = 0;
                if (v8->mUnk_18[0] != 0) {
                    v11 = &v2->mUnk_3a;
                    do {
                        v12 = v8->mUnk_18[v9];
                        if (v12 < 0x128 && func_0201906c(0, v12) != 0) {
                            v2->mUnk_3c[v2->mUnk_3a].mUnk_00 = v8->mUnk_18[v9];
                            v10++;
                            *v11 = *v11 + 1;
                        }
                        v9++;
                    } while (v8->mUnk_18[v9] != 0);
                }
            }
            func_02019bc8();
            v2->mUnk_18 = 1;
        } else if (v3 == 4) {
            v2->mUnk_3c[v2->mUnk_38].mUnk_00 = v2->mUnk_10;
            func_02019bc8();
            data_020d3318 = v2->mUnk_28->mUnk_08;
            func_0202ed64();
            v2->mUnk_18 = 1;
            v2->mUnk_1a = 1;
        }
    } else {
        v13 = v2->mUnk_16;
        if (v13 != 1 && v13 != 3) {
            if (v13 == 4) {
                v2->mUnk_30 = v2->mUnk_30 + 1;
                if (v2->mUnk_34 != 0) {
                    data_020d3318 = (s32(*)()) func_0202ac14;
                } else {
                    data_020d3318 = (s32(*)()) func_0206e2e8;
                    v2->mUnk_1a = 1;
                }
            }
        } else {
            v14 = &v2->mUnk_20;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            v2->mUnk_38 = v2->mUnk_38 + 1;
            if (v2->mUnk_16 == 3) {
                if (v2->mUnk_24->mUnk_18[v2->mUnk_20] > 0x129) {
                    *v14 = *v14 + 1;
                }
                if (func_0201906c(v2->mUnk_20, 0) == 0) {
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                }
            }
            v15 = v2->mUnk_20;
            if (v15 != 0) {
                if (v2->mUnk_24->mUnk_18[v15] == 0) {
                    if (v2->mUnk_16 == 3) {
                        if (v2->mUnk_00 == v2->mUnk_04) {
                            v2->mUnk_00 = v2->mUnk_08;
                            v2->mUnk_24 = func_02019758(v2->mUnk_00);
                            v16 = 0;
                            v2->mUnk_20 = v16;
                            v2->mUnk_3a = v2->mUnk_38;
                            v17 = v2->mUnk_20;
                            v18 = v2->mUnk_24;
                            while (v18->mUnk_18[v17] != 0) {
                                v17++;
                                v2->mUnk_3c[v2->mUnk_38 + v16].mUnk_00 = 0;
                                v18 = v2->mUnk_24;
                                v16++;
                            }
                            v19 = v2->mUnk_20;
                            v20 = 0;
                            v21 = v18->mUnk_18[v19];
                            if (v21 != 0) {
                                v22 = &v2->mUnk_3a;
                                do {
                                    if (v21 < 0x128 && func_0201906c(v19, 0) != 0) {
                                        v2->mUnk_3c[v2->mUnk_38 + v20].mUnk_00 = v2->mUnk_24->mUnk_18[v19];
                                        v20++;
                                        *v22 = *v22 + 1;
                                    }
                                    v19++;
                                    v21 = v2->mUnk_24->mUnk_18[v19];
                                } while (v21 != 0);
                            }
                            func_02019bc8();
                        } else {
                            func_020192e8(func_02019290());
                            data_020d3318 = (s32(*)()) func_0201e07c;
                        }
                    } else {
                        func_020191f0();
                        func_02019118();
                        func_020192e8(func_02019290());
                        data_020d3318 = (s32(*)()) func_0201e07c;
                    }
                } else {
                    func_02019bc8();
                }
            }
        }
    }
    *v1 = (s32(*)()) data_020d3318;
    func_0201e130(1);
}

s32 func_02019bc8(void) {
    struct Unk02019bc8W *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = (struct Unk02019bc8W *) func_020197fc();
    v1->mUnk_10 = v1->mUnk_3c[v1->mUnk_38].mUnk_00;
    v1->mUnk_28 = func_020195ac(v1->mUnk_10);
    v1->mUnk_14 = v1->mUnk_28->mUnk_0c;
    v2 = v1->mUnk_16;
    if (v2 != 1) {
        return v2;
    }
    v3 = 0x129;
    v4 = v1->mUnk_24->mUnk_18[v1->mUnk_20];
    if (v4 > v3) {
        v3 = v4 - 0x129;
        v1->mUnk_1e = v3;
    }
    return v3;
}

s32 func_02019b4c(u8 *a0) {
    struct Unk020d3328 *v1;
    struct Unk0202d4f8 *v2;
    s32 v3;

    v1 = func_020197fc();
    if (!v1->mUnk_28) {
        return -1;
    }
    data_020d331c = 0;
    v2 = func_0201f4a0(0xb);
    v2->mUnk_18 = v1->mUnk_28->mUnk_10;
    v3 = func_0201f4ec(0xb, a0);
    func_0202de6c(v2->mUnk_00, v3, 0x800);
    return v3;
}

void func_02019a14(void) {
    struct Unk020d3328 *v1;
    struct Unk020d34c4 *v2;
    struct Unk0202d4f8 *v3;
    s32 v4;
    struct Unk0202d4f8 *v5;
    s32 v6;
    struct Unk0202d4f8 *v7;
    s32 v8;
    struct Unk0202d4f8 *v9;
    s32 v10;

    v1 = func_020197fc();
    v2 = func_0202df58(2);
    if (!v1->mUnk_28) {
        return;
    }
    if (v1->mUnk_16 == 4) {
        data_020d3320.mUnk_04 = 0;
        data_020d3320.mUnk_00 = 0;
        v3 = func_0201f4a0(0xd);
        v4 = func_0201f4ec(0xd, v2);
        data_020d3320.mUnk_00 = v4;
        func_0202de6c(v3->mUnk_00, v4, 0x800);
        v5 = func_0201f4a0(0xe);
        v5->mUnk_18 = func_02019544(v1->mUnk_10)->mUnk_0c;
        v6 = func_0201f4ec(0xe, v2);
        data_020d3320.mUnk_04 = v6;
        func_0202de6c(v5->mUnk_00, v6, 0x800);
        return;
    }
    data_020d3320.mUnk_04 = 0;
    data_020d3320.mUnk_00 = 0;
    v7 = func_0201f4a0(0xd);
    v8 = func_0201f4ec(0xd, v2);
    data_020d3320.mUnk_00 = v8;
    func_0202de6c(v7->mUnk_00, v8, 0x800);
    v9 = func_0201f4a0(0xe);
    v9->mUnk_18 = v1->mUnk_28->mUnk_14;
    v10 = func_0201f4ec(0xe, v2);
    data_020d3320.mUnk_04 = v10;
    func_0202de6c(v9->mUnk_00, v10, 0x800);
}

void func_020199d0(void) {
    func_0202dcb0(func_0201f4a0(0xd)->mUnk_00, data_020d3320.mUnk_00);
    func_0202dcb0(func_0201f4a0(0xe)->mUnk_00, data_020d3320.mUnk_04);
}

// non-matching: order: 1 word differs (first +0x4c)
void func_02019818(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    void *v4;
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
    s32 v16;

    v1 = (s32) func_020197fc();
    *(u16 *) ((u8 *) v1 + 0x1a) = 2;
    if (*(s32 *) ((u8 *) v1 + 0x28) == 0) {
        return;
    }
    if (*(s16 *) ((u8 *) v1 + 0x16) == 4) {
        if (*(u16 *) ((u8 *) v1 + 0x34) != 0) {
            *(u16 *) ((u8 *) v1 + 0x36) = 0;
            v2 = (s32) (func_0202f7e0() + 0xae);
            v3 = func_020194f4(*(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x3c));
            v4 = func_0201955c(v3);
            v5 = v2 + v3 * 3;
            *(u8 *) ((u8 *) v5 + 1) = 1;
            if (*(s32 *) ((u8 *) v4) == 0) {
                if (*(u16 *) ((u8 *) v1 + 0x34) == 2) {
                    *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = 0;
                    *(u8 *) ((u8 *) v5 + 2) = *(u8 *) ((u8 *) v1 + 0x30) + 1;
                } else {
                    v6 = v2 + 2;
                    v7 = *(u8 *) ((u8 *) v1 + 0x30);
                    v8 = v6 + v3 * 3;
                    if (*(s8 *) ((u8 *) v6 + v3 * 3) < v7) {
                        *(u8 *) ((u8 *) v8) = v7;
                        *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = 1;
                    } else {
                        *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = 2;
                    }
                }
            } else {
                v9 = v2 + 2;
                *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = 2;
                v10 = *(s8 *) ((u8 *) v1 + 0x32);
                v11 = v9 + v3 * 3;
                if (*(s8 *) ((u8 *) v9 + v3 * 3) < v10) {
                    *(u8 *) ((u8 *) v11) = v10;
                    v14 = *(s16 *) ((u8 *) v1 + 0x38);
                    v15 = v1 + 0x40;
                    (*(s32 *) ((u8 *) v15 + (v14 << 3)))--;
                    if (*(s32 *) ((u8 *) v4 + 8) <= *(s8 *) ((u8 *) v1 + 0x32)) {
                        v16 = *(s16 *) ((u8 *) v1 + 0x38);
                        (*(s32 *) ((u8 *) v15 + (v16 << 3)))--;
                    }
                } else if (*(s32 *) ((u8 *) v4 + 8) <= v10) {
                    v12 = *(s16 *) ((u8 *) v1 + 0x38);
                    v13 = v1 + 0x40;
                    (*(s32 *) ((u8 *) v13 + (v12 << 3)))--;
                    *(u16 *) ((u8 *) v1 + 0x36) = 1;
                }
            }
            func_0202f564((s32(*)())((s32) func_02021b44), 0x40);
            return;
        }
        *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = a0;
        func_0202f564((s32(*)())((s32) func_02021b44), 0x40);
        return;
    }
    *(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x40) = a0;
    func_0202f564((s32(*)())((s32) func_02021b44), 0x40);
}

s32 func_02019808(void) {
    return data_020d3328.mUnk_1a;
}

struct Unk020d3328 *func_020197fc(void) {
    return &data_020d3328;
}

struct Unk020a7358 *func_02019758(s32 a0) {
    data_020a735c[a0].mUnk_00 = data_020a1608[a0].mUnk_00[func_0202f6d0()].mUnk_00;
    data_020a7360[a0].mUnk_00 = data_020a160c[a0].mUnk_00[func_0202f6d0()].mUnk_00;
    data_020a7364[a0].mUnk_00 = data_020a1610[a0].mUnk_00[func_0202f6d0()].mUnk_00;
    return &data_020a7358[a0];
}

// non-matching: size: 8 bytes larger (0xdc vs 0xd4); 15 words differ (first +0x1c)
struct Unk020a1608 *func_02019684(s32 a0, s32 a1) {
    s32 *v1;
    s32 v2;
    s32 *v3;
    s32 v4;

    v1 = data_0208f338;
    v2 = 0;
    if (*v1 != 0) {
        while (a0 != v1[v2]) {
            v2++;
            if (v1[v2] != 0) {
                continue;
            }
            break;
        }
    }
    if (data_0208f338[v2] == 0) {
        return data_020a1608;
    }
    v3 = data_0209fac4;
    v4 = 0;
    if (*v3 != 0) {
        while (a1 != v3[v4]) {
            v4++;
            if (v3[v4] != 0) {
                continue;
            }
            break;
        }
    }
    if (data_0209fac4[v4] == 0) {
        return data_020a1608;
    }
    return (struct Unk020a1608 *) (*(s32 *) ((u8 *) data_020a0b18 + v4 * 0x1c + func_0202f6d0() * 0xaf0 + (v2 << 2)));
}

s32 *func_02019674(s32 a0) {
    return &data_02094364[a0];
}

// non-matching: size, frame: 12 bytes smaller (0xbc vs 0xc8); 31 words differ (first +0x0)
struct Unk020a5780 *func_020195ac(s32 a0) {
    struct Unk020d3328 *v1;
    s32 v2;

    v1 = func_020197fc();
    if (*(s16 *) ((u8 *) v1 + 0x16) == 4) {
        v2 = func_020194f4(*(s32 *) ((u8 *) v1 + (*(s16 *) ((u8 *) v1 + 0x38) << 3) + 0x3c));
        *(s32 *) ((u8 *) data_020a5790 + a0 * 0x18) =
            *(s32 *) ((u8 *) data_0209ff90 + v2 * 0x14 + (func_0202f6d0() << 2));
    } else {
        *(s32 *) ((u8 *) data_020a5790 + a0 * 0x18) =
            *(s32 *) ((u8 *) data_020a2940 + a0 * 0x14 + (func_0202f6d0() << 2));
    }
    *(s32 *) ((u8 *) data_020a5794 + a0 * 0x18) = *(s32 *) ((u8 *) data_020a4060 + a0 * 0x14 + (func_0202f6d0() << 2));
    return &data_020a5780[a0];
}

void *func_02019598(s32 a0) {
    return (void *) (a0 * 0x68 + (s32) data_020a01c0);
}

void *func_0201955c(s32 a0) {
    *(s32 *) ((u8 *) data_0209fb9c + (a0 << 4)) = *(s32 *) ((u8 *) data_0209fd60 + a0 * 0x14 + (func_0202f6d0() << 2));
    return (void *) ((a0 << 4) + (s32) data_0209fb90);
}

struct Unk02019544 *func_02019544(s32 a0) {
    return func_0201955c(func_020194f4(a0));
}

s32 func_020194f4(s32 a0) {
    struct Unk020194f4Y *v1;
    s32 v2;

    v1 = func_0201955c(0);
    v2 = 0;
    if (v1->mUnk_00[0].mUnk_00 != -1) {
        do {
            if (a0 == v1->mUnk_00[v2].mUnk_04) {
                return v2;
            }
            v2++;
        } while (v1->mUnk_00[v2].mUnk_00 != -1);
    }
    return 0;
}

s32 func_020194b8(void) {
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk02019480Y *v1;

    v1 = (struct Unk02019480Y *) func_0202f7e0();
    v2 = 0;
    v3 = 0;
    do {
        v4 = v1->mUnk_0c[v3].mUnk_00;
        v3++;
        if (v4 > v2) {
            v2 = v4;
        }
    } while (v3 < 0x51);
    return v2;
}
