#include "main/code_02061654.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_02060ab8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_020621dc(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02112598 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 3;
    }
    func_020620fc();
    func_02062070();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02061eac, 0x10);
    v1->mUnk_00 = (s32(*)()) func_020621a0;
    v1->mUnk_14 = (s32(*)()) func_02062184;
    func_0202c1a0(1);
}

void func_020621a0(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02112598;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02112598 = 0;
    }
}

void func_02062184(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0206203c();
}

s32 func_020620fc(void) {
    s32 v1;
    struct Unk020620fcY b4;

    b4.mUnk_00 = data_0208431c.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 16 bytes larger (0x9c vs 0x8c); 26 words differ (first +0x8)
void func_02062070(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk02062070Z *) ((u8 *) v1) = *(struct Unk02062070Z *) ((u8 *) data_02084338);
    }
    *(struct Unk02062070Y *) ((u8 *) v1) = *(struct Unk02062070Y *) ((u8 *) data_02084338);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_021125dc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02112644));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_021126ac));
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02112714));
    func_02037fd8((u8 *) ((s32) data_02112714));
}

void func_0206203c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_021125dc;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

// non-matching: size: 8 bytes smaller (0x188 vs 0x190); 17 words differ (first +0x58)
void func_02061eac(void) {
    void *v1;
    struct Unk020d3328 *v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    s32 v6;
    struct Unk02061eacX *v7;

    v1 = func_0202f368();
    v2 = func_020197fc();
    func_02019b4c(data_02112714);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0x708);
    *(s32 *) ((u8 *) v1 + 0x38) = 0x12c;
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    if ((u16) (v3->mUnk_00 >> 0x10 >> 0xf) == 0) {
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        *(s32 *) ((u8 *) v1 + 0x38) -= (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 5) >> 0x10) * 0xa;
    } else {
        v5 = func_0206eab8();
        v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
        *(s32 *) ((u8 *) v1 + 0x38) =
            (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 5) >> 0x10) * 0xa + *(s32 *) ((u8 *) v1 + 0x38);
    }
    *(s32 *) ((u8 *) v1 + 0x3c) = 0x258;
    if (v2->mUnk_16 == 4) {
        *(s32 *) ((u8 *) v1 + 0x40) = 5 - (v2->mUnk_30.mUnk_00 << 1);
    } else {
        *(s32 *) ((u8 *) v1 + 0x40) = 5;
    }
    func_02061dd4();
    for (v6 = 0; v6 < 0x3c; v6++) {
        v7 = (struct Unk02061eacX *) func_0202f564((s32(*)()) func_02061654, 0x11);
        v7->mUnk_24 = v1;
        v7->mUnk_28 = (void *) v6;
    }
    func_0202f564((s32(*)()) func_02061218, 0x12)->mUnk_28 = (s32) v1;
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_02061d6c;
}

void func_02061dd4(void) {
    struct Unk02060ab8Y *v1;
    struct Unk020553c0Y *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(1, &data_021125dc, 2, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x1e;
    v1->mUnk_1c = func_0202b024(1, data_021126ac, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x48;
    v1->mUnk_1c->mUnk_0a = 0x1d;
    v1->mUnk_20 = func_0202b024(1, &data_021125dc, 0x22, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x5a;
    v1->mUnk_20->mUnk_08 = 0x95;
    v1->mUnk_20->mUnk_0a = 0x1d;
}

void func_02061d6c(void) {
    struct Unk02061d6cZ *v1;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    if (v1->mUnk_34 == 0) {
        func_0202ec14(0x19);
        v1->mUnk_34 = 1;
    }
    if (v1->mUnk_30 < 0x3c) {
        return;
    }
    v1->mUnk_24 = 1;
    v1->mUnk_34 = 0;
    v1->mUnk_30 = v1->mUnk_34;
    v1->mUnk_00 = (s32(*)()) func_02061bec;
}

// non-matching: size, frame: 56 bytes larger (0x1b8 vs 0x180); 79 words differ (first +0x0)
void func_02061bec(void) {
    void *v1;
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
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    u8 b0[20];
    u8 b20[20];
    u8 b40[20];

    v1 = func_0202f368();
    v2 = (s32) b0;
    *(struct Unk02061becZ *) ((u8 *) v2) = *(struct Unk02061becZ *) ((u8 *) data_020842f4);
    v3 = (s32) data_02084308;
    v4 = *(s32 *) ((u8 *) data_020842f4);
    v5 = *(s32 *) ((u8 *) v3);
    v6 = *(s32 *) ((u8 *) v3 + 4);
    v7 = *(s32 *) ((u8 *) v3 + 8);
    v8 = *(s32 *) ((u8 *) v3 + 0xc);
    v9 = v3 + 0x10;
    *(s32 *) ((u8 *) v2) = v4;
    v10 = (s32) b20;
    v11 = v10;
    *(s32 *) ((u8 *) v11) = v5;
    *(s32 *) ((u8 *) v11 + 4) = v6;
    *(s32 *) ((u8 *) v11 + 8) = v7;
    *(s32 *) ((u8 *) v11 + 0xc) = v8;
    v12 = v11 + 0x10;
    v13 = (s32) data_020842e0;
    v14 = *(s32 *) ((u8 *) v9);
    v15 = *(s32 *) ((u8 *) v13);
    v16 = *(s32 *) ((u8 *) v13 + 4);
    v17 = *(s32 *) ((u8 *) v13 + 8);
    v18 = *(s32 *) ((u8 *) v13 + 0xc);
    v19 = v13 + 0x10;
    *(s32 *) ((u8 *) v12) = v14;
    v20 = (s32) b40;
    v21 = v20;
    *(s32 *) ((u8 *) v21) = v15;
    *(s32 *) ((u8 *) v21 + 4) = v16;
    *(s32 *) ((u8 *) v21 + 8) = v17;
    *(s32 *) ((u8 *) v21 + 0xc) = v18;
    v22 = v21 + 0x10;
    *(s32 *) ((u8 *) v22) = *(s32 *) ((u8 *) v19);
    (*(s32 *) ((u8 *) v1 + 0x34))++;
    v23 = *(s32 *) ((u8 *) v1 + 0x34) << 0xf;
    v24 = *(s16 *) ((u8 *) data_0207c53c + (v23 + ((u32) (v23 >> 2) >> 0x1d) >> 7 << 2)) << 2;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = v24 / 0x1000 + 0x48;
    if (*(s32 *) ((u8 *) v1 + 0x34) != 8) {
        return;
    }
    *(s32 *) ((u8 *) v1 + 0x34) = 0;
    func_02038384(1);
    if (*(s32 *) ((u8 *) v1 + 0x40) == 1) {
        v25 = func_0202f6d0();
        OS_SPrintf((char *) ((s32) data_0211259c), (char *) (*(s32 *) ((u8 *) b0 + (v25 << 2))),
                   (s32) func_0206e94c(*(s32 *) ((u8 *) v1 + 0x38), 0));
    } else {
        v26 = func_0202f6d0();
        OS_SPrintf((char *) ((s32) data_0211259c), (char *) (*(s32 *) ((u8 *) b20 + (v26 << 2))),
                   (s32) func_0206e94c(*(s32 *) ((u8 *) v1 + 0x38), 0));
    }
    func_020537b8((u8 *) ((s32) data_0211259c), func_0206e94c(*(s32 *) ((u8 *) v1 + 0x40), 0));
    func_020537b8((u8 *) ((s32) data_0211259c), (u8 *) (*(s32 *) ((u8 *) b40 + (func_0202f6d0() << 2))));
    func_02037f5c((u8 *) ((s32) data_0211259c));
    *(s32 *) ((u8 *) v1) = (s32) func_0206191c;
}

// non-matching: size, frame: 44 bytes larger (0x2fc vs 0x2d0); 64 words differ (first +0x4)
void func_0206191c(void) {
    struct Unk0206191cZ *v1;
    s32 v2;
    struct Unk021139ac *v3;
    struct Unk0211399c *v4;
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
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    v3 = func_0206e764();
    if (v2 == 0) {
        if (func_0202ac30(v1->mUnk_20, 0) != 0) {
            func_0202ec14(0x60);
            v1->mUnk_24 = v1->mUnk_24 ^ 2;
        } else if (func_0206e764()->mUnk_04 == 1) {
            v1->mUnk_34 = 0;
            if (v1->mUnk_30 != 0) {
                v1->mUnk_30 = 0;
                func_0202b284(0x1000);
            }
            v1->mUnk_28 = v3->mUnk_00;
            v1->mUnk_2a = v3->mUnk_02;
            func_02060f74();
            func_0202ec14(0x1c);
            func_0206dc78(6);
            v1->mUnk_2c = 1;
            v1->mUnk_44 = 2;
        } else if (v1->mUnk_30 != 0) {
            v1->mUnk_34 = v1->mUnk_34 + 1;
            if (v1->mUnk_34 == 0x1e) {
                func_0202b284(0x1000);
                v1->mUnk_30 = 0;
                v1->mUnk_34 = 0;
            }
        } else {
            v21 = v1->mUnk_44;
            if (v21 == 0) {
                func_0206dd48(0x80, 0x48);
                v1->mUnk_44 = 1;
            } else if (v21 >= 2 && (v1->mUnk_44 = v21 + 1) == 0xb4) {
                v1->mUnk_44 = 0;
            }
        }
    } else if (v2 == 1) {
        v4 = func_0206e770();
        if (v4->mUnk_04 == 1) {
            v5 = v4->mUnk_02;
            v6 = v1->mUnk_2a;
            if (v6 < v5 + 2 && v6 > v5 - 2) {
                v7 = v4->mUnk_00;
                v8 = v1->mUnk_28;
                if (v8 >= v7 + 2 || v8 <= v7 - 2) {
                    goto l103;
                }
            } else {
            l103:;
                v9 = v5 - v6;
                v10 = v4->mUnk_00 - v1->mUnk_28;
                v11 = v10 * v10 + v9 * v9;
                v12 = FX_Atan2Idx(v9, v10);
                v13 = v1->mUnk_28;
                v14 = v1->mUnk_2a;
                v15 = 0;
                if (v11 > 0) {
                    v16 = v12 >> 4 << 1;
                    v17 = ((s16 *) data_0207c53c)[v16 + 1];
                    v18 = ((s16 *) data_0207c53c)[v16];
                    do {
                        v19 = v15 * v17;
                        v20 = v15 * v18;
                        v1->mUnk_28 = v13 + v19 / 0x1000;
                        v1->mUnk_2a = v14 + v20 / 0x1000;
                        func_02060f74();
                        if (v1->mUnk_30 > 0x100) {
                            v1->mUnk_2c = 0;
                            break;
                        }
                        v15 += 2;
                    } while (v11 > v15 * v15);
                }
                v1->mUnk_28 = v4->mUnk_00;
                v1->mUnk_2a = v4->mUnk_02;
            }
        } else {
            v1->mUnk_2c = 0;
        }
        if (v1->mUnk_2c == 0) {
            func_0202ebc4(0x1c);
        }
    }
    if (func_02038374() != 2 && v1->mUnk_3c > v1->mUnk_38 && v1->mUnk_40 != 0) {
        return;
    }
    func_0202b284(0x1000);
    v1->mUnk_24 = 1;
    v1->mUnk_34 = 0;
    func_02038384(0);
    func_0202ebc4(0x1c);
    v1->mUnk_00 = (s32(*)()) func_02061814;
}

void func_02061814(void) {
    struct Unk02061814Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            v3 = v1->mUnk_38 - v1->mUnk_3c;
            if (v3 < 0) {
                v3 = -v3;
            }
            if (v3 <= 0x14) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                if (v3 == 0) {
                    func_02019818(0);
                } else {
                    func_02019818(1);
                }
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v4 = v1->mUnk_38 - v1->mUnk_3c;
            if (v4 < 0) {
                v4 = -v4;
            }
            if (v4 == 0) {
                func_02019818(0);
            } else if (v4 <= 0x14) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_02112598 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02061654(void) {
    struct Unk02061654Y *v1;
    struct Unk021139dc *v2;
    u16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v3 = (u32) ((v2->mUnk_00 >> 0x10) * 6) >> 0x10;
    v4 = func_020197fc()->mUnk_14 == 0 ? 0 : 0xc;
    v1->mUnk_1c = func_0202b024(1, data_02112644, v4 + v3, -1, 0);
    v1->mUnk_20 = func_0202b024(1, data_02112644, v4 + 6 + v3, -1, 0);
    v5 = v1->mUnk_28;
    if (v5 >= 0x28) {
        v5 -= 0x28;
        v6 = 0x14;
        v7 = 0x32;
    } else if (v5 >= 0x18) {
        v5 -= 0x18;
        v6 = 0x10;
        v7 = 0x28;
    } else if (v5 >= 0xc) {
        v5 -= 0xc;
        v6 = 0xc;
        v7 = 0x1e;
    } else if (v5 >= 4) {
        v6 = 8;
        v7 = 0x14;
        v5 -= 4;
    } else {
        v6 = 4;
        v7 = 0xa;
    }
    v8 = v7 * ((s16 *) data_0207c53c)[(u16) ((v5 << 0x10) / v6) >> 4 << 1];
    v1->mUnk_1c->mUnk_06 = v8 / 0x1000 + 0x80;
    v9 = v7 / 2 * ((s16 *) data_0207c53c)[((u16) ((v5 << 0x10) / v6) >> 4 << 1) + 1];
    v1->mUnk_38 = v9 / 0x1000;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_38 - 0x3c;
    v1->mUnk_1c->mUnk_0a = 0x17;
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x18;
    v1->mUnk_00 = (s32(*)()) func_02061590;
}
