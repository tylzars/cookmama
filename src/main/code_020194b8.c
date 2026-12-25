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

s32 data_0208f338[8] = {1, 0xa, 7, 0x16, 0x36, 0x48, 0x4b, 0};
s32 data_02094364[16] = {1, 5, 0xb, 0xe, 0x11, 0x16, 0x1b, 0x1e, 0x26, 0x2c, 0x32, 0x36, 0x3c, 0x3e, 0x42, 0};
s32 data_0209fac4[51] = {2,    0xb,  0xc,  0xd,  0xe,  0xf,  0x11, 0x12, 0x13, 0x14, 0x15, 0x1a, 0x1b,
                         0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
                         0x2a, 0x2b, 0x2c, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x39, 0x3b, 0x3c,
                         0x3e, 0x3f, 0x40, 0x43, 0x45, 0x46, 0x49, 0x4a, 0x4c, 0x4d, 0x4f, 0};
void (*data_020d3318)();
s32 data_020d331c;
struct Unk020d3320 data_020d3320;
struct Unk020d3328 data_020d3328;

void func_02019c34(void) {
    void (**v1)();
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    struct Unk020a7358 *v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_020d3318 = func_0201c8e8;
    if (v2->mUnk_18 == 0) {
        if (v2->mUnk_16 == 1 || v2->mUnk_16 == 2 || v2->mUnk_16 == 3) {
            if (v2->mUnk_16 == 3) {
                v2->mUnk_08 = v2->mUnk_00;
                v2->mUnk_00 = v2->mUnk_04;
            }
            v2->mUnk_24 = func_02019758(v2->mUnk_00);
            v2->mUnk_22 = v2->mUnk_3a = 0;
            for (v3 = 0; v2->mUnk_24->mUnk_18[v3] != 0; v3++) {
                v2->mUnk_22++;
                if (v2->mUnk_24->mUnk_18[v3] < 0x128) {
                    v2->mUnk_3c[v2->mUnk_38 + v2->mUnk_3a].mUnk_00 = v2->mUnk_24->mUnk_18[v3];
                    v2->mUnk_3a++;
                }
            }
            if (v2->mUnk_16 == 3) {
                v5 = func_02019758(v2->mUnk_08);
                for (v3 = 0, v4 = 0; v5->mUnk_18[v3] != 0; v3++) {
                    if (v5->mUnk_18[v3] < 0x128 && func_0201906c(0, v5->mUnk_18[v3]) != 0) {
                        v2->mUnk_3c[v2->mUnk_3a].mUnk_00 = v5->mUnk_18[v3];
                        v4++;
                        v2->mUnk_3a++;
                    }
                }
            }
            func_02019bc8();
            v2->mUnk_18 = 1;
        } else if (v2->mUnk_16 == 4) {
            v2->mUnk_3c[v2->mUnk_38].mUnk_00 = v2->mUnk_10;
            func_02019bc8();
            data_020d3318 = v2->mUnk_28->mUnk_08;
            func_0202ed64();
            v2->mUnk_18 = 1;
            v2->mUnk_1a = 1;
        }
    } else if (v2->mUnk_16 == 1 || v2->mUnk_16 == 3) {
        v2->mUnk_20++;
        v2->mUnk_38++;
        if (v2->mUnk_16 == 3) {
            if (v2->mUnk_24->mUnk_18[v2->mUnk_20] > 0x129) {
                v2->mUnk_20++;
            }
            if (func_0201906c(v2->mUnk_20, 0) == 0) {
                v2->mUnk_20++;
            }
        }
        if (v2->mUnk_20 != 0) {
            if (v2->mUnk_24->mUnk_18[v2->mUnk_20] == 0) {
                if (v2->mUnk_16 == 3) {
                    if (v2->mUnk_00 == v2->mUnk_04) {
                        v2->mUnk_00 = v2->mUnk_08;
                        v2->mUnk_24 = func_02019758(v2->mUnk_00);
                        v2->mUnk_20 = 0;
                        v2->mUnk_3a = v2->mUnk_38;
                        v4 = 0;
                        for (v3 = v2->mUnk_20; v2->mUnk_24->mUnk_18[v3] != 0; v3++) {
                            v2->mUnk_3c[v2->mUnk_38 + v4].mUnk_00 = 0;
                            v4++;
                        }
                        v4 = 0;
                        for (v3 = v2->mUnk_20; v2->mUnk_24->mUnk_18[v3] != 0; v3++) {
                            if (v2->mUnk_24->mUnk_18[v3] < 0x128 && func_0201906c(v3, 0) != 0) {
                                v2->mUnk_3c[v2->mUnk_38 + v4].mUnk_00 = v2->mUnk_24->mUnk_18[v3];
                                v4++;
                                v2->mUnk_3a++;
                            }
                        }
                        func_02019bc8();
                    } else {
                        func_020192e8(func_02019290());
                        data_020d3318 = func_0201e07c;
                    }
                } else {
                    func_020191f0();
                    func_02019118();
                    func_020192e8(func_02019290());
                    data_020d3318 = func_0201e07c;
                }
            } else {
                func_02019bc8();
            }
        }
    } else if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_00++;
        if (v2->mUnk_30.mUnk_04 != 0) {
            data_020d3318 = func_0202ac14;
        } else {
            data_020d3318 = func_0206e2e8;
            v2->mUnk_1a = 1;
        }
    }
    *v1 = data_020d3318;
    func_0201e130(1);
}

s32 func_02019bc8(void) {
    struct Unk020d3328 *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_020197fc();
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

s32 func_02019b4c(void *a0) {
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

void func_02019818(s32 a0) {
    struct Unk020d3328 *v1;
    struct Unk020193bc *v2;
    s32 v3;
    struct Unk02019544 *v4;
    struct Unk020193bc *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v14;
    s32 v16;

    v1 = func_020197fc();
    v1->mUnk_1a = 2;
    if (v1->mUnk_28 == 0) {
        return;
    }
    if (v1->mUnk_16 == 4) {
        if (v1->mUnk_30.mUnk_04 != 0) {
            v1->mUnk_36 = 0;
            v2 = ((struct Unk02019480Y *) func_0202f7e0())->mUnk_ae;
            v3 = func_020194f4(v1->mUnk_3c[v1->mUnk_38].mUnk_00);
            v4 = func_0201955c(v3);
            v5 = &v2[v3];
            v5->mUnk_01 = 1;
            if (v4->mUnk_00 == 0) {
                if (v1->mUnk_30.mUnk_04 == 2) {
                    v1->mUnk_3c[v1->mUnk_38].mUnk_04 = 0;
                    v5->mUnk_02 = v1->mUnk_30.mUnk_00 + 1;
                } else {
                    v6 = (s32) &v2->mUnk_02;
                    v7 = v1->mUnk_30.mUnk_00;
                    v8 = v6 + v3 * 3;
                    if (*(s8 *) ((u8 *) v6 + v3 * 3) < v7) {
                        *(u8 *) ((u8 *) v8) = v7;
                        v1->mUnk_3c[v1->mUnk_38].mUnk_04 = 1;
                    } else {
                        v1->mUnk_3c[v1->mUnk_38].mUnk_04 = 2;
                    }
                }
            } else {
                v9 = (s32) &v2->mUnk_02;
                v1->mUnk_3c[v1->mUnk_38].mUnk_04 = 2;
                v10 = (s8) v1->mUnk_30.mUnk_02;
                v11 = v9 + v3 * 3;
                if (*(s8 *) ((u8 *) v9 + v3 * 3) < v10) {
                    *(u8 *) ((u8 *) v11) = v10;
                    v14 = v1->mUnk_38;

                    v1->mUnk_3c[v14].mUnk_04--;
                    if (v4->mUnk_08 <= (s8) v1->mUnk_30.mUnk_02) {
                        v16 = v1->mUnk_38;
                        v1->mUnk_3c[v16].mUnk_04--;
                    }
                } else if (v4->mUnk_08 <= v10) {
                    v12 = v1->mUnk_38;

                    v1->mUnk_3c[v12].mUnk_04--;
                    v1->mUnk_36 = 1;
                }
            }
            func_0202f564(func_02021b44, 0x40);
            return;
        }
        v1->mUnk_3c[v1->mUnk_38].mUnk_04 = a0;
        func_0202f564(func_02021b44, 0x40);
        return;
    }
    v1->mUnk_3c[v1->mUnk_38].mUnk_04 = a0;
    func_0202f564(func_02021b44, 0x40);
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

char *func_02019684(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;

    for (v1 = 0; data_0208f338[v1] != 0; v1++) {
        if (a0 == data_0208f338[v1]) {
            break;
        }
    }
    if (data_0208f338[v1] == 0) {
        return data_020a1608[0].mUnk_00[0].mUnk_00;
    }
    for (v2 = 0; data_0209fac4[v2] != 0; v2++) {
        if (a1 == data_0209fac4[v2]) {
            break;
        }
    }
    if (data_0209fac4[v2] == 0) {
        return data_020a1608[0].mUnk_00[0].mUnk_00;
    }
    return data_020a0b18[func_0202f6d0()][v2][v1];
}

s32 *func_02019674(s32 a0) {
    return &data_02094364[a0];
}

struct Unk020a5780 *func_020195ac(s32 a0) {
    struct Unk020d3328 *v1;
    s32 v2;

    v1 = func_020197fc();
    if (v1->mUnk_16 == 4) {
        v2 = func_020194f4(v1->mUnk_3c[v1->mUnk_38].mUnk_00);
        data_020a5790[a0].mUnk_00 = data_0209ff90[v2].mUnk_00[func_0202f6d0()];
    } else {
        data_020a5790[a0].mUnk_00 = data_020a2940[a0].mUnk_00[func_0202f6d0()];
    }
    data_020a5794[a0].mUnk_00 = data_020a4060[a0].mUnk_00[func_0202f6d0()];
    return &data_020a5780[a0];
}

void *func_02019598(s32 a0) {
    return &data_020a01c0[a0];
}

void *func_0201955c(s32 a0) {
    data_0209fb9c[a0].mUnk_00 = (u8 *) data_0209fd60[a0].mUnk_00[func_0202f6d0()];
    return &data_0209fb90[a0];
}

struct Unk02019544 *func_02019544(s32 a0) {
    return func_0201955c(func_020194f4(a0));
}

s32 func_020194f4(s32 a0) {
    struct Unk02019544 *v1;
    s32 v2;

    v1 = func_0201955c(0);
    v2 = 0;
    if (v1[0].mUnk_00 != -1) {
        do {
            if (a0 == v1[v2].mUnk_04) {
                return v2;
            }
            v2++;
        } while (v1[v2].mUnk_00 != -1);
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
