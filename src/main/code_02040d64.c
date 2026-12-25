#include "main/code_02040d64.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203fac4.h"
#include "main/code_0204028c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 12 bytes smaller (0x1f8 vs 0x204); 50 words differ (first +0x0)
void func_020416dc(void) {
    s32 v24;
    s32 v23;
    u16 v22;
    s32 v21;
    struct Unk020416dcZ *v20;
    s32 v19;
    u16 v18;
    s32 v17;
    struct Unk020416dcY *v16;
    u16 v15;
    s32 v14;
    s32 v13;
    struct Unk020416dcZ *v12;
    s32 v11;
    u16 v10;
    s32 v9;
    s32 v8;
    struct Unk020416dcY *v7;
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk020416dcX *v1;

    v1 = func_0202f368();
    v2 = v1->mUnk_2a;
    if (v1->mUnk_48 > 0) {
        v1->mUnk_46 = 0;
    } else {
        v1->mUnk_46 = 1;
    }
    v3 = v1->mUnk_48;
    v4 = v2 + 6 << 0x10;
    if (v3 < 0) {
        v5 = -v3;
    } else {
        v5 = v3;
    }
    v6 = v4 >> 0x10;
    if (v5 > 0) {
        if (v3 < 0) {
            v3 = -v3;
        }
        if (v1->mUnk_46 == 0) {
            v7 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_28;
            v8 = v7->mUnk_10;
            v9 = v8 - (v3 + 1) * 0x64;
            if (v9 >= 0) {
                v10 = v9;
            } else {
                v10 = 0xffff - v8;
            }
            v7->mUnk_10 = v10;
            v11 = v1->mUnk_48;
            if (v11 < 0) {
                v11 = -v11;
            }
            v5 = (v11 + 1) * 0xc8 << 0x10;
            v12 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_00[v6];
            v13 = v5 >> 0x10;
            if (v12->mUnk_06 == 0xbe && v12->mUnk_08 == 0x87) {
                v5 = v12->mUnk_10;
                v14 = v5 - v13;
                if (v14 >= 0) {
                    v15 = v14;
                } else {
                    v15 = 0xffff - v5;
                }
                v12->mUnk_10 = v15;
            }
        } else {
            v16 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_28;
            v17 = v16->mUnk_10 + (v3 + 1) * 0x64;
            if (v17 <= 0xffff) {
                v18 = v17;
            } else {
                v18 = v17 + 0xffff0001;
            }
            v16->mUnk_10 = v18;
            v19 = v1->mUnk_48;
            if (v19 < 0) {
                v19 = -v19;
            }
            v5 = (v19 + 1) * 0xc8 << 0x10;
            v20 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_00[v6];
            v21 = v5 >> 0x10;
            if (v20->mUnk_06 == 0xbe && v20->mUnk_08 == 0x87) {
                v5 = v21 + v20->mUnk_10;
                if (v5 <= 0xffff) {
                    v22 = v5;
                } else {
                    v22 = v5 + 0xffff0001;
                }
                v20->mUnk_10 = v22;
            }
        }
    }
    v1->mUnk_4c = v1->mUnk_4c + 1;
    if (v1->mUnk_4c < 0x32) {
        return;
    }
    v23 = v1->mUnk_48;
    if (v23 != 0) {
        if (v23 > 0) {
            v5 = -1;
        }
        v24 = v1->mUnk_48;
        if (v23 <= 0) {
            v5 = 1;
        }
        v1->mUnk_48 = v24 + v5;
    }
    v1->mUnk_4c = 0;
}

void func_02041654(void) {
    struct Unk020327f8Z *v1;
    struct Unk02041654Y *v2;
    struct Unk02041654Y *v3;
    struct Unk02041654Y *v4;

    v1 = func_0202f368();
    v2 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mUnk_1c + 0xb];
    v2->mUnk_0c = v2->mUnk_0c + 0xc8;
    v3 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mUnk_1c + 0xb];
    v3->mUnk_0e = v3->mUnk_0e + 0xc8;
    v4 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mUnk_1c + 0xb];
    if (v4->mUnk_0c < 0x1000) {
        return;
    }
    v4->mUnk_0c = 0x1000;
    ((struct Unk02041654Y **) data_0210e3a8)[v1->mUnk_1c + 0xb]->mUnk_0e = 0x1000;
    v1->mUnk_10 = 1;
}

void func_02041620(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02041548(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0210e05c = &v2->mUnk_30;
    if (v2->mUnk_16 != 4) {
        v3 = v2->mUnk_14;
        if (v3 >= 2) {
            v3 = 1;
        }
        data_0210e058 = v3;
    } else {
        data_0210e058 = 0;
    }
    func_02041454();
    func_02041398();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df2c();
    func_020380f0(0);
    func_0202f564((s32(*)()) func_02041190, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204150c;
    func_0202c1a0(1);
}

void func_0204150c(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x20; v1++) {
        ((s32 *) data_0210e0b4)[v1] = 0;
    }
    func_02041364();
}

s32 func_02041454(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02041454Z *) ((u8 *) b4) = *(struct Unk02041454Z *) ((u8 *) data_02082958);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    *(volatile s32 *) 0x4000018 = 0x28;
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b7fd4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0xd4 vs 0xbc); 26 words differ (first +0x0)
void func_02041398(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];
    u8 b200[40];

    v1 = &b0;
    for (v2 = 0xf; v2 != 0; v2--) {
        v1->mUnk_00 = data_020829f4.mUnk_00;
    }
    func_020379c8((struct Unk020379c8 *) b40, 0x18, data_0210e058 + 0xa);
    func_0202e0b8(&b0, &data_0210e134);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210e19c);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210e204);
    func_0202e0b8((struct Unk020226d0 *) b120, &data_0210e26c);
    func_0202e0b8((struct Unk020226d0 *) b160, (struct Unk020d34c4 *) data_0210e2d4);
    func_0202e0b8((struct Unk020226d0 *) b200, (struct Unk020d34c4 *) data_0210e33c);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02041364(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210e134;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 4 bytes smaller (0x1d0 vs 0x1d4); 29 words differ (first +0x98)
void func_02041190(void) {
    struct Unk02041190Z *v1;
    u16 v2;
    struct Unk021139dc *v3;
    u16 v4;
    s16 v5;
    u16 v6;
    struct Unk021139dc *v7;
    u16 v8;
    s32 v9;
    s32 v10;
    struct Unk021139dc *v11;
    s32 v12;
    s32 v13;
    s32 v14;

    v1 = func_0202f368();
    func_020197fc();
    data_0210e05c->mUnk_01 = 3;
    v1->mUnk_38 = 3;
    if (data_0210e058 == 0) {
        v2 = 0xa - v1->mUnk_38;
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        if (v2 == 0) {
            v4 = v3->mUnk_00 >> 0x10;
        } else {
            v4 = (u32) ((v3->mUnk_00 >> 0x10) * v2) >> 0x10;
        }
        v5 = v1->mUnk_38 + v4;
    } else {
        v6 = 5 - v1->mUnk_38;
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        if (v6 == 0) {
            v8 = v7->mUnk_00 >> 0x10;
        } else {
            v8 = (u32) ((v7->mUnk_00 >> 0x10) * v6) >> 0x10;
        }
        v5 = v1->mUnk_38 + v8;
    }
    do {
        v9 = 0;
        v10 = 0;
        do {
            if (v10 >= v1->mUnk_38) {
                v1->mUnk_2a[v10] = 0;
            } else {
                v11 = func_0206eab8();
                v11->mUnk_00 = v11->mUnk_04 * v11->mUnk_00 + v11->mUnk_08;
                v1->mUnk_2a[v10] = (u16) (v11->mUnk_00 >> 0x10 >> 0xd) + 1;
            }
            v12 = (s16) v1->mUnk_2a[v10];
            v10++;
            v9 += v12;
        } while (v10 < 5);
    } while (v9 != v5);
    v13 = 0;
    do {
        v14 = v13 << 1;
        v13++;
        *(u16 *) ((u8 *) data_0210e060 + v14) = 0;
    } while (v13 < 0xa);
    func_02041094();
    func_02040d64();
    func_02037fd8(data_0210e33c);
    v1->mUnk_00 = (s32(*)()) func_020410b4;
}

// non-matching: size, frame: 12 bytes larger (0xe8 vs 0xdc); 33 words differ (first +0x0)
void func_020410b4(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u8 b0[24];

    v1 = (s32) func_0202f368();
    v2 = (s32) b0;
    *(struct Unk020410b4Z *) ((u8 *) v2) = *(struct Unk020410b4Z *) ((u8 *) data_02082930);
    *(s32 *) ((u8 *) v2) = *(s32 *) ((u8 *) data_02082930);
    func_020537c4((void *) ((s32) data_0210e074), 0x20, 0x20);
    func_020537ac((u8 *) ((s32) data_0210e074), (u8 *) (*(s32 *) ((u8 *) b0 + (func_0202f6d0() << 2))));
    if (func_0201e140() != 0) {
        return;
    }
    func_0202ec14(0x26);
    func_0202db24((char *) ((s32) data_0210e074), *(s16 *) ((u8 *) v1 + 0x2a));
    func_02037f5c((u8 *) ((s32) data_0210e074));
    v3 = (s32) func_0202f564((s32(*)())((s32) func_02040c0c), 0x15);
    *(s32 *) ((u8 *) v3 + 0x1c) = v1 + 0x24;
    v4 = 0;
    *(u16 *) ((u8 *) v3 + 0x20) = v4;
    *(u16 *) ((u8 *) v3 + 0x2c) = *(s16 *) ((u8 *) v1 + 0x38);
    do {
        v5 = *(s16 *) ((u8 *) v1 + (v4 << 1) + 0x2a);
        v6 = v3 + (v4 << 1);
        v4++;
        *(u16 *) ((u8 *) v6 + 0x22) = v5;
    } while (v4 < 5);
    *(s32 *) ((u8 *) v1) = (s32) func_020408f4;
}

s32 func_02041094(void) {
    func_0202f368();
    return func_02019b4c(data_0210e33c);
}

// non-matching: regs, order: 76 words differ (first +0xf4)
void func_02040d64(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;

    v1 = func_0202b024(1, &data_0210e134, 2, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_48 = v1;
    func_0202b014(v1, 0x59, 0x47, 0x1f);
    v2 = func_0202b024(1, &data_0210e134, 5, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_7c = v2;
    func_0202b014(v2, 0x59, 0x47, 0x1e);
    v3 = func_0202b024(1, &data_0210e134, -1, 8, 0x10);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_4c = v3;
    func_0202b014(v3, 0x4c, 0x77, 2);
    v4 = func_0202b024(1, &data_0210e134, -1, 8, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_50 = v4;
    func_0202b014(v4, 0x66, 0x77, 2);
    v5 = func_0202b024(1, &data_0210e134, -1, 0xb, 0x10);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_54 = v5;
    func_0202b014(v5, 0x38, 0x63, 0x20);
    v6 = func_0202b024(1, &data_0210e134, -1, 0xb, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_58 = v6;
    func_0202b014(v6, 0x7a, 0x63, 0x20);
    v7 = 0;
    v8 = data_020b7b40[data_0210e058];
    if (v8 > 0) {
        do {
            v9 = v7 + 1;
            v10 = data_0210e058;
            (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v9] = func_0202b024(1, &data_0210e19c, 0, -1, 0);
            if (v10 == 0) {
                v11 = v7 % 5;
                func_0202b014((*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v9],
                              (s16) ((v7 / 5 << 4) + 0xe1 - (v11 << 1)), (s16) (0x84 - (v11 << 4)), 1);
            } else {
                v12 = v7 % 5;
                func_0202b014((*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v9], (s16) (0xeb - (v12 << 1)),
                              (s16) (0x84 - (v12 << 4)), 1);
            }
            v7++;
            v8 = data_020b7b40[data_0210e058];
        } while (v7 < v8);
    }
    func_02037748(data_0210e0b4, v8, 1, 5);
    v13 = func_0202b024(1, &data_0210e204, 0x12, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_68 = v13;
    func_0202b014(v13, 0xc8, 1, 5);
    v14 = func_0202b024(1, &data_0210e204, 0x13, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_6c = v14;
    func_0202b014(v14, 0x14, 0xaa, 5);
    v15 = func_0202b024(1, &data_0210e26c, 0, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_70 = v15;
    func_0202b014(v15, 0xe6, 0x63, 0x28);
}
