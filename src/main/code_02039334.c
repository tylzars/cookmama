#include "main/code_02039334.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02039ef0(void) {
    struct Unk020226d0 *v1;
    struct Unk02039ef0Y *v2;
    struct Unk020226d0 b4;

    v1 = &b4;
    v2 = func_0202f368();
    v1->mUnk_00 = data_02082324.mUnk_00;
    func_020379c8((struct Unk020379c8 *) v1, 0x18, data_0210cc2e[v2->mUnk_3a] + 0xc);
    func_0202e0b8(&b4, &data_0210ce48);
    func_0202e404(1, 1, 0, 5, b4.mUnk_00.mUnk_14);
    func_0202e38c(3);
}

void func_02039e84(void) {
    struct Unk02039e84Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    data_0210cc24 = &data_020b6648[(s16) data_0210cc20->mUnk_04[v1->mUnk_30]];
    func_02039cfc();
    func_02039ad4();
    v1->mUnk_00 = (s32(*)()) func_02039d00;
}

// non-matching: size, frame: 4 bytes smaller (0x180 vs 0x184); 53 words differ (first +0x4)
void func_02039d00(void) {
    struct Unk02039d00Z *v1;
    struct Unk020b6648 **v2;
    s32 v3;
    struct Unk0210bc6c **v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk020b6648 *v8;
    struct Unk0210bc6c *v9;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    v2 = &data_0210cc24;
    v3 = 0;
    if ((*v2)->mUnk_00 > 0) {
        v4 = data_0210cc3c;
        v5 = 0;
        v6 = 0;
        do {
            v7 = v3 + 2;
            v8 = *v2;
            v4[v7] = func_0202b024(1, &data_0210cca8, -1, v5, 8);
            func_0202bfe4(v4[v7], v8->mUnk_04[v3]);
            v9 = v4[v1->mUnk_34];
            func_0202b014(v4[v7], (s16) (v9->mUnk_06 + (*v2)->mUnk_2c[v3].mUnk_00),
                          (s16) (v9->mUnk_08 + (*v2)->mUnk_2c[v3].mUnk_02), 1);
            v3++;
            v4[v7]->mUnk_1a = v6;
        } while (v3 < (*v2)->mUnk_00);
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
        reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
    }
    func_02038e60(data_0210cc24->mUnk_04[0]);
    v1->mUnk_2c = 0;
    v1->mUnk_00 = (s32(*)()) func_02039550;
}

s32 func_02039cfc(s32 a0) {
    return a0;
}

// non-matching: size, frame: 4 bytes larger (0x22c vs 0x228); 67 words differ (first +0x4)
void func_02039ad4(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    struct Unk020b6438 *v3;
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

    v1 = func_0202f368();
    v2 = v1->mUnk_30;
    v3 = data_0210cc20;
    v4 = 0;
    v5 = v3->mUnk_0c[v2];
    v6 = v5 == 1 ? 0 : v3->mUnk_10;
    if (v5 > 0) {
        v7 = 0x80 - v6;
        v8 = 0x5a;
        v9 = 1;
        v10 = 0;
        v11 = 0;
        v12 = 0;
        v13 = 2;
        do {
            if (data_0210cc28 != 0xe) {
                v14 = v4 + 0xc;
                ((s32 *) data_0210cc3c)[v14] = (s32) func_0202b024(3, &data_0210ce48, v3->mUnk_08[v2] + 1, -1, v11);
                func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210cc3c)[v14], (s16) (v7 + (v10 << 1)), v8, v9);
                func_0202bd2c((struct Unk0202bd2cY *) ((s32 *) data_0210cc3c)[v14]);
            }
            ((s32 *) data_0210cc3c)[v4] =
                (s32) func_0202b024(3, &data_0210ce48, data_0210cc20->mUnk_08[v1->mUnk_30], -1, v12);
            func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210cc3c)[v4], (s16) (v7 + (v10 << 1)), v8, v13);
            v4++;
            v10 += v6;
            v3 = data_0210cc20;
            v2 = v1->mUnk_30;
        } while (v4 < v3->mUnk_0c[v2]);
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
        reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
        return;
    }
    for (v15 = 0; v15 < 0xa; v15++) {
        v16 = v15 + 0xe;
        ((s32 *) data_0210cc3c)[v16] = (s32) func_0202b024(3, &data_0210ce48, v15 + 6, -1, 0);
        func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210cc3c)[v16], 0x80, 0x5a, 2);
    }
}

// non-matching: size: 84 bytes larger (0x5d8 vs 0x584); 109 words differ (first +0x1c4)
void func_02039550(void) {
    struct Unk02039550Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk020b6648 *v13;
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
    s32 v27;
    struct Unk020b6648 *v28;
    s32 v29;
    s32 v30;
    struct Unk0202f35c *v31;
    struct Unk020b6648 *v32;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = v1->mUnk_28 % data_0210cc24->mUnk_00 + 2;
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    v6 = v1->mUnk_24;
    if ((v6 & 0x80) == 0 && v2->mUnk_04 == 1) {
        v7 = v2->mUnk_02;
        if (data_0210cc34.mUnk_02 <= v7 && v7 <= data_0210cc34.mUnk_06) {
            v8 = v2->mUnk_00;
            if (data_0210cc34.mUnk_00 <= v8 && v8 <= data_0210cc34.mUnk_04) {
                v1->mUnk_24 = v6 | 0x80;
                v1->mUnk_36 = v3->mUnk_00;
                v1->mUnk_38 = v3->mUnk_02;
            }
        }
    }
    v9 = v2->mUnk_04;
    if (v9 != 1) {
        v10 = v1->mUnk_24;
        if ((v10 & 0x80) != 0) {
            v1->mUnk_24 = v10 & 0xff7f;
        }
        v11 = v1->mUnk_24;
        if ((v11 & 4) != 0) {
            v1->mUnk_24 = v11 & 0xfffb;
        }
        v12 = v1->mUnk_24;
        if ((v12 & 8) != 0) {
            v1->mUnk_24 = v12 & 0xfff7;
        }
    } else {
        v13 = data_0210cc24;
        v14 = v13->mUnk_04[v1->mUnk_28 % v13->mUnk_00];
        if (v14 == 0) {
            if (v9 == 1) {
                v24 = v2->mUnk_00;
                if (data_0210cc34.mUnk_00 <= v24 && v24 <= data_0210cc34.mUnk_04) {
                    if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                        v1->mUnk_24 = v1->mUnk_24 | 4;
                    }
                    if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                        v1->mUnk_24 = v1->mUnk_24 | 8;
                    }
                } else {
                    v25 = v1->mUnk_24;
                    if ((v25 & 4) != 0) {
                        v1->mUnk_24 = v25 & 0xfffb;
                    }
                    v26 = v1->mUnk_24;
                    if ((v26 & 8) != 0) {
                        v1->mUnk_24 = v26 & 0xfff7;
                    }
                }
            } else {
                v25 = v1->mUnk_24;
                if ((v25 & 4) != 0) {
                    v1->mUnk_24 = v25 & 0xfffb;
                }
                v26 = v1->mUnk_24;
                if ((v26 & 8) != 0) {
                    v1->mUnk_24 = v26 & 0xfff7;
                }
            }
        } else if (v14 != 1 && v14 != 4) {
            if (v9 == 1) {
                v18 = v2->mUnk_00;
                if (data_0210cc34.mUnk_00 <= v18 && v18 <= data_0210cc34.mUnk_04) {
                    v19 = v1->mUnk_36;
                    if (v18 == v19 && v2->mUnk_02 == v1->mUnk_38) {
                        v4 = 1;
                    } else {
                        v14 = v14 == 2 ? 0 : 3;
                        v20 = FX_Atan2Idx(v18 - v19 << 0x10 >> 0x10, v2->mUnk_02 - v1->mUnk_38 << 0x10 >> 0x10);
                        if ((v14 - 1) * 0xffff / 8 <= v20 && v20 <= (v14 + 1) * 0xffff / 8) {
                            v4 = 1;
                        } else {
                            v21 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00] == 2 ? 4 : 7;
                            if ((v21 - 1) * 0xffff / 8 <= v20) {
                                if (v20 <= (v21 + 1) * 0xffff / 8) {
                                    v4 = 1;
                                }
                            }
                        }
                    }
                    v1->mUnk_36 = v2->mUnk_00;
                    v1->mUnk_38 = v2->mUnk_02;
                }
            }
            if (v4 == 0) {
                v22 = v1->mUnk_24;
                if ((v22 & 4) != 0) {
                    v1->mUnk_24 = v22 & 0xfffb;
                }
                v23 = v1->mUnk_24;
                if ((v23 & 8) != 0) {
                    v1->mUnk_24 = v23 & 0xfff7;
                }
            } else {
                if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                    v1->mUnk_24 = v1->mUnk_24 | 4;
                }
                if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                    v1->mUnk_24 = v1->mUnk_24 | 8;
                }
            }
        } else if (v9 == 1) {
            v15 = v2->mUnk_02;
            if (data_0210cc34.mUnk_02 <= v15 && v15 <= data_0210cc34.mUnk_06) {
                if (v2->mUnk_00 < data_0210cc34.mUnk_00 + 0xa) {
                    v1->mUnk_24 = v1->mUnk_24 | 4;
                }
                if (v2->mUnk_00 > data_0210cc34.mUnk_04 - 0xa) {
                    v1->mUnk_24 = v1->mUnk_24 | 8;
                }
            } else {
                v16 = v1->mUnk_24;
                if ((v16 & 4) != 0) {
                    v1->mUnk_24 = v16 & 0xfffb;
                }
                v17 = v1->mUnk_24;
                if ((v17 & 8) != 0) {
                    v1->mUnk_24 = v17 & 0xfff7;
                }
            }
        } else {
            v16 = v1->mUnk_24;
            if ((v16 & 4) != 0) {
                v1->mUnk_24 = v16 & 0xfffb;
            }
            v17 = v1->mUnk_24;
            if ((v17 & 8) != 0) {
                v1->mUnk_24 = v17 & 0xfff7;
            }
        }
    }
    v27 = v1->mUnk_24;
    if ((v27 & 4) == 0) {
        return;
    }
    if ((v27 & 8) == 0) {
        return;
    }
    func_0202ec14(data_0210cc20->mUnk_14);
    data_0210cc3c[v5]->mUnk_1a = 0x1f;
    v28 = data_0210cc24;
    v29 = v1->mUnk_28 % v28->mUnk_00;
    v29 = v28->mUnk_04[v29] != 4 ? v28->mUnk_04[v29] + 5 : 6;
    func_0202bfe4(data_0210cc3c[v5], v29);
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
    v1->mUnk_24 = v1->mUnk_24 & 0xfff7;
    v1->mUnk_24 = v1->mUnk_24 & 0xff7f;
    v1->mUnk_2c = 0;
    v30 = v1->mUnk_28;
    if (v30 % data_0210cc24->mUnk_00 == 0) {
        v1->mUnk_00 = (s32(*)()) func_02039334;
        return;
    }
    if (data_0210cc28 != 0xe) {
        v31 = func_0202f564((s32(*)()) func_02039430, 0x15);
        v31->mUnk_1c = &v1->mUnk_28;
        v31->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_28;
        v31->mUnk_24 = 0;
    } else {
        func_0202bfe4(data_0210cc3c[v30 + 0xd], v30 - 1);
    }
    v32 = data_0210cc24;
    func_02038e60(v32->mUnk_04[v1->mUnk_28 % v32->mUnk_00]);
}

// non-matching: regs, order: 20 words differ (first +0x1c)
void func_02039430(void) {
    struct Unk02039430Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    struct Unk020b6648 *v8;
    s32 v9;
    struct Unk0210bc6c *v10;

    v1 = func_0202f368();
    v2 = data_0210cc24->mUnk_00;
    v3 = (v1->mUnk_20 - 1) % v2 + 2;
    if (*v1->mUnk_1c % v2 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    v4 = v1->mUnk_24;
    if (v4 < 0x14) {
        v1->mUnk_24 = v4 + 1;
        if (v1->mUnk_24 != 0x14) {
            return;
        }
        v5 = data_0210cc3c[v3];
        v6 = v5->mUnk_06;
        v7 = v5->mUnk_08;
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v3]));
        v8 = data_0210cc24;
        data_0210cc3c[v3] = func_0202b024(3, &data_0210ce48, 0, -1, 0);
        v9 = v8->mUnk_04[(v1->mUnk_20 - 1) % v8->mUnk_00];
        v10 = data_0210cc3c[v3];
        if (v9 == 4) {
            v9 = 1;
        }
        func_0202c03c(v10, v9);
        func_0202b014(data_0210cc3c[v3], v6, v7, 1);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_02039334(void) {
    s32 v2;
    struct Unk02039284Z *v1;
    s32 v4;
    s32 v6;
    s32 v3;
    s32 v5;

    v1 = func_0202f368();
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
        v2 = data_0210cc24->mUnk_00;
        v3 = (v1->mUnk_28 - 1) / v2;
        v4 = 0;
        if (v2 - 1 > 0) {
            do {
                v5 = v4 + 2;
                if (data_0210cc3c[v5]) {
                    func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v5]));
                }
                v4++;
            } while (v4 < data_0210cc24->mUnk_00 - 1);
        }
        func_0202bfe4(data_0210cc3c[v3], v1->mUnk_30);
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v3 + 0xc]));
    } else {
        v6 = v1->mUnk_28;
        func_0202bfe4(data_0210cc3c[v6 + 0xd], v6 - 1);
    }
    v1->mUnk_2c = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02039284;
}
