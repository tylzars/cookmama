#include "main/code_020296cc.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_0201f1a4.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028818.h"
#include "main/code_02028a64.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_0206e6a4.h"

void func_0202a244(void) {
    s32 v1;

    if (data_020d4ef8 != 0) {
        return;
    }
    if (data_020d4eec <= 1) {
        return;
    }
    for (v1 = 0; v1 < 2; v1++) {
        func_0202f564((s32(*)()) func_02029f20, 0x20)->mUnk_24 = v1;
    }
}

// non-matching: size: 4 bytes smaller (0x320 vs 0x324); 25 words differ (first +0x1c)
void func_02029f20(void) {
    struct Unk0201e150X *v1;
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
    s32 v17;
    s32 v18;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                data_020d4f00 = 0;
                v1->mUnk_28 = func_0202b024(1, &data_020d4fb8, -1, v1->mUnk_24 + 0xa, 1);
                if (v1->mUnk_24 == 0) {
                    func_0202b014(v1->mUnk_28, 0xe, 0x7e, 9);
                } else {
                    func_0202b014(v1->mUnk_28, 0xf2, 0x7e, 9);
                }
                v1->mUnk_28->mUnk_0e = 0;
                v3 = v1->mUnk_28;
                v3->mUnk_0c = v3->mUnk_0e;
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v4 = v1->mUnk_1c;
                if (v4 <= 9) {
                    v5 = v1->mUnk_28;
                    v5->mUnk_0c = v5->mUnk_0c + 0x200;
                    v6 = v1->mUnk_28;
                    v6->mUnk_0e = v6->mUnk_0c;
                    return;
                }
                if (v4 <= 0xb) {
                    v7 = v1->mUnk_28;
                    v7->mUnk_0c = v7->mUnk_0c - 0x100;
                    v8 = v1->mUnk_28;
                    v8->mUnk_0e = v8->mUnk_0c;
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0x1000;
                v9 = v1->mUnk_28;
                v9->mUnk_0c = v9->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v10 = v1->mUnk_1c;
                if (v10 <= 2) {
                    v11 = v1->mUnk_28;
                    v11->mUnk_0c = v11->mUnk_0c + 0x100;
                    v12 = v1->mUnk_28;
                    v12->mUnk_0e = v12->mUnk_0c;
                    return;
                }
                if (v10 <= 9) {
                    v13 = v1->mUnk_28;
                    v13->mUnk_0c = v13->mUnk_0c - 0x200;
                    v14 = v1->mUnk_28;
                    v14->mUnk_0e = v14->mUnk_0c;
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0;
                v15 = v1->mUnk_28;
                v15->mUnk_0c = v15->mUnk_0e;
                if (data_020d4f0c == 0) {
                    data_020d4f0c = 1;
                }
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                break;
            case 3:
                if (func_0202ac30(v1->mUnk_28, data_020d4f00) == 0 && data_020d4f0c != 1 && data_020d4ef8 == 0) {
                    return;
                }
                if (func_0202ac30(v1->mUnk_28, 0) != 0) {
                    if (v1->mUnk_24 == 0) {
                        v16 = data_020d4f08 - 1;
                        data_020d4f08 = v16;
                        if (v16 < 0) {
                            data_020d4f08 = data_020d4eec - 1;
                        }
                    } else {
                        v17 = data_020d4f08 + 1;
                        v18 = data_020d4eec - 1;
                        data_020d4f08 = v17;
                        if (v17 > v18) {
                            data_020d4f08 = 0;
                        }
                    }
                    func_0202ec14(7);
                }
                data_020d4f00 = 1;
                v1->mUnk_20 = 2;
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        data_020d4f00 = 0;
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_28));
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 4 bytes smaller (0x214 vs 0x218); 29 words differ (first +0x54)
void func_02029d08(void) {
    struct Unk020d3328 *v1;
    struct Unk02029d08Y *v2;
    s32 v3;
    struct Unk0202d4f8 *v4;

    v1 = func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 <= 1) {
        if (v3 < -1) {
            return;
        }
        switch (v3) {
            case 0:
                v2->mUnk_58 = func_0202b024(1, &data_020d4fb8, 0x11, -1, 0);
                func_0202b014(v2->mUnk_58, 0x80, 0x6c, 0x28);
                v2->mUnk_5c = func_0202b024(1, data_020d5020, 0x1e, -1, 1);
                func_0202b014(v2->mUnk_5c, 0x80, 0x26, 0x28);
                v2->mUnk_60 = func_0202b024(1, data_020d5020, func_02027ee8(v1->mUnk_10) + 2, -1, 1);
                func_0202b014(v2->mUnk_60, 0x80, 0x26, 0x26);
                v2->mUnk_20 = -1;
                break;
            case -1:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                if (v2->mUnk_1c <= 7) {
                    return;
                }
                v4 = func_0201f4a0(0x33);
                v4->mUnk_18 = ((struct Unk02029d08W *) func_0201955c(func_02027ee8(v1->mUnk_10)))->mUnk_0c;
                func_0201f4ec(0x33, data_020d5088);
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 1;
                break;
            case 1:
                if (data_020d4efc == 3 && data_020d4ef8 == 0 && (v2->mUnk_1c = v2->mUnk_1c + 1) > 0x11) {
                    func_0202dd68(3);
                }
                if (data_020d4efc != 5) {
                    return;
                }
                if (data_020d4ef8 == 0) {
                    v2->mUnk_20 = 0x63;
                }
                break;
        }
    } else {
        if (v3 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_58));
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_5c));
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_60));
        v2->mUnk_10 = 1;
    }
}

void func_02029b50(void) {
    s32 *v7;
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk02029b50Z *v1;

    func_0206e764();
    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            if (data_020d4ef8 == 0) {
                func_0201f4a0(0x25);
                func_0201f4ec(0x25, data_020d5088);
            } else {
                func_0201f4a0(0x26);
                func_0201f4ec(0x26, data_020d5088);
            }
            if (data_020d4ef8 == 1) {
                v3 = 0;
                v4 = 0x28;
                do {
                    v5 = v3 + 1;
                    v1->mUnk_58[v5] = func_0202b024(1, data_020d5020, -1, v5, 0);
                    func_0202b014(v1->mUnk_58[v5], 0x80, 0x58, v4);
                    v3++;
                } while (v3 < 5);
            }
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (data_020d4efc != 5) {
                return;
            }
            if (data_020d4ef8 == 0) {
                v1->mUnk_20 = 0x63;
            }
            break;
        case 0x63:
            func_0202dd68(3);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            v6 = 0;
            *(volatile s32 *) 0x4000018 = v6;
            v7 = (s32 *) v1->mUnk_58;
            do {
                func_0202b1a0((struct Unk0206dd7c **) v7);
                v6++;
                v7++;
            } while (v6 < 6);
            v1->mUnk_10 = 1;
            break;
    }
}

// non-matching: size: 8 bytes smaller (0x3b8 vs 0x3c0); 96 words differ (first +0x14)
void func_02029790(void) {
    struct Unk02029790Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    func_0206e764();
    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 0x63) {
        if (v2 < 0x63) {
            if (v2 > 1) {
                return;
            }
            if (v2 < 0) {
                return;
            }
            switch (v2) {
                case 0:
                    func_0202f564((s32(*)()) func_02030368, 0x10);
                    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
                    *(volatile s32 *) 0x4000018 = 0x1f00000;
                    func_0201f4a0(0x25);
                    func_0201f4ec(0x25, data_020d5088);
                    v3 = 0;
                    v4 = 0;
                    v5 = 0x10;
                    do {
                        v6 = v3 + 1;
                        v1->mUnk_28[v6] = func_0202b024(1, data_020d5020, -1, v6, v4);
                        func_0202b014(v1->mUnk_28[v6], 0x80, 0x58, 0x28);
                        v1->mUnk_28[v3 + 4] = func_0202b024(1, data_020d5020, -1, v3 + 1, v5);
                        func_0202b014(v1->mUnk_28[v3 + 4], 0x80, 0x58, 0x28);
                        v3++;
                    } while (v3 < 3);
                    func_0202ee28();
                    func_0202ee70();
                    func_02030578();
                    func_020304b8();
                    v1->mUnk_20 = v1->mUnk_20 + 1;
                    v1->mUnk_1c = 0;
                    break;
                case 1:
                    if (data_020d4efc == 5 && data_020d4ef8 == 0) {
                        func_0203048c();
                        v1->mUnk_20 = 0x63;
                    } else if (func_0203047c() == 3) {
                        v1->mUnk_20 = 0xc7;
                    }
                    if (func_0202bdcc(v1->mUnk_30) == 2 && v1->mUnk_1c > 0xa) {
                        v1->mUnk_1c = 0;
                        if (data_020d4f0c == 0) {
                            func_0202ec14(0x73);
                        }
                    }
                    if (v1->mUnk_20 == 1) {
                        func_020304b8();
                    }
                    v1->mUnk_1c = v1->mUnk_1c + 1;
                    break;
            }
        } else {
            func_0202dd68(3);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            v7 = 0;
            *(volatile s32 *) 0x4000018 = v7;
            v8 = (s32 *) v1->mUnk_28;
            do {
                func_0202b1a0((struct Unk0206dd7c **) v8);
                v7++;
                v8++;
            } while (v7 < 0x10);
            v1->mUnk_10 = 1;
            func_0202ee28();
            func_0202ef24();
            func_0202edb0(1);
        }
    } else {
        if (v2 <= 0xc7) {
            if (v2 != 0xc7) {
                return;
            }
            func_0202dd48();
            for (v9 = 0; v9 < 3; v9++) {
                v10 = v9 + 1;
                func_0202bda4(v1->mUnk_28[v10]);
                func_0202bfe4(v1->mUnk_28[v10], v10);
                func_0202bea8(v1->mUnk_28[v10], 0);
                v11 = v9 + 4;
                func_0202bda4(v1->mUnk_28[v11]);
                func_0202bfe4(v1->mUnk_28[v11], v9 + 1);
                func_0202bea8(v1->mUnk_28[v11], 0);
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            return;
        }
        if (v2 != 0xc8) {
            return;
        }
        v12 = v1->mUnk_1c;
        v1->mUnk_1c = v12 + 1;
        if (v12 == 0) {
            func_0201f4a0(0x2a);
            func_0201f4ec(0x2a, data_020d5088);
            func_0201f4a0(0x2b);
            func_0201f4ec(0x2b, data_020d5228);
        }
        if (data_020d4efc != 5) {
            return;
        }
        if (data_020d4ef8 == 0) {
            v1->mUnk_20 = 0x63;
        }
    }
}

void func_020296cc(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;

    func_020197fc();
    v1 = 4;
    if (data_020d4ef4 == 0 && data_020d4eec == 0) {
        func_0202f564((s32(*)()) func_02029600, 0x20);
        return;
    }
    if (a0 == data_020d4eec - 1) {
        v2 = data_020d4ef0;
        v3 = v2 % 4;
        if (v3 != 0) {
            v1 = v3;
        }
    }
    v4 = 0;
    if (v1 <= 0) {
        return;
    }
    do {
        func_0202f564((s32(*)()) func_0202907c, 0x20)->mUnk_24 = v4;
        v4++;
    } while (v4 < v1);
}
