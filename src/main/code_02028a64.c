#include "main/code_02028a64.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201e4c8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02023e84.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028818.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

void func_02029600(void) {
    struct Unk02029600Z *v1;
    s32 v2;

    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            func_0201f4a0(0x2d);
            func_0201f4ec(0x2d, data_020d5088);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (data_020d4efc == 4) {
                v1->mUnk_20 = 0x63;
            }
            break;
        case 0x63:
            func_0202dd68(3);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x4000018 = 0;
            v1->mUnk_10 = 1;
            break;
    }
}

// non-matching: size: 12 bytes smaller (0x578 vs 0x584); 80 words differ (first +0x64)
void func_0202907c(void) {
    struct Unk020d3328 *v1;
    struct Unk0202907cY *v2;
    struct Unk0201e4c8 *v3;
    s32 v4;
    s32 v5;
    struct Unk0202907cV *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 (*v10)();
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    s32 v14;

    func_0206e764();
    v1 = func_020197fc();
    v2 = &((struct Unk0202907cU *) func_0202f7e0())->mUnk_ae;
    v3 = func_0202f368();
    v4 = v3->mUnk_20;
    if (v4 <= 0x62) {
        if (v4 < 0x62) {
            if (v4 <= 1) {
                if (v4 < 0) {
                    return;
                }
                switch (v4) {
                    case 0:
                        if (data_020d4ef4 == 0) {
                            v3->mUnk_58 = func_0202b024(1, data_020d5020, 0x1e, -1, 0);
                            v5 = func_02027f38(v3);
                            v3->mUnk_5c = func_0202b024(1, data_020d5020, v5 + 2, -1, 0);
                            if (v2[v5].mUnk_01 == 0) {
                                v3->mUnk_60 = func_0202b024(1, data_020d5020, -1, 0, 0);
                                func_0202beb4(v3->mUnk_60);
                            } else {
                                v6 = func_0201955c(v5);
                                v7 = v2[v5].mUnk_02;
                                v8 = v6->mUnk_08;
                                if ((v7 >= v8 && v6->mUnk_00 == 0) || (v7 >= v8 && v6->mUnk_00 == 1)) {
                                    v3->mUnk_60 = func_0202b024(1, data_020d5020, 0x22, -1, 1);
                                } else if (v7 == 0) {
                                    v3->mUnk_60 = func_0202b024(1, data_020d5020, 0, -1, 1);
                                    func_0202bc4c(v3->mUnk_60, 0);
                                } else {
                                    v9 = v7 * 0x64 / v8;
                                    if (v9 <= 0x21) {
                                        v3->mUnk_60 = func_0202b024(1, data_020d5020, 0x1f, -1, 1);
                                    } else if (v9 <= 0x42) {
                                        v3->mUnk_60 = func_0202b024(1, data_020d5020, 0x20, -1, 1);
                                    } else {
                                        v3->mUnk_60 = func_0202b024(1, data_020d5020, 0x21, -1, 1);
                                    }
                                }
                            }
                        } else {
                            v3->mUnk_58 = func_0202b024(1, data_020d5020, 7, -1, 0);
                            v3->mUnk_5c = func_0202b024(1, data_020d5020, v3->mUnk_24 + 1, -1, 0);
                            v3->mUnk_60 = func_0202b024(1, data_020d5020, 0x1f, -1, 0);
                            func_0202bc4c(v3->mUnk_60, 0);
                        }
                        func_0202beb4(v3->mUnk_58);
                        func_02028fe4(v3, 0);
                        v3->mUnk_20 = v3->mUnk_20 + 1;
                        break;
                    case 1:
                        if (func_0202ac30(v3->mUnk_58, data_020d4f00 | (data_020d4f0c | data_020d4efc)) != 0) {
                            func_0202bda4(v3->mUnk_58);
                            func_0202c03c(v3->mUnk_58, 0);
                            if (data_020d4ef4 == 0) {
                                if (data_020d4f14[v3->mUnk_24 + (data_020d4f08 << 2)] == 0) {
                                    func_0202ec14(4);
                                    v3->mUnk_20 = 0x58;
                                } else {
                                    func_0202ec14(2);
                                    func_020537c4(v1, 0, 0x180);
                                    v1->mUnk_16 = 4;
                                    v1->mUnk_10 = data_020d4f14[v3->mUnk_24 + (data_020d4f08 << 2)];
                                    data_020d4ef8 = 3;
                                    data_020d4f0c = 1;
                                    v3->mUnk_20 = 0xc7;
                                    v3->mUnk_20 = 0x62;
                                }
                            } else {
                                func_0202ec14(2);
                                v10 = (s32(*)())((s32 *) data_020af3d8)[v3->mUnk_24];
                                if (v10 != 0) {
                                    v3->mUnk_80 = v10;
                                    data_020d4f0c = 1;
                                    v3->mUnk_20 = 0xc7;
                                } else {
                                    data_020d4f0c = 1;
                                    v11 = v3->mUnk_24;
                                    if (v11 == 2) {
                                        data_020d4ef8 = 1;
                                    } else if (v11 == 1) {
                                        data_020d4ef8 = 2;
                                    }
                                    v3->mUnk_20 = 0x62;
                                }
                            }
                        }
                        func_0201e4c8(v3);
                        v12 = v3->mUnk_58;
                        func_0202b014(v3->mUnk_5c, v12->mUnk_06, v12->mUnk_08, 0x26);
                        v13 = v3->mUnk_58;
                        func_0202b014(v3->mUnk_60, v13->mUnk_06, v13->mUnk_08, 0x24);
                        if (data_020d4efc == 4) {
                            v3->mUnk_20 = 0x63;
                        }
                        break;
                }
            } else {
                if (v4 != 0x58) {
                    return;
                }
                v14 = v3->mUnk_1c;
                v3->mUnk_1c = v14 + 1;
                if (v14 <= 8) {
                    return;
                }
                func_0202bfe4(v3->mUnk_58, 0);
                v3->mUnk_1c = 0;
            }
        } else if (data_020d4efc == 4) {
            v3->mUnk_20 = 0x63;
        }
    } else {
        if (v4 <= 0x63) {
            if (v4 != 0x63) {
                return;
            }
            func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_58));
            func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_5c));
            func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_60));
            v3->mUnk_10 = 1;
            return;
        }
        if (v4 != 0xc7) {
            return;
        }
        if (v3->mUnk_80 == 0) {
            return;
        }
        data_020d4efc = 6;
        v3->mUnk_1c = v3->mUnk_1c + 1;
        if (v3->mUnk_1c > 0x1e) {
            data_020d4ee8 = v3->mUnk_80;
            v3->mUnk_80 = 0;
        }
    }
}

void func_02028fe4(struct Unk0201e4c8 *a0, s32 a1) {
    s16 v1;

    func_020197fc();
    if (a1 == 0) {
        v1 = a0->mUnk_24 * 0x24 + 0x28;
        func_0202b014(a0->mUnk_58, 0x80, v1, 0x28);
        func_0202b014(a0->mUnk_5c, 0x80, v1, 0x26);
    } else {
        func_0202b014(a0->mUnk_58, 0x80, 0x68, 0x28);
    }
    a0->mUnk_50 = a0->mUnk_58->mUnk_06;
    a0->mUnk_54 = a0->mUnk_58->mUnk_08;
    func_02028dd0(a0, a1);
}

// non-matching: size: 40 bytes smaller (0x1ec vs 0x214); 22 words differ (first +0x6c)
void func_02028dd0(struct Unk0201e4c8 *a0, s32 a1) {
    struct Unk021139dc *v1;
    struct Unk021139dc *v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    a0->mUnk_30 = (u16) ((u32) ((v1->mUnk_00 >> 0x10) * 3) >> 0x10);
    a0->mUnk_30 = 0;
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    a0->mUnk_2c = (u16) (v2->mUnk_00 >> 0x10 >> 0xf);
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    a0->mUnk_40 = (u16) (v3->mUnk_00 >> 0x10 >> 0xf);
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    a0->mUnk_3c = (u16) (v4->mUnk_00 >> 0x10 >> 0xf);
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    if ((u16) (v5->mUnk_00 >> 0x10 >> 0xf) != 0) {
        a0->mUnk_40 = -1;
    } else {
        a0->mUnk_30 = -1;
    }
    a0->mUnk_4c = 2;
    if (a1 == 0) {
        if (a0->mUnk_28 == 0) {
            a0->mUnk_4c = 1;
            if (a0->mUnk_30 != -1) {
                a0->mUnk_30 = -1;
                v6 = func_0206eab8();
                v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                a0->mUnk_40 = (u16) (v6->mUnk_00 >> 0x10 >> 0xf);
            }
        }
    } else {
        a0->mUnk_40 = -1;
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        a0->mUnk_30 = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 3) >> 0x10);
    }
    a0->mUnk_38 = 0;
    a0->mUnk_34 = a0->mUnk_38;
    a0->mUnk_48 = 0;
    a0->mUnk_44 = a0->mUnk_48;
    a0->mUnk_58->mUnk_0c = 0x1000;
    a0->mUnk_58->mUnk_0e = 0x1000;
}

// non-matching: pool, regs, order: 197 words differ (first +0x10)
void func_02028a64(void) {
    struct Unk02023e84Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    s32 v16;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                v1->mUnk_50 = func_0202b024(4, data_020d50f0, 1, -1, 1);
                func_0202b014(v1->mUnk_50, 0x80, 0x60, 2);
                v1->mUnk_50->mUnk_0e = 0;
                v3 = v1->mUnk_50;
                v3->mUnk_0c = v3->mUnk_0e;
                v1->mUnk_20 = -1;
                break;
            case -1:
                if (data_020d4efc != 0) {
                    return;
                }
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 1;
                v1->mUnk_2c = data_020d4efc;
                v1->mUnk_24 = data_020d4f04;
                v1->mUnk_28 = data_020d4f10;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v4 = v1->mUnk_1c;
                if (v4 <= 9) {
                    v5 = v1->mUnk_50;
                    v5->mUnk_0c = v5->mUnk_0c + 0x200;
                    v6 = v1->mUnk_50;
                    v6->mUnk_0e = v6->mUnk_0c;
                    if (v1->mUnk_1c != 6) {
                        return;
                    }
                    func_02028818();
                    return;
                }
                if (v4 <= 0xb) {
                    v7 = v1->mUnk_50;
                    v7->mUnk_0c = v7->mUnk_0c - 0x100;
                    v8 = v1->mUnk_50;
                    v8->mUnk_0e = v8->mUnk_0c;
                    return;
                }
                v1->mUnk_50->mUnk_0e = 0x1000;
                v9 = v1->mUnk_50;
                v9->mUnk_0c = v9->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v10 = v1->mUnk_1c;
                if (v10 <= 2) {
                    v11 = v1->mUnk_50;
                    v11->mUnk_0c = v11->mUnk_0c + 0x100;
                    v12 = v1->mUnk_50;
                    v12->mUnk_0e = v12->mUnk_0c;
                    return;
                }
                if (v10 <= 9) {
                    v13 = v1->mUnk_50;
                    v13->mUnk_0c = v13->mUnk_0c - 0x200;
                    v14 = v1->mUnk_50;
                    v14->mUnk_0e = v14->mUnk_0c;
                    if (v1->mUnk_1c != 4) {
                        return;
                    }
                    func_0202dd68(4);
                    return;
                }
                v1->mUnk_50->mUnk_0e = 0;
                v15 = v1->mUnk_50;
                v15->mUnk_0c = v15->mUnk_0e;
                v1->mUnk_1c = 0;
                if (v1->mUnk_2c == 3) {
                    v1->mUnk_20 = -1;
                } else {
                    v1->mUnk_20 = 1;
                }
                break;
            case 3:
                v16 = data_020d4efc;
                if (v1->mUnk_2c == v16 && v1->mUnk_24 == data_020d4f04 && v1->mUnk_28 == data_020d4f10) {
                    return;
                }
                if (v16 == 0) {
                    v1->mUnk_2c = v16;
                    v1->mUnk_24 = 0;
                    v1->mUnk_28 = data_020d4f10;
                    v1->mUnk_20 = 2;
                    return;
                }
                if (v16 == 2) {
                    if (v1->mUnk_24 == data_020d4f04) {
                        return;
                    }
                    v1->mUnk_2c = v16;
                    v1->mUnk_24 = data_020d4f04;
                    v1->mUnk_28 = data_020d4f10;
                    v1->mUnk_20 = 2;
                    return;
                }
                if (v16 != 3) {
                    return;
                }
                v1->mUnk_2c = v16;
                v1->mUnk_24 = 0;
                v1->mUnk_28 = data_020d4f10;
                v1->mUnk_20 = 2;
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_50));
        v1->mUnk_10 = 1;
    }
}
