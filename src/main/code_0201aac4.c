#include "main/code_0201aac4.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

// non-matching: size, frame: 4 bytes smaller (0x650 vs 0x654); 152 words differ (first +0xc)
void func_0201aac4(void) {
    struct Unk020d3328 *v1;
    struct Unk0201aac4_109 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk0210bc6c *v14;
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
    struct Unk0202d4f8 *v27;
    struct Unk0202d4f8 *v28;
    s32 v29;
    struct Unk0210bc6c *v30;
    struct Unk0210bc6c *v31;
    struct Unk0210bc6c *v32;
    struct Unk0210bc6c *v33;
    struct Unk0210bc6c *v34;
    s32 v35;
    s32 v36;
    s32 *v37;
    s32 v38;
    s32 v39;
    s32 v41;
    s32 v42;
    s32 v43;
    s32 v44;
    s32 v45;
    struct Unk0210bc6c *v46;
    struct Unk0210bc6c *v47;
    struct Unk0210bc6c *v48;
    struct Unk0210bc6c *v49;
    struct Unk0210bc6c *v50;
    struct Unk0210bc6c **v51;
    s32 v52;

    v1 = func_020197fc();
    v2 = func_0202f368();
    v1->mUnk_2c = func_02019598(v1->mUnk_1e);
    v3 = v2->mUnk_20;
    v4 = v1->mUnk_2c->mUnk_00;
    if (v3 <= 5) {
        switch (v3) {
            case 0:
                data_020d34a8 = -1;
                v2->mUnk_50[v4] = func_0202b024(1, &data_020d34c4, 2, -1, 1);
                func_0202b014(v2->mUnk_50[v4], 0x80, 0x20, 6);
                v5 = 0;
                (v2->mUnk_50[v4])->mUnk_0e = v5;
                v6 = v2->mUnk_50[v4];
                v6->mUnk_0c = v6->mUnk_0e;
                v7 = v1->mUnk_2c->mUnk_00;
                if (v7 > 0) {
                    v8 = 0x4e;
                    v9 = 2;
                    v10 = 2;
                    v11 = 0;
                    v12 = 5;
                    do {
                        v2->mUnk_50[v5] = func_0202b024(1, &data_020d34c4, -1, v10, 1);
                        func_0202b014(v2->mUnk_50[v5], 0x80, (s16) v8, v12);
                        func_0202beb4(v2->mUnk_50[v5]);
                        v2->mUnk_28[v5] = v9;
                        v2->mUnk_50[v5]->mUnk_0e = v11;
                        v14 = v2->mUnk_50[v5];
                        v5++;
                        v8 += 0x1e;
                        v9 += 2;
                        v14->mUnk_0c = v14->mUnk_0e;
                    } while (v5 < v1->mUnk_2c->mUnk_00);
                }
                v2->mUnk_1c = 0;
                func_0202ddc4(3, 0);
                v2->mUnk_20 = v2->mUnk_20 + 1;
                break;
            case 1:
                v15 = 0;
                v2->mUnk_1c = v2->mUnk_1c + 1;
                if (v1->mUnk_2c->mUnk_00 + 1 <= 0) {
                    return;
                }
                v16 = 0x4e;
                v17 = 0;
                v18 = 1;
                v19 = 2;
                v20 = 0x15;
                v21 = 0x80;
                v22 = 3;
                v23 = 0x1000;
                do {
                    v24 = v2->mUnk_28[v15];
                    v25 = v2->mUnk_1c;
                    if (v25 >= v24) {
                        if (v25 - v24 == 8) {
                            if (v15 != v4) {
                                v26 = 2;
                                if (((struct Unk02019480Y *) func_0202f7e0())
                                        ->mUnk_0c[v1->mUnk_2c->mUnk_08[v15].mUnk_00]
                                        .mUnk_00 != 0) {
                                    v26 = 1;
                                }
                                v27 = func_0201f4a0(v26 + 8);
                                v28 = v27;
                                v27->mUnk_04 = v21;
                                v27->mUnk_06 = v16;
                                func_020537ac(v28->mUnk_18 + 1, v1->mUnk_2c->mUnk_08[v15].mUnk_04[func_0202f6d0()]);
                                v2->mUnk_3c[v15] = func_0201f4ec(v26 + 8, data_020d3594);
                            } else {
                                func_0202ec14(v20);
                                func_0201f4a0(8);
                                v2->mUnk_3c[v15] = func_0201f4ec(8, data_020d3594);
                            }
                        }
                        v29 = v2->mUnk_1c - v2->mUnk_28[v15];
                        if (v29 <= 9) {
                            v33 = v2->mUnk_50[v15];
                            v33->mUnk_0c = v33->mUnk_0c + 0x200;
                            v34 = v2->mUnk_50[v15];
                            v34->mUnk_0e = v34->mUnk_0c;
                        } else if (v29 <= 0xb) {
                            v30 = v2->mUnk_50[v15];
                            v30->mUnk_0c = v30->mUnk_0c - 0x100;
                            v31 = v2->mUnk_50[v15];
                            v31->mUnk_0e = v31->mUnk_0c;
                        } else {
                            (v2->mUnk_50[v15])->mUnk_0e = v23;
                            v32 = v2->mUnk_50[v15];
                            v32->mUnk_0c = v32->mUnk_0e;
                            if (v15 == v1->mUnk_2c->mUnk_00 - 1) {
                                v2->mUnk_1c = v17;
                                v2->mUnk_20 = v22;
                            }
                        }
                    }
                    v16 += 0x1e;
                    v15++;
                } while (v15 < v1->mUnk_2c->mUnk_00 + 1);
                break;
            case 3:
                v35 = 0;
                if (v4 <= 0) {
                    return;
                }
                v36 = 0;
                v37 = &v2->mUnk_20;
                do {
                    if (func_0202ac30(v2->mUnk_50[v35], v36) != 0) {
                        v2->mUnk_24 = v35;
                        func_0202bda4(v2->mUnk_50[v35]);
                        func_0202c03c(v2->mUnk_50[v35], 5);
                        v2->mUnk_1c = 0;
                        *v37 = *v37 + 1;
                        if (v35 == v1->mUnk_2c->mUnk_00 - 1) {
                            func_0202ec14(3);
                        } else {
                            func_0202ec14(7);
                        }
                    }
                    v35++;
                } while (v35 < v1->mUnk_2c->mUnk_00);
                break;
            case 4:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                if (v2->mUnk_1c <= 4) {
                    return;
                }
                v38 = v1->mUnk_2c->mUnk_00;
                for (v39 = (v38 << 1) + 2; v38 > 0; v39 -= 2) {
                    v2->mUnk_28[v38] = v39;
                    v38--;
                }
                v2->mUnk_1c = 0;
                v2->mUnk_20 = v2->mUnk_20 + 1;
                break;
            case 5:
                v41 = 0;
                v2->mUnk_1c = v2->mUnk_1c + 1;
                if (v1->mUnk_2c->mUnk_00 + 1 <= 0) {
                    return;
                }
                v42 = 0x16;
                do {
                    v43 = v2->mUnk_28[v41];
                    v44 = v2->mUnk_1c;
                    if (v44 >= v43) {
                        if (v44 - v43 == 4) {
                            if (v41 != v4) {
                                func_0202dcb0(func_0201f4a0(9)->mUnk_00, v2->mUnk_3c[v41]);
                            } else {
                                func_0202dcb0(func_0201f4a0(8)->mUnk_00, v2->mUnk_3c[v41]);
                                data_020d34a8 = v2->mUnk_24;
                                func_0202ec14(0x16);
                            }
                        }
                        v45 = v2->mUnk_1c - v2->mUnk_28[v41];
                        if (v45 <= 2) {
                            v49 = v2->mUnk_50[v41];
                            v49->mUnk_0c = v49->mUnk_0c + 0x100;
                            v50 = v2->mUnk_50[v41];
                            v50->mUnk_0e = v50->mUnk_0c;
                        } else if (v45 <= 9) {
                            v46 = v2->mUnk_50[v41];
                            v46->mUnk_0c = v46->mUnk_0c - 0x200;
                            v47 = v2->mUnk_50[v41];
                            v47->mUnk_0e = v47->mUnk_0c;
                        } else {
                            (v2->mUnk_50[v41])->mUnk_0e = 0;
                            v48 = v2->mUnk_50[v41];
                            v48->mUnk_0c = v48->mUnk_0e;
                            if (v41 == v1->mUnk_2c->mUnk_00) {
                                v2->mUnk_1c = 0;
                                v2->mUnk_20 = 0x63;
                            }
                        }
                    }
                    v41++;
                } while (v41 < v1->mUnk_2c->mUnk_00 + 1);
                break;
            case 2:
            default:
                break;
        }
    } else {
        if (v3 != 0x63) {
            return;
        }
        v51 = v2->mUnk_50;
        v52 = 0;
        do {
            func_0202b1a0((struct Unk0206dd7c **) v51);
            v52++;
            v51++;
        } while (v52 < 5);
        func_0202ddc4(3, 1);
        v2->mUnk_20 = v2->mUnk_20 + 1;
        v2->mUnk_10 = 1;
    }
}
