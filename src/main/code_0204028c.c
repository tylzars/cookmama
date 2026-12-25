#include "main/code_0204028c.h"
#include "code_02003d08.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203fac4.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 8 bytes larger (0x160 vs 0x158); 50 words differ (first +0x8)
void func_02040c0c(void) {
    s32 v1;
    void *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    u8 b0[20];
    u8 b20[100];

    v1 = (s32) b20;
    v2 = func_0202f368();
    for (v3 = 6; v3 != 0; v3--) {
        *(struct Unk02040c0cZ *) ((u8 *) v1) = *(struct Unk02040c0cZ *) ((u8 *) data_02082990);
    }
    v4 = (s32) b0;
    v5 = *(s32 *) ((u8 *) data_02082990);
    *(struct Unk02040c0cZ *) ((u8 *) v4) = *(struct Unk02040c0cZ *) ((u8 *) data_02082944);
    v6 = *(s32 *) ((u8 *) data_02082944);
    *(s32 *) ((u8 *) v1) = v5;
    *(s32 *) ((u8 *) v4) = v6;
    func_020537c4((void *) ((s32) data_0210e094), 0x20, 0x20);
    v7 = 1;
    *(u16 *) ((u8 *) v2 + 0x20) = *(s16 *) ((u8 *) v2 + 0x20) + 1;
    v8 = *(s16 *) ((u8 *) v2 + 0x2c);
    if (v8 > 1) {
        v9 = *(s16 *) ((u8 *) v2 + 0x20);
        v10 = 0x64;
        do {
            if (v10 == v9) {
                func_020537ac((u8 *) ((s32) data_0210e094),
                              (u8 *) (*(s32 *) ((u8 *) b20 + func_0202f6d0() * 0x14 + (v7 - 1 << 2))));
                func_0202db24((char *) ((s32) data_0210e094), *(s16 *) ((u8 *) v2 + (v7 << 1) + 0x22));
                func_02037cf4((u8 *) ((s32) data_0210e094));
                return;
            }
            v7++;
            v10 += 0x64;
        } while (v7 < v8);
    }
    if (*(s16 *) ((u8 *) v2 + 0x20) == v8 * 0x64) {
        func_02037cf4((u8 *) (*(s32 *) ((u8 *) b0 + (func_0202f6d0() << 2))));
    }
    if (*(s16 *) ((u8 *) v2 + 0x20) != (*(s16 *) ((u8 *) v2 + 0x2c) + 1) * 0x64) {
        return;
    }
    func_02037f40();
    func_0206dd6c(0x14, 0x96);
    v11 = *(s32 *) ((u8 *) v2 + 0x1c);
    *(s32 *) ((u8 *) v11) |= 8;
    *(s32 *) ((u8 *) v2 + 0x10) = 1;
}

void func_020408f4(void) {
    struct Unk020408f4Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    s32 v11;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v1->mUnk_24;
    if ((v3 & 8) == 0) {
        return;
    }
    if ((v3 & 1) == 0) {
        for (v4 = 0; v4 < data_020b7b40[data_0210e058]; v4++) {
            v5 = v4 + 1;
            if (func_0202ac30((*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v5], 0) != 0) {
                func_0202ec14(0xb);
                v1->mUnk_36 = v4;
                v1->mUnk_24 = v1->mUnk_24 | 1;
                (*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v5]->mUnk_0a = 0;
                return;
            }
        }
    } else {
        v6 = v1->mUnk_36 + 1;
        if (v2->mUnk_04 != 1) {
            v1->mUnk_24 = v3 & 0xfffe;
            v7 = (*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v6];
            if (func_0204017c(v7->mUnk_06, v7->mUnk_08) == 0) {
                v8 = v1->mUnk_36;
                v9 = v8 % 5;
                func_0202b014((*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v8 + 1],
                              (s16) ((v8 / 5 << 4) + 0xe1 - (v9 << 1)), (s16) (0x84 - (v9 << 4)), 1);
                ((u16 *) data_0210e060)[v1->mUnk_36] = 0;
                return;
            }
            ((u16 *) data_0210e060)[v1->mUnk_36] = 1;
            (*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v1->mUnk_36 + 1]->mUnk_0a = 5;
            func_02037748(data_0210e0b4, data_020b7b40[data_0210e058], 1, 5);
            func_0202ec14(0x29);
            return;
        }
        (*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v6]->mUnk_06 = v2->mUnk_00;
        (*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v6]->mUnk_08 = v2->mUnk_02;
    }
    if (func_0203781c((*(struct Unk020408f4V *) data_0210e0b4).mUnk_6c, 0xc, 0xc) == 0) {
        return;
    }
    func_0202c03c((*(struct Unk020408f4V *) data_0210e0b4).mUnk_6c, 0x14);
    v1->mUnk_24 = v1->mUnk_24 | 4;
    func_0206dc78(2);
    func_0202ebc4(0x26);
    func_0202ec14(0x38);
    func_0202ec14(0x28);
    if (data_0210e058 == 0) {
        v1->mUnk_00 = (s32(*)()) func_02040810;
        v10 = func_0202b024(1, &data_0210e204, -1, 0, 0);
        (*(struct Unk020408f4V *) data_0210e0b4).mUnk_5c = v10;
        func_0202b014(v10, 0x77, 0x14, 1);
    } else {
        (*(struct Unk020408f4V *) data_0210e0b4).mUnk_68->mUnk_0a = 3;
        v1->mUnk_00 = (s32(*)()) func_0204072c;
    }
    v11 = 0;
    v1->mUnk_28 = v11;
    do {
        if (v11 < 2) {
            func_0202bfe4((*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v11 + 0x13], 8);
        } else {
            func_0202bfe4((*(struct Unk020408f4V *) data_0210e0b4).mUnk_00[v11 + 0x13], 0xb);
        }
        v11++;
    } while (v11 < 4);
}

void func_02040810(void) {
    struct Unk02034c84Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk02040810Y *v3;

    v1 = func_0202f368();
    if ((v1->mUnk_24 & 2) == 0) {
        if (func_0202bdf4((*(struct Unk02040810W *) data_0210e0b4).mUnk_5c) == 0) {
            return;
        }
        v2 = func_0202b024(1, &data_0210e26c, -1, 0, 8);
        v3 = (*(struct Unk02040810W *) data_0210e0b4).mUnk_7c;
        (*(struct Unk02040810W *) data_0210e0b4).mUnk_2c = v2;
        func_0202b014(v2, 0x59, 0x3b, (s16) (v3->mUnk_0a - 1));
        func_0202ec14(0x29);
        v1->mUnk_24 = v1->mUnk_24 | 2;
        return;
    }
    if (func_0202bdf4((*(struct Unk02040810W *) data_0210e0b4).mUnk_2c) == 0) {
        return;
    }
    (*(struct Unk02040810W *) data_0210e0b4).mUnk_68->mUnk_0a = 3;
    func_0202b1a0((struct Unk0206dd7c **) data_0210e110);
    v1->mUnk_00 = (s32(*)()) func_0204072c;
}

void func_0204072c(void) {
    struct Unk0204054cV *v1;
    s32 v2;
    struct Unk0204072cY *v3;
    s32 v4;
    struct Unk0204072cY *v5;
    s32 v6;
    struct Unk0210bc6c *v7;

    v1 = func_0202f368();
    v2 = (*(struct Unk0204072cW *) data_0210e0b4).mUnk_48->mUnk_06;
    v3 = (*(struct Unk0204072cW *) data_0210e0b4).mUnk_68;
    v4 = v3->mUnk_06;
    if (v4 > v2) {
        v3->mUnk_06 = v4 - 5;
    } else {
        v3->mUnk_06 = v2;
    }
    v5 = (*(struct Unk0204072cW *) data_0210e0b4).mUnk_68;
    v6 = v1->mUnk_28;
    v5->mUnk_08 = v5->mUnk_08 + (v6 / 2 - 0xa);
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if ((*(struct Unk0204072cW *) data_0210e0b4).mUnk_68->mUnk_08 < 0x31) {
        return;
    }
    if (data_0210e058 == 0) {
        v7 = func_0202b024(1, &data_0210e204, -1, 5, 0);
        (*(struct Unk0204072cW *) data_0210e0b4).mUnk_00 = v7;
        func_0202b014(v7, 0x59, 0x36, 1);
    }
    v1->mUnk_28 = 0;
    v1->mUnk_00 = (s32(*)()) func_0204054c;
}

void func_0204054c(void) {
    s32 v10;
    struct Unk0204054cX *v11;
    s32 *v7;
    struct Unk0210bc6c **v3;
    struct Unk0204054cV *v1;
    struct Unk0210bc6c *v4;
    s32 v2;
    struct Unk0204054cY *v6;
    s32 v9;
    struct Unk0210bc6c **v5;
    s32 *v8;

    v1 = func_0202f368();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v2 = v1->mUnk_28;
    if (v2 >= 0x12c) {
        v1->mUnk_28 = 0;
        if (data_0210e058 == 0) {
            func_0202b1a0((struct Unk0206dd7c **) data_0210e0e0);
            func_0202bfe4(data_0210e0b4[0], 6);
            v3 = data_0210e0b4;
            (*v3)->mUnk_0a = (*(struct Unk0204054cZ **) ((u8 *) v3 + 0x7c))->mUnk_0a - 1;
        } else {
            v4 = func_0202b024(1, &data_0210e204, -1, 6, 0);
            v5 = data_0210e0b4;
            v6 = *(struct Unk0204054cY **) ((u8 *) v5 + 0x7c);
            *v5 = v4;
            func_0202b014(v4, 0x59, 0x36, (s16) (v6->mUnk_0a - 1));
        }
        v7 = &data_0210e058;
        v8 = data_020b7b40;
        for (v9 = 0; v9 < v8[*v7]; v9++) {
            if (data_0210e060[v9] == 1) {
                func_0202c03c(data_0210e0b4[v9 + 1], 1);
            }
        }
        for (v10 = 0; v10 < 4; v10++) {
            func_0202b1a0((struct Unk0206dd7c **) (&data_0210e0b4[v10 + 0x13]));
        }
        v1->mUnk_00 = (s32(*)()) func_0204028c;
        func_0202ec14(0x37);
        return;
    }
    if (v2 % 0x64 != 0) {
        return;
    }
    if (data_0210e058 != 0) {
        return;
    }
    func_0202bfe4(data_0210e0b4[0], 5 - v2 / 0x64);
    v11 = *(struct Unk0204054cX **) ((u8 *) data_0210e0b4 + 0x2c);
    v11->mUnk_1a = v11->mUnk_1a - 0xc;
}

// non-matching: size, frame: 32 bytes larger (0x2e0 vs 0x2c0); 99 words differ (first +0x0)
void func_0204028c(void) {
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
    s16 v13;
    s32 v14;
    s16 v15;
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
    struct Unk0210bc6c *v27;
    s32 v28;
    struct Unk0210bc6c *v29;
    s32 v30;
    u8 b20[64];
    u8 b84[20];
    u8 b104[24];

    v1 = func_0202f368();
    v2 = (s32) data_0208291c;
    v3 = *(s32 *) ((u8 *) v2);
    v4 = *(s32 *) ((u8 *) v2 + 4);
    v5 = *(s32 *) ((u8 *) v2 + 8);
    v6 = *(s32 *) ((u8 *) v2 + 0xc);
    v7 = v2 + 0x10;
    v8 = (s32) b84;
    v9 = v8;
    *(s32 *) ((u8 *) v9) = v3;
    *(s32 *) ((u8 *) v9 + 4) = v4;
    *(s32 *) ((u8 *) v9 + 8) = v5;
    *(s32 *) ((u8 *) v9 + 0xc) = v6;
    v10 = v9 + 0x10;
    v11 = (s32) b104;
    *(struct Unk0204028cZ *) ((u8 *) v11) = *(struct Unk0204028cZ *) ((u8 *) data_02082908);
    v12 = *(s32 *) ((u8 *) data_02082908);
    *(s32 *) ((u8 *) v10) = *(s32 *) ((u8 *) v7);
    v13 = 0;
    v14 = *(s32 *) ((u8 *) data_0210e0b4 + 0x68);
    *(s32 *) ((u8 *) v11) = v12;
    v15 = 0;
    *(u16 *) ((u8 *) v14 + 8) = *(s16 *) ((u8 *) v14 + 8) - 2;
    if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210e0b4 + 0x68) + 8) >= -0x32) {
        return;
    }
    v16 = *(s16 *) ((u8 *) v1 + 0x38);
    v17 = 0;
    if (v16 > 0) {
        do {
            v18 = *(s16 *) ((u8 *) v1 + (v17 << 1) + 0x2a);
            v17++;
            v13 += v18;
        } while (v17 < v16);
    }
    v19 = 0;
    v20 = *(s32 *) ((u8 *) data_020b7b40 + (*(s32 *) ((u8 *) &data_0210e058) << 2));
    if (v20 > 0) {
        do {
            v21 = *(s16 *) ((u8 *) data_0210e060 + (v19 << 1));
            v19++;
            if (v21 == 1) {
                v15++;
            }
        } while (v19 < v20);
    }
    if (v15 == v13) {
        v22 = 0;
        v23 = *(s32 *) ((u8 *) &data_0210e05c);
        v24 = *(u8 *) ((u8 *) v23);
        v25 = *(u8 *) ((u8 *) v23 + 1) - 1;
        if (v25 <= v24) {
            *(u16 *) ((u8 *) v23 + 4) = 2;
        }
    } else {
        v26 = v15 - v13;
        if (v26 < 0) {
            v26 = -v26;
        }
        if (v26 == 1) {
            v22 = 1;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210e05c) + 4) = v22;
        } else {
            v22 = 2;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210e05c) + 4) = 1;
        }
    }
    v27 = func_0202b024(1, (void *) ((s32) &data_0210e134), 7, -1, 0);
    *(s32 *) ((u8 *) data_0210e0b4 + 0x74) = (s32) v27;
    func_0202b014(v27, 0x80, 0x63, 1);
    v28 = func_0202f6d0();
    OS_SPrintf((char *) ((s32) b20), (char *) ((s32) data_020b7fc4), *(s32 *) ((u8 *) b84 + (v28 << 2)),
               func_0202da0c(v15));
    func_0202d308(3, 0x80, 0x63, 0, (void *) ((s32) data_0210e2d4), (u8 *) ((s32) b20), -1, 0x10, 1);
    v29 = func_0202b024(1, (void *) ((s32) &data_0210e134), 7, -1, 0);
    *(s32 *) ((u8 *) data_0210e0b4 + 0x78) = (s32) v29;
    func_0202b014(v29, 0x80, 0x81, 1);
    v30 = func_0202f6d0();
    OS_SPrintf((char *) ((s32) b20), (char *) ((s32) data_020b7fcc), *(s32 *) ((u8 *) b104 + (v30 << 2)),
               func_0202da0c(v13));
    func_0202d308(3, 0x80, 0x81, 0, (void *) ((s32) data_0210e2d4), (u8 *) ((s32) b20), -1, 0x10, 1);
    func_0203773c(v22);
    *(s32 *) ((u8 *) v1) = (s32) func_02040258;
}
