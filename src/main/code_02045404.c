#include "main/code_02045404.h"
#include "fixed_arctangent.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

// non-matching: regs, order: 159 words differ (first +0x18)
void func_02045a80(s32 a0) {
    struct Unk0210ef60 *v4;
    s32 v23;
    struct Unk0210bc6c *v18;
    struct Unk021139dc *v16;
    struct Unk02045a80Z *v1;
    struct Unk0210bc6c *v26;
    struct Unk021139dc *v5;
    s32 v8;
    s32 v15;
    struct Unk021139dc *v17;
    s32 v21;
    struct Unk0210ef60 *v25;
    s32 v13;
    struct Unk0210bc6c *v19;
    struct Unk0210ef60 *v11;
    s32 v14;
    s16 *v24;
    s32 v29;
    struct Unk0210bc6c *v7;
    s32 v20;
    s32 v9;
    s32 v10;
    s32 v22;
    struct Unk021139dc *v6;
    s32 v12;
    s32 v27;
    struct Unk021139ac *v3;
    struct Unk0211399c *v2;
    s32 v30;
    s32 v28;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (a0 == 7 && (v1->mUnk_24 & 1) == 0) {
        func_0202b014(data_0210ef60.mUnk_50, 0x80, 0x60, 0x31);
        v1->mUnk_24 = v1->mUnk_24 | 1;
        func_0206d788(7);
        func_0202ec14(0xc);
    }
    if (v1->mUnk_32 < 5 && a0 == 6) {
        v4 = &data_0210ef60;
        do {
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            v4->mUnk_00[v1->mUnk_32 + 0x15]->mUnk_06 = (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xa0) >> 0x10) + 0x30;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v4->mUnk_00[v1->mUnk_32 + 0x15]->mUnk_08 = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x78) >> 0x10) + 0x24;
            v7 = v4->mUnk_00[v1->mUnk_32 + 0x15];
        } while (func_02045404(v7->mUnk_06, v7->mUnk_08) == 0);
        v8 = v1->mUnk_32;
        data_0210ef60.mUnk_00[v8 + 0x15]->mUnk_0a = v8 + 0xb;
        v9 = v1->mUnk_32;
        data_0210ef2c[v9] = v9;
        v1->mUnk_32 = v1->mUnk_32 + 1;
        func_020454a0();
        if (v1->mUnk_32 >= 5) {
            func_0206d788(6);
        }
        func_0202ec14(0xc);
    }
    if (v1->mUnk_30 < 0x14) {
        v10 = 0;
        v11 = &data_0210ef60;
        v12 = 0;
        v13 = 0xc;
        do {
            if (a0 == v10) {
                for (v14 = 0; v14 < 0x14; v14++) {
                    if (v1->mUnk_38[v14] == 0) {
                        v15 = v14;
                        v1->mUnk_38[v14] = 1;
                        break;
                    }
                }
                if (v15 != -1) {
                    func_0202c03c(v11->mUnk_00[v15], v10 + 0xe);
                    do {
                        v16 = func_0206eab8();
                        v16->mUnk_00 = v16->mUnk_04 * v16->mUnk_00 + v16->mUnk_08;
                        v11->mUnk_00[v15]->mUnk_06 = (u16) ((u32) ((v16->mUnk_00 >> 0x10) * 0xa0) >> 0x10) + 0x30;
                        v17 = func_0206eab8();
                        v17->mUnk_00 = v17->mUnk_04 * v17->mUnk_00 + v17->mUnk_08;
                        v11->mUnk_00[v15]->mUnk_08 = (u16) ((u32) ((v17->mUnk_00 >> 0x10) * 0x78) >> 0x10) + 0x24;
                        v18 = v11->mUnk_00[v15];
                    } while (func_02045404(v18->mUnk_06, v18->mUnk_08) == 0);
                    v19 = v11->mUnk_00[v15];
                    data_0210ef38[v1->mUnk_30] = v15;
                    v19->mUnk_0a = 0x30 - v1->mUnk_30;
                    func_0202ec14(0xc);
                    v1->mUnk_30 = v1->mUnk_30 + 1;
                } else {
                    break;
                }
            }
            v10++;
        } while (v10 < 6);
    }
    if (v1->mUnk_30 == 0x14 && (v1->mUnk_24 & 2) == 0) {
        for (v20 = 0; v20 < 6; v20++) {
            func_0206d788(v20);
        }
        v1->mUnk_24 = v1->mUnk_24 | 2;
    }
    if (data_020b8bec[data_0210ef28] == 1) {
        v21 = v1->mUnk_32;
        v22 = 0;
        if (v21 > 0) {
            v23 = v2->mUnk_00;
            v24 = data_0210ef2c;
            v25 = &data_0210ef60;
            do {
                v26 = v25->mUnk_00[(s16) (v24[v22] + 0x15)];
                v27 = v26->mUnk_06;
                if (v27 - 0x18 <= v23 && v23 <= v27 + 0x18) {
                    v28 = v26->mUnk_08;
                    v29 = v2->mUnk_02;
                    if (v28 - 0x20 <= v29 && v29 <= v28 - 8 && v3->mUnk_04 == 1) {
                        v1->mUnk_24 = v1->mUnk_24 | 0x10;
                        v1->mUnk_36 = v24[v22] + 0x15;
                        v25->mUnk_00[v24[v22] + 0x15]->mUnk_0a = 0;
                        func_0202ec14(0xb);
                        v1->mUnk_00 = (s32(*)()) func_02045678;
                        return;
                    }
                }
                v22++;
            } while (v22 < v21);
        }
    }
    v30 = func_0204556c();
    if (v30 != -1) {
        v1->mUnk_34 = v30;
        v1->mUnk_36 = v30;
        data_0210ef60.mUnk_00[v30]->mUnk_0a = 6;
        v1->mUnk_24 = v1->mUnk_24 | 8;
        func_0202ec14(0xb);
        v1->mUnk_00 = (s32(*)()) func_02045678;
        return;
    }
    if (func_0202ac30(data_0210ef60.mUnk_50, 0) == 0) {
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 | 4;
    v1->mUnk_36 = 0x14;
    func_0202ec14(0xb);
    v1->mUnk_00 = (s32(*)()) func_02045678;
}

// non-matching: size: 20 bytes larger (0x250 vs 0x23c); 58 words differ (first +0xc)
void func_02045844(void) {
    struct Unk02045844Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (data_020b8bec[data_0210ef28] == 1) {
        v4 = v1->mUnk_32;
        v5 = 0;
        if (v4 > 0) {
            v6 = v2->mUnk_00;
            do {
                v7 = data_0210ef2c[v5];
                v8 = data_0210ef60.mUnk_00[(s16) (v7 + 0x15)];
                v9 = v8->mUnk_06;
                if (v9 - 0x18 <= v6 && v6 <= v9 + 0x18) {
                    v10 = v8->mUnk_08;
                    v11 = v2->mUnk_02;
                    if (v10 - 0x20 <= v11 && v11 <= v10 - 8 && v3->mUnk_04 == 1) {
                        if (v7 < v4 - 1) {
                            do {
                                v12 = v7 + 0x16;
                                v13 = v7 + 0x15;
                                v7++;
                                data_0210ef60.mUnk_00[v13]->mUnk_06 = data_0210ef60.mUnk_00[v12]->mUnk_06;
                                data_0210ef60.mUnk_00[v13]->mUnk_08 = data_0210ef60.mUnk_00[v12]->mUnk_08;
                                data_0210ef60.mUnk_00[v13]->mUnk_0a = data_0210ef60.mUnk_00[v12]->mUnk_0a;
                                v4 = v1->mUnk_32;
                            } while (v7 < v4 - 1);
                            goto l67;
                        }
                    l67:;
                        data_0210ef60.mUnk_00[v4 + 0x14]->mUnk_06 = -0x64;
                        v14 = 0;
                        v1->mUnk_32 = v1->mUnk_32 - 1;
                        if (v1->mUnk_32 > 0) {
                            do {
                                data_0210ef2c[v14] = v14;
                                v14++;
                            } while (v14 < v1->mUnk_32);
                            func_0202ec14(0x16);
                            func_020454a0();
                            return;
                        }
                        func_0202ec14(0x16);
                        func_020454a0();
                        return;
                    }
                }
                v5++;
            } while (v5 < v4);
        }
    }
    v15 = func_0204556c();
    if (v15 != -1) {
        data_0210ef60.mUnk_00[v15]->mUnk_06 = -0x32;
        v1->mUnk_38[v15] = 0;
        v1->mUnk_30 = v1->mUnk_30 - 1;
        func_0202ec14(0x16);
        v16 = v1->mUnk_24;
        if ((v16 & 2) != 0) {
            v1->mUnk_24 = v16 & 0xfffd;
        }
        return;
    }
    if (func_0202ac30(data_0210ef60.mUnk_50, 0) == 0) {
        return;
    }
    data_0210ef60.mUnk_50->mUnk_08 = -0x50;
    v17 = v1->mUnk_24;
    if ((v17 & 1) != 0) {
        v1->mUnk_24 = v17 & 0xfffe;
    }
    func_0202ec14(0x16);
}

// non-matching: regs: 6 words differ (first +0x114)
void func_02045678(void) {
    void *v1;
    struct Unk0211399c *v2;
    u16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = *(u16 *) ((u8 *) v2 + 2);
    if (*(u16 *) ((u8 *) v2 + 4) != 1) {
        if ((*(s32 *) ((u8 *) v1 + 0x24) & 8) != 0) {
            *(u16 *) ((u8 *) data_0210ef38 + (*(s16 *) ((u8 *) v1 + 0x30) - 1 << 1)) = *(s16 *) ((u8 *) v1 + 0x34);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ef60 + (*(s16 *) ((u8 *) v1 + 0x34) << 2)) + 0xa) =
                0x30 - (*(s16 *) ((u8 *) v1 + 0x30) - 1);
        }
        if ((*(s32 *) ((u8 *) v1 + 0x24) & 0x10) != 0) {
            func_020454a0();
        }
        v4 = *(s32 *) ((u8 *) v1 + 0x24);
        if ((v4 & 4) != 0) {
            *(s32 *) ((u8 *) v1 + 0x24) = v4 & 0xfffb;
        }
        v5 = *(s32 *) ((u8 *) v1 + 0x24);
        if ((v5 & 8) != 0) {
            *(s32 *) ((u8 *) v1 + 0x24) = v5 & 0xfff7;
        }
        v6 = *(s32 *) ((u8 *) v1 + 0x24);
        if ((v6 & 0x10) != 0) {
            *(s32 *) ((u8 *) v1 + 0x24) = v6 & 0xffef;
        }
        *(s32 *) ((u8 *) v1) = (s32) func_02045f20;
        return;
    }
    v7 = *(s16 *) ((u8 *) v1 + 0x36);
    if (v7 >= 0x15 && v7 <= 0x1a) {
        v3 += 0x10;
    }
    if (func_02045404(*(u16 *) ((u8 *) v2), v3) != 0) {
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ef60 + (*(s16 *) ((u8 *) v1 + 0x36) << 2)) + 6) =
            *(u16 *) ((u8 *) v2);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ef60 + (*(s16 *) ((u8 *) v1 + 0x36) << 2)) + 8) = v3;
        return;
    }
    v8 = v3 - 0x60;
    v9 = *(u16 *) ((u8 *) v2) - 0x80;
    v10 = (s16) * (s16 *) ((u8 *) data_0207c53c + ((FX_Atan2Idx(v8, v9) >> 4 << 1) + 1 << 1)) * 0x50;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ef60 + (*(s16 *) ((u8 *) v1 + 0x36) << 2)) + 6) = v10 / 0x1000 + 0x80;
    v11 = (s16) * (s16 *) ((u8 *) data_0207c53c + (FX_Atan2Idx(v8, v9) >> 4 << 2)) * 0x3c;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210ef60 + (*(s16 *) ((u8 *) v1 + 0x36) << 2)) + 8) = v11 / 0x1000 + 0x60;
}

void func_02045644(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: regs: 14 words differ (first +0x10)
s32 func_0204556c(void) {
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
        if (func_0202ac30(data_0210ef60.mUnk_00[data_0210ef38[v3]], 0) != 0) {
            v2 = v3;
            v4 = data_0210ef38[v3];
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
            data_0210ef38[v2] = data_0210ef38[v6];
            v7 = 0x30 - v2;
            data_0210ef60.mUnk_00[data_0210ef38[v2]]->mUnk_0a = v7;
            v2 = v6;
            v5 = v1->mUnk_30 - 1;
        } while (v6 < v5);
    }
    data_0210ef38[v5] = -1;
    return v4;
}

// non-matching: size, frame: 20 bytes larger (0xe0 vs 0xcc); 37 words differ (first +0x0)
void func_020454a0(void) {
    struct Unk02032464Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = v1->mUnk_32;
    for (v3 = 0; v3 < v2 - 1; v3++) {
        v4 = v3 + 1;
        while (v4 < v2) {
            v5 = v4 << 1;
            v6 = *(s16 *) ((u8 *) data_0210ef2c + v5);
            v7 = data_0210ef2c[v3];
            v4++;
            if (data_0210ef60.mUnk_00[v7 + 0x15]->mUnk_08 < data_0210ef60.mUnk_00[v6 + 0x15]->mUnk_08) {
                data_0210ef2c[v3] = v6;
                *(u16 *) ((u8 *) data_0210ef2c + v5) = v7;
            }
            v2 = v1->mUnk_32;
        }
    }
    v8 = 0;
    if (v2 <= 0) {
        return;
    }
    do {
        v9 = data_0210ef2c[v8];
        v10 = v8 + 0xa;
        v8++;
        data_0210ef60.mUnk_00[v9 + 0x15]->mUnk_0a = v10;
    } while (v8 < v1->mUnk_32);
}

// non-matching: size: 4 bytes smaller (0x98 vs 0x9c); 27 words differ (first +0x4)
s32 func_02045404(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = a0 - 0x80;
    v2 = a1 - 0x60;
    v3 = (s16) * (s16 *) ((u8 *) data_0207c53c + ((FX_Atan2Idx(a1 - 0x60, v1) >> 4 << 1) + 1 << 1)) * 0x50;
    v4 = (s16) * (s16 *) ((u8 *) data_0207c53c + (FX_Atan2Idx(v2, v1) >> 4 << 2)) * 0x3c;
    v5 = v4 / 0x1000;
    v6 = v3 / 0x1000;
    return v1 * v1 + v2 * v2 < v6 * v6 + v5 * v5;
}
