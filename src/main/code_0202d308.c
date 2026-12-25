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

struct Unk020d34c4 *data_021008bc[3];

char data_020afa78[16] = "????????????";

NNSG2dBinaryFileHeader *func_0202dfa0(char *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076e84(v1, a1);
    return v1;
}

NNSG2dBinaryFileHeader *func_0202df68(char *a0, void *a1, s32 a2) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cefc(a0, a2);
    if (v1 == 0) {
        return 0;
    }
    func_02076d50(v1, a1);
    return v1;
}

struct Unk020d34c4 *func_0202df58(s32 a0) {
    return data_021008bc[a0];
}

s32 func_0202df00(s32 a0) {
    s32 v2;
    struct Unk020e8fdcB *v1;
    s32 k = a0 - 3;

    for (v2 = 1; v2 < 0x14; v2++) {
        v1 = &data_020e8fdc[k].mUnk_00[v2];
        if (v1->mUnk_00 == 0 && v1->mUnk_0c[0].mUnk_03 == 0) {
            return v2;
        }
    }
    return -1;
}

void func_0202de6c(s32 a0, s32 a1, s32 a2) {
    s32 v2;
    s32 v1 = a0 - 3;

    if (a1 < 0) {
        return;
    }
    for (v2 = 0; v2 < data_020e8fdc[v1].mUnk_00[a1].mUnk_0a; v2++) {
        func_0202bb50(data_020e8fdc[v1].mUnk_00[a1].mUnk_0c[v2].mUnk_10, 0);
        data_020e8fdc[v1].mUnk_00[a1].mUnk_0c[v2].mUnk_10->mUnk_04 |= a2;
    }
}

void func_0202ddc4(s32 a0, s32 a1) {
    s32 v2;
    s32 v4;
    s32 v1 = a0 - 3;
    u16 b0[2] = {0, 0x1f};

    for (v2 = 0; v2 < 0x14; v2++) {
        if (data_020e8fdc[v1].mUnk_00[v2].mUnk_00 != 0) {
            for (v4 = 0; v4 < data_020e8fdc[v1].mUnk_00[v2].mUnk_0a; v4++) {
                data_020e8fdc[v1].mUnk_00[v2].mUnk_0c[v4].mUnk_10->mUnk_1a = b0[a1];
            }
        }
    }
}

void func_0202dd68(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020e8fdcB *v4;

    v1 = a0 + 1;
    v2 = a0 - 3;
    if (a0 >= v1) {
        return;
    }
    v3 = 0;
    v4 = data_020e8fdc[v2].mUnk_00;
    do {
        func_0202dcb0(a0, v3);
        v3++;
        v4->mUnk_00 = 0;
        v4++;
    } while (v3 < 0x14);
}

void func_0202dd48(void) {
    func_0202dd68(3);
    func_0202dd68(4);
}

void func_0202dcb0(s32 a0, s32 a1) {
    s32 v4;
    s32 v1 = a0 - 3;

    if (data_020e8fdc[v1].mUnk_00[a1].mUnk_00 == 0) {
        return;
    }
    for (v4 = 0; v4 < data_020e8fdc[v1].mUnk_00[a1].mUnk_0a; v4++) {
        func_0202b1a0((&data_020e8fdc[v1].mUnk_00[a1].mUnk_0c[v4].mUnk_10));
    }
    data_020e8fdc[v1].mUnk_00[a1].mUnk_00 = 0;
    func_020537c4(&data_020e8fdc[v1].mUnk_00[a1], 0, 0x96c);
}

void func_0202dc24(void) {
    struct Unk0202dc24W *v1;
    struct Unk020e8fdcB *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = GetCurrentTask();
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

void func_0202db24(char *a0, s32 a1) {
    s32 v6 = 0;
    u32 v2;
    u32 v1;
    u32 v5;
    u32 v3;
    u32 v4;
    char *v7;
    char b0[240];

    v2 = func_020537a0(a0);
    func_020537c4(b0, 0, 0xf0);
    for (v5 = 0; v5 < v2; v5++) {
        b0[v5] = a0[v5];
    }
    for (v1 = 0; v1 < v2; v1++) {
        if (b0[v1] == 'n') {
            v7 = func_0202da0c(a1);
            v4 = func_020537a0(v7);
            for (v3 = 0; v3 < v4; v3++) {
                a0[v1 + v3] = v7[v3];
            }
            v5 = v1 + 1;
            v1 += v3;
            for (; v5 < v2; v5++) {
                a0[v1 + v6] = b0[v5];
                v6++;
            }
            return;
        }
    }
}

char *func_0202da0c(s32 a0) {
    s32 v2;
    char *b0[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
    char *v3 = data_020afa78;
    s32 v1 = 1;

    while (a0 / v1 > 0) {
        v1 = v1 * 10;
    }
    v1 = v1 / 10;
    func_020537c4(v3, 0, 4);
    if (a0 == 0) {
        func_020537b8(v3, b0[0]);
    } else if (a0 > 0) {
        while (TRUE) {
            v2 = a0 / v1;
            func_020537b8(v3, b0[v2 % 10]);
            if (v1 <= 1) {
                break;
            }
            v1 = v1 / 10;
        }
    }
    return v3;
}

void func_0202d948(s32 a0, s32 a1) {
    s32 v2;
    s32 v1 = a0 - 3;

    for (v2 = 0; v2 < data_020e8fdc[v1].mUnk_00[a1].mUnk_0a; v2++) {
        func_0202d74c(&data_020e8fdc[v1].mUnk_00[a1], v2);
    }
    data_020e8fdc[v1].mUnk_00[a1].mUnk_02 = 1;
    AddTaskWithArg(func_0202d574, 0x10, &data_020e8fdc[v1].mUnk_00[a1])->mExitCallback = func_0202d92c;
}

void func_0202d92c(struct Unk0202d92cZ *a0) {
    func_020537c4(a0->mUnk_0c->mUnk_0c, 0, 0x960);
}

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
                        v2->mUnk_03 = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 2) >> 0x10) + 1;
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

void func_0202d574(void) {
    s32 v3;
    struct Unk0202d574X *v1;
    struct Unk020e8fdcB *v2;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_0c;
    if (v2->mUnk_00 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    for (v3 = 0; v3 < v2->mUnk_0a; v3++) {
        if (v2->mUnk_0c[v3].mUnk_04 == 4) {
            func_0202d74c(v2, v3);
            continue;
        }
        if (v2->mUnk_0c[v3].mUnk_08 > v2->mUnk_0c[v3].mUnk_06 && v1->mUnk_1c % v2->mUnk_0c[v3].mUnk_03 == 0) {
            if (v2->mUnk_0c[v3].mUnk_00 > v2->mUnk_0c[v3].mUnk_01) {
                v2->mUnk_0c[v3].mUnk_10->mUnk_08 -= v2->mUnk_0c[v3].mUnk_02;
                if (v2->mUnk_0c[v3].mUnk_10->mUnk_08 <= v2->mUnk_0c[v3].mUnk_01) {
                    v2->mUnk_0c[v3].mUnk_10->mUnk_08 = v2->mUnk_0c[v3].mUnk_01;
                    if (v2->mUnk_0c[v3].mUnk_04 >= 3) {
                        v2->mUnk_0c[v3].mUnk_04 = 4;
                        if (v2->mUnk_02 == 0) {
                            if (v3 == v2->mUnk_0a - 1) {
                                v1->mUnk_10 = 1;
                            }
                        } else {
                            func_0202d74c(v2, v3);
                        }
                    } else {
                        v2->mUnk_0c[v3].mUnk_04++;
                        v4 = v2->mUnk_0c[v3].mUnk_00;
                        v2->mUnk_0c[v3].mUnk_00 = v2->mUnk_0c[v3].mUnk_01;
                        v2->mUnk_0c[v3].mUnk_01 = v4;
                    }
                }
            } else {
                v2->mUnk_0c[v3].mUnk_10->mUnk_08 += v2->mUnk_0c[v3].mUnk_02;
                if (v2->mUnk_0c[v3].mUnk_10->mUnk_08 >= v2->mUnk_0c[v3].mUnk_01) {
                    v2->mUnk_0c[v3].mUnk_10->mUnk_08 = v2->mUnk_0c[v3].mUnk_01;
                    if (v2->mUnk_0c[v3].mUnk_04 >= 3) {
                        v2->mUnk_0c[v3].mUnk_04 = 4;
                        if (v2->mUnk_02 == 0) {
                            if (v3 == v2->mUnk_0a - 1) {
                                v1->mUnk_10 = 1;
                            }
                        } else {
                            func_0202d74c(v2, v3);
                        }
                    } else {
                        v2->mUnk_0c[v3].mUnk_04++;
                        v4 = v2->mUnk_0c[v3].mUnk_00;
                        v2->mUnk_0c[v3].mUnk_00 = v2->mUnk_0c[v3].mUnk_01;
                        v2->mUnk_0c[v3].mUnk_01 = v4;
                    }
                }
            }
        }
        v2->mUnk_0c[v3].mUnk_08++;
    }
    v1->mUnk_1c++;
}

s32 func_0202d4f8(struct Unk0202d4f8 *a0, void *a1) {
    s32 v1;

    v1 = func_0202d308(a0->mUnk_00, a0->mUnk_04, a0->mUnk_06, a0->mUnk_08, a1, (u8 *) a0->mUnk_18, a0->mUnk_0a,
                       a0->mUnk_0c, a0->mUnk_10);
    if (a0->mUnk_14 == 1) {
        func_0202d948(a0->mUnk_00, v1);
    }
    func_0202de6c(a0->mUnk_00, v1, 0x800);
    return v1;
}

s32 func_0202d308(s32 a0, s16 a1, s16 a2, s16 a3, void *a4, u8 *a5, s32 a6, s32 a7, s32 a8) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3;
    s32 v4;
    s32 v5 = a0 - 3;
    char b0[240];

    v3 = func_0202df00(a0);
    if (v3 == -1) {
        return v3;
    }
    data_020e8fdc[v5].mUnk_00[v3].mUnk_00 = 1;
    data_020e8fdc[v5].mUnk_00[v3].mUnk_08 = a6;
    data_020e8fdc[v5].mUnk_00[v3].mUnk_04 = a0;
    data_020e8fdc[v5].mUnk_00[v3].mUnk_0a = 0;
    while (TRUE) {
        func_020537c4(b0, 0, 0xf0);
        v4 = 0;
        while (v1 <= v2) {
            if (*(s8 *) a5 == 0) {
                break;
            }
            if (*(s8 *) a5 == '$' || *(s8 *) a5 == '\n') {
                if (*(s8 *) a5 == '\n') {
                    a5++;
                }
                v1++;
                a5++;
                if (b0[v4] == ' ') {
                    b0[v4] = 0;
                }
            }
            if (v1 == v2) {
                if (v4 == 0 && *(s8 *) a5 == ' ') {
                    a5++;
                    continue;
                }
                b0[v4] = *(s8 *) a5;
                v4++;
            }
            if (v1 > v2) {
                break;
            }
            a5++;
        }
        if (v4 == 0) {
            break;
        }
        func_0202cfb4(a0, a1, a2, a3, a4, (u8 *) b0, a6, a7, a8, v3);
        a2 = (s16) (a2 + 0x11);
        v2++;
    }
    if (a6 >= 0) {
        AddTaskWithArg(func_0202dc24, 0x10, &data_020e8fdc[v5].mUnk_00[v3]);
    }
    return v3;
}
