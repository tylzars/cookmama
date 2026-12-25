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

void func_02040c0c(void) {
    struct Unk02040c0cZ *v1;
    s32 v2;
    struct Unk02040c0cY b0;
    struct Unk02040c0cX b20;

    v1 = func_0202f368();
    b20 = data_02082990;
    b0 = data_02082944;
    func_020537c4(data_0210e094, 0x20, 0x20);
    v1->mUnk_20 = v1->mUnk_20 + 1;
    for (v2 = 1; v2 < v1->mUnk_2c; v2++) {
        if (v1->mUnk_20 == v2 * 0x64) {
            func_020537ac(data_0210e094, b20.mUnk_00[func_0202f6d0()][v2 - 1]);
            func_0202db24((char *) data_0210e094, v1->mUnk_22[v2]);
            func_02037cf4(data_0210e094);
            return;
        }
    }
    if (v1->mUnk_20 == v1->mUnk_2c * 0x64) {
        func_02037cf4(b0.mUnk_00[func_0202f6d0()]);
    }
    if (v1->mUnk_20 != (v1->mUnk_2c + 1) * 0x64) {
        return;
    }
    func_02037f40();
    func_0206dd6c(0x14, 0x96);
    *v1->mUnk_1c |= 8;
    v1->mUnk_10 = 1;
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

// non-matching: regs, sched: the last func_0202d308 call sets its ninth argument 1 in r0 and stores it before r0-r3
// are loaded vs 1 in r4, stored after them (6 words, first +0x25c)
void func_0204028c(void) {
    struct Unk0204028cZ *v1;
    s32 v2;
    s32 v3;
    s16 v4;
    s16 v5;
    s32 v6;
    char b20[64];
    struct Unk0204028cY b84;
    struct Unk0204028cY b104;

    v1 = func_0202f368();
    b84 = data_0208291c;
    v4 = 0;
    v5 = 0;
    b104 = data_02082908;
    (*(struct Unk020408f4V *) data_0210e0b4).mUnk_68->mUnk_08 -= 2;
    if ((*(struct Unk020408f4V *) data_0210e0b4).mUnk_68->mUnk_08 >= -0x32) {
        return;
    }
    for (v2 = 0; v2 < v1->mUnk_38; v2++) {
        v4 += v1->mUnk_2a[v2];
    }
    for (v2 = 0; v2 < data_020b7b40[data_0210e058]; v2++) {
        if (data_0210e060[v2] == 1) {
            v5++;
        }
    }
    if (v5 == v4) {
        v3 = 0;
        if (data_0210e05c->mUnk_01 - 1 <= data_0210e05c->mUnk_00) {
            data_0210e05c->mUnk_04 = 2;
        }
    } else {
        v6 = v5 - v4;
        if (v6 < 0) {
            v6 = -v6;
        }
        if (v6 == 1) {
            v3 = 1;
            data_0210e05c->mUnk_04 = v3;
        } else {
            v3 = 2;
            data_0210e05c->mUnk_04 = 1;
        }
    }
    data_0210e0b4[0x1d] = func_0202b024(1, &data_0210e134, 7, -1, 0);
    func_0202b014(data_0210e0b4[0x1d], 0x80, 0x63, 1);
    OS_SPrintf(b20, (char *) data_020b7fc4, b84.mUnk_00[func_0202f6d0()], func_0202da0c(v5));
    func_0202d308(3, 0x80, 0x63, 0, data_0210e2d4, (u8 *) b20, -1, 0x10, 1);
    data_0210e0b4[0x1e] = func_0202b024(1, &data_0210e134, 7, -1, 0);
    func_0202b014(data_0210e0b4[0x1e], 0x80, 0x81, 1);
    OS_SPrintf(b20, (char *) data_020b7fcc, b104.mUnk_00[func_0202f6d0()], func_0202da0c(v4));
    func_0202d308(3, 0x80, 0x81, 0, data_0210e2d4, (u8 *) b20, -1, 0x10, 1);
    func_0203773c(v3);
    v1->mUnk_00 = (s32(*)()) func_02040258;
}
