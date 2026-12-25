#include "main/code_02043afc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_020422b4.h"
#include "main/code_02042e20.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s32 func_02044794(void) {
    return func_02019b4c(data_0210ea5c);
}

void func_020446ac(void) {
    s32 v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    func_0202f368();
    for (v1 = 0; v1 < 0x1e; v1++) {
        (*(struct Unk020446acZ *) data_0210e8a0).mUnk_00[v1] = func_0202b024(1, &data_0210e924, 9, -1, 0);
        func_0202b014((*(struct Unk020446acZ *) data_0210e8a0).mUnk_00[v1], -0x64, 0x10, 0x21);
    }
    v2 = func_0202b024(1, &data_0210e924, 0xe, -1, 0);
    (*(struct Unk020446acZ *) data_0210e8a0).mUnk_78 = v2;
    func_0202b014(v2, 0x1e, 0xa0, 0x21);
    v3 = func_0202b024(1, &data_0210e924, 0x11, -1, 0);
    (*(struct Unk020446acZ *) data_0210e8a0).mUnk_80 = v3;
    func_0202b014(v3, 0x80, 0x83, 2);
}

void func_020445d8(void) {
    s32 (**v1)();
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    if (func_0202ac30((*(struct Unk020445d8Z *) data_0210e8a0).mUnk_78, 0) != 0) {
        func_0202c03c((*(struct Unk020445d8Z *) data_0210e8a0).mUnk_78, 0xf);
        func_0203773c(2);
        *v1 = (s32(*)()) func_02043ba4;
        return;
    }
    if (func_0206d7c8() != 0) {
        return;
    }
    v2 = func_0202b024(1, &data_0210e98c, -1, 0, 0);
    v3 = data_0210e7d4 * 0xa;
    v4 = *(s16 *) ((u8 *) data_020b8562 + v3);
    v5 = *(s16 *) ((u8 *) data_020b8564 + v3);
    (*(struct Unk020445d8Z *) data_0210e8a0).mUnk_7c = v2;
    func_0202b014(v2, v4, v5, 0x22);
    *v1 = (s32(*)()) func_020444b8;
}

void func_020444b8(void) {
    struct Unk020444b8Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    if (func_0202ac30((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_78, 0) != 0) {
        func_0202c03c((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_78, 0xf);
        func_0203773c(2);
        v1->mUnk_00 = (s32(*)()) func_02043ba4;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 < 0x23) {
        return;
    }
    v2 = 0;
    v1->mUnk_28 = v2;
    if (data_020b8560[data_0210e7d4].mUnk_00 > 0) {
        v3 = 0x10;
        do {
            func_0206d8e0(v2, &data_0210e924, 0xf0, v3, v2 + 2);
            v2++;
            v3 += 0x20;
        } while (v2 < data_020b855c[data_0210e7d4].mUnk_04);
    }
    func_0206d8e0(0xa, &data_0210e924, 0x10, 0x10, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02044204;
}

void func_02044204(void) {
    s32 v4;
    s32 v2;
    struct Unk02044204Z *v1;
    s32 v7;
    s32 v5;
    s32 v6;
    s32 v3;
    s32 v8;

    v1 = func_0202f368();
    func_0206e770();
    func_0206e764();
    if (func_0202ac30((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_78, 0) != 0) {
        func_0202ec14(1);
        func_0202c03c((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_78, 0xf);
        v2 = v1->mUnk_30 > 0 ? 0 : 2;
        func_0203773c(v2);
        v1->mUnk_00 = (s32(*)()) func_02043ba4;
        return;
    }
    v3 = v1->mUnk_28;
    if (v3 > 0) {
        v1->mUnk_28 = v3 - 1;
    }
    v4 = v1->mUnk_2c;
    if (v4 > 0) {
        v1->mUnk_2c = v4 - 1;
    }
    if (v1->mUnk_2c == 1) {
        if ((v1->mUnk_24 & 2) != 0) {
            func_0206d8e0(0xa, &data_0210e924, 0x10, 0x10, 0x12);
        } else {
            func_0206d8e0(0xa, &data_0210e924, 0x10, 0x10, 0x10);
        }
    }
    v5 = func_0206d7c8();
    if (v5 == 0xa && v1->mUnk_2c == 0) {
        if ((v1->mUnk_24 & 2) == 0) {
            if (v1->mUnk_30 == 0) {
                func_0202ec14(4);
            } else {
                func_0206d788(0xa);
                v1->mUnk_28 = 0x23;
                v1->mUnk_2c = 0x24;
                func_0202ec14(0x15);
                (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_80->mUnk_08 = 0x60;
                v1->mUnk_24 = v1->mUnk_24 | 2;
                if ((v1->mUnk_24 & 1) == 0) {
                    v8 = 0;
                    if (data_020b8560[data_0210e7d4].mUnk_00 > 0) {
                        do {
                            func_0206d788(v8);
                            v8++;
                        } while (v8 < data_020b855c[data_0210e7d4].mUnk_04);
                    }
                }
            }
        } else if (v1->mUnk_28 == 0) {
            func_0206d788(0xa);
            v1->mUnk_2c = 0x24;
            (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_80->mUnk_08 = 0x83;
            func_0202ec14(0x15);
            v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
            if ((v1->mUnk_24 & 1) == 0) {
                v6 = 0;
                if (data_020b8560[data_0210e7d4].mUnk_00 > 0) {
                    v7 = 0x10;
                    do {
                        func_0206d8e0(v6, &data_0210e924, 0xf0, v7, v6 + 2);
                        v6++;
                        v7 += 0x20;
                    } while (v6 < data_020b855c[data_0210e7d4].mUnk_04);
                }
            }
        }
    }
    if ((v1->mUnk_24 & 2) == 0) {
        func_02043f44(v5);
        return;
    }
    func_02043e8c();
}

// non-matching: size: 24 bytes smaller (0x2a8 vs 0x2c0); 65 words differ (first +0x1c)
void func_02043f44(s32 a0) {
    s32 v1;
    struct Unk02043f44Z *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    struct Unk021139dc *v9;
    struct Unk021139dc *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    s32 v13;
    s32 v14;

    v1 = a0;
    v2 = func_0202f368();
    func_0206e770();
    v3 = -1;
    if (v2->mUnk_30 < 0x1e) {
        v4 = 0;
        if (data_020b8560[data_0210e7d4].mUnk_00 > 0) {
            v5 = 0;
            v6 = 0xc;
            do {
                if (v1 == v4) {
                    for (v7 = 0; v7 < 0x1e; v7++) {
                        if (data_0210e828[v7] == 0) {
                            v3 = v7;
                            data_0210e828[v7] = 1;
                            break;
                        }
                    }
                    if (v3 != -1) {
                        if (v4 != 0) {
                            func_0202c03c((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3], v4 + 8);
                        } else {
                            v8 = func_0206eab8();
                            v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
                            func_0202bfe4((*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3],
                                          (u16) (v8->mUnk_00 >> 0x10 >> 0xf));
                        }
                        do {
                            v9 = func_0206eab8();
                            v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
                            (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3]->mUnk_06 =
                                data_020b855c[data_0210e7d4].mUnk_06 - 0x40 + (u16) (v9->mUnk_00 >> 0x10 >> 9);
                            v10 = func_0206eab8();
                            v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
                            (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3]->mUnk_08 =
                                data_020b855c[data_0210e7d4].mUnk_08 - 0x40 + (u16) (v10->mUnk_00 >> 0x10 >> 9);
                            v11 = (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3];
                        } while (func_02043bd8(v11->mUnk_06, v11->mUnk_08) == 0);
                        v12 = (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v3];
                        data_0210e7d8[v2->mUnk_30] = v3;
                        v12->mUnk_0a = 0x21 - v2->mUnk_30;
                        v2->mUnk_30 = v2->mUnk_30 + 1;
                        func_0202ec14(0xc);
                    } else {
                        break;
                    }
                }
                v4++;
            } while (v4 < data_020b855c[data_0210e7d4].mUnk_04);
        }
    }
    if (v2->mUnk_30 == 0x1e && (v2->mUnk_24 & 1) == 0) {
        v13 = 0;
        if (data_020b8560[data_0210e7d4].mUnk_00 > 0) {
            do {
                func_0206d788(v13);
                v13++;
            } while (v13 < data_020b855c[data_0210e7d4].mUnk_04);
        }
        v2->mUnk_24 = v2->mUnk_24 | 1;
    }
    v14 = func_02043db4();
    if (v14 == -1) {
        return;
    }
    (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v14]->mUnk_0a = 1;
    v2->mUnk_32 = v14;
    func_0202ec14(0xb);
    v2->mUnk_00 = (s32(*)()) func_02043c30;
}

void func_02043e8c(void) {
    struct Unk02043e8cZ *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_02043db4();
    if (v2 == -1) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&((s32 *) data_0210e8a0)[v2]));
    ((s32 *) data_0210e8a0)[v2] = (s32) func_0202b024(1, &data_0210e924, 9, -1, 0);
    func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210e8a0)[v2], -0x64, 0x10, 0x21);
    data_0210e828[v2] = 0;
    v1->mUnk_30 = v1->mUnk_30 - 1;
    func_0202ec14(0x16);
    v3 = v1->mUnk_24;
    if ((v3 & 1) != 0) {
        v1->mUnk_24 = v3 & 0xfffe;
    }
}

// non-matching: regs: 14 words differ (first +0x10)
s32 func_02043db4(void) {
    struct Unk02043db4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = -1;
    for (v3 = v1->mUnk_30 - 1; v3 >= 0; v3--) {
        if (func_0202ac30(data_0210e8a0[((s16 *) data_0210e7d8)[v3]], 0) != 0) {
            v2 = v3;
            v4 = ((s16 *) data_0210e7d8)[v3];
            break;
        }
    }
    if (v2 == -1) {
        return -1;
    }
    v5 = v1->mUnk_30 - 1;
    if (v2 < v5) {
        do {
            v6 = v2 + 1;
            ((s16 *) data_0210e7d8)[v2] = ((s16 *) data_0210e7d8)[v6];
            v7 = 0x21 - v2;
            data_0210e8a0[((s16 *) data_0210e7d8)[v2]]->mUnk_0a = v7;
            v2 = v6;
            v5 = v1->mUnk_30 - 1;
        } while (v6 < v5);
    }
    ((s16 *) data_0210e7d8)[v5] = -1;
    return v4;
}

// non-matching: regs: 18 words differ (first +0xec)
void func_02043c30(void) {
    struct Unk02043c30Z *v1;
    struct Unk0211399c *v2;
    struct Unk0210e8a0 *v3;
    s32 v4;
    s32 *v5;
    s32 v6;
    struct Unk0207c53c *v7;
    struct Unk0210e8a0 *v8;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v2->mUnk_04 != 1) {
        data_0210e7d8[v1->mUnk_30 - 1] = v1->mUnk_32;
        (*(struct Unk0210e8a0 *) data_0210e8a0).mUnk_00[v1->mUnk_32]->mUnk_0a = 0x21 - (v1->mUnk_30 - 1);
        v1->mUnk_00 = (s32(*)()) func_02044204;
        return;
    }
    if (func_02043bd8(v2->mUnk_00, v2->mUnk_02) != 0) {
        v3 = (struct Unk0210e8a0 *) data_0210e8a0;
        v3->mUnk_00[v1->mUnk_32]->mUnk_06 = v2->mUnk_00;
        v3->mUnk_00[v1->mUnk_32]->mUnk_08 = v2->mUnk_02;
        return;
    }
    v4 = data_0210e7d4 * 0xa;
    v5 = &data_0210e7d4;
    v6 = FX_Atan2Idx((s16) (v2->mUnk_02 - *(s16 *) ((u8 *) data_020b8564 + v4)),
                     (s16) (v2->mUnk_00 - *(s16 *) ((u8 *) data_020b8562 + v4))) >>
         4 << 1;
    v7 = data_0207c53c;
    v8 = (struct Unk0210e8a0 *) data_0210e8a0;
    v8->mUnk_00[v1->mUnk_32]->mUnk_06 = data_020b8562[*v5].mUnk_00 + (v7->mUnk_00[v6 + 1] << 6) / 0x1000;
    v8->mUnk_00[v1->mUnk_32]->mUnk_08 = data_020b8564[*v5].mUnk_00 + (v7->mUnk_00[v6] << 6) / 0x1000;
}

s32 func_02043bd8(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = data_0210e7d4 * 0xa;
    v2 = a0 - *(s16 *) ((u8 *) data_020b8562 + v1);
    v3 = a1 - *(s16 *) ((u8 *) data_020b8564 + v1);
    return v2 * v2 + v3 * v3 < 0x1000;
}

void func_02043ba4(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02043afc(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 3) {
        v2 = 2;
    }
    data_0210e688 = v2;
    func_020439f0();
    func_0204395c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020438c4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02043ac0;
    func_0202c1a0(1);
}
