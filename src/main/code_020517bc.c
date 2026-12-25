#include "main/code_020517bc.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02050af8.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 12 bytes larger (0xa4 vs 0x98); 20 words differ (first +0x8)
void func_02052390(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];

    v1 = (s32) b0;
    for (v2 = 0xc; v2 != 0; v2--) {
        *(struct Unk02052390Z *) ((u8 *) v1) = *(struct Unk02052390Z *) ((u8 *) data_02083904);
    }
    *(struct Unk02052390Y *) ((u8 *) v1) = *(struct Unk02052390Y *) ((u8 *) data_02083904);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02110b9c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02110c04));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_02110c6c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_02110cd4));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b160), (struct Unk020d34c4 *) ((s32) data_02110d3c));
    func_020383bc(0);
    func_0202e38c(3);
}

void func_0205235c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02110b9c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_020522fc(void) {
    struct Unk020522fcZ *v1;

    v1 = func_0202f368();
    v1->mUnk_28 = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_30 = 0;
    func_02052234();
    func_0205209c();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x320);
    func_0206d550(0x10, 3);
    v1->mUnk_00 = (s32(*)()) func_020522cc;
}

void func_020522cc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_02051e14;
}

// non-matching: size: 4 bytes larger (0x9c vs 0x98); 26 words differ (first +0x14)
s32 func_02052234(void) {
    s32 v1;
    struct Unk02052234Z **v2;
    s32 v3;
    s32 v4;
    s32 v5;

    func_02019b4c(data_02110d3c);
    v1 = 0;
    v2 = (struct Unk02052234Z **) (&data_02110b7c);
    v3 = 0;
    v4 = -1;
    do {
        v5 = v1 + 1;
        v2[v5] = func_0202b024(4, data_02110c6c, 1, v4, 8);
        v1++;
        v2[v5]->mUnk_06 = v1 * 0x14;
        v2[v5]->mUnk_08 = 0xa0;
        v2[v5]->mUnk_1a = 0;
    } while (v1 < 3);
    return 0;
}

// non-matching: size, frame: 8 bytes larger (0x1a0 vs 0x198); 55 words differ (first +0x0)
void func_0205209c(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    s32 v8;

    v1 = func_0202b024(1, (void *) ((s32) &data_02110b9c), 0, -1, 0);
    *(s32 *) ((u8 *) &data_02110b7c) = (s32) v1;
    func_0202b014(v1, 0x32, 0x8b, 0xa);
    v2 = func_0202b024(1, (void *) ((s32) data_02110c04), 1, -1, 0);
    *(s32 *) ((u8 *) &data_02110b7c + 0x10) = (s32) v2;
    func_0202b014(v2, 0xc8, 0x3c, 3);
    v3 = func_0202b024(1, (void *) ((s32) &data_02110b9c), 4, -1, 0);
    v4 = *(s32 *) ((u8 *) &data_02110b7c + 0x10);
    *(s32 *) ((u8 *) &data_02110b7c + 0x18) = (s32) v3;
    func_0202b014(v3, 0xc8, 0x3c, (s16) (*(s16 *) ((u8 *) v4 + 0xa) - 1));
    v5 = func_0202b024(1, (void *) ((s32) &data_02110b9c), 2, -1, 0);
    v6 = *(s32 *) ((u8 *) &data_02110b7c);
    *(s32 *) ((u8 *) &data_02110b7c + 0x1c) = (s32) v5;
    func_0202b014(v5, 0x120, 0x9c, (s16) (*(s16 *) ((u8 *) v6 + 0xa) - 1));
    v7 = func_0202b024(1, (void *) ((s32) data_02110c04), 0, -1, 8);
    *(s32 *) ((u8 *) &data_02110b7c + 0x14) = (s32) v7;
    func_0202b014(v7, 0xc8, 0x3c, 0xb);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b7c + 0x14) + 0x1a) = 0;
    v8 = *(s32 *) ((u8 *) &data_02110b7c);
    *(u16 *) ((u8 *) data_02110b74 + 4) = *(s16 *) ((u8 *) v8 + 6) - 0x28;
    *(u16 *) ((u8 *) data_02110b74) = *(s16 *) ((u8 *) v8 + 6) + 0x28;
    *(u16 *) ((u8 *) data_02110b74 + 2) = *(s16 *) ((u8 *) v8 + 8) - 0x14;
    *(u16 *) ((u8 *) data_02110b74 + 6) = *(s16 *) ((u8 *) v8 + 8) + 0x14;
    func_0206de68(0x8a, 0x56, 0, 2);
}

void func_02051e14(void) {
    struct Unk02051e14Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    if (func_02038374() == 2 && (v1->mUnk_24 & 2) == 0) {
        func_02051618();
        return;
    }
    v5 = v2->mUnk_00;
    if ((v5 - 0x10 > 0x6a || v2->mUnk_02 < 0x6b) && v2->mUnk_04 == 1) {
        v6 = data_02110b7c.mUnk_10;
        v7 = v6->mUnk_06;
        if (v7 - 0x20 <= v5 && v5 <= v7 + 0x30) {
            v8 = v2->mUnk_02;
            v9 = v6->mUnk_08;
            if (v9 - 0x20 <= v8 && v8 <= v9 + 0x20) {
                v4 = 1;
            }
        }
    }
    if (v4 == 1) {
        v1->mUnk_24 = v1->mUnk_24 | 1;
        func_0206dc78(2);
        if (v3->mUnk_04 == 1) {
            data_02110b7c.mUnk_10->mUnk_06 = v2->mUnk_00 - 0x10;
            data_02110b7c.mUnk_10->mUnk_08 = v2->mUnk_02;
            v1->mUnk_32 = data_02110b7c.mUnk_10->mUnk_06;
            v1->mUnk_34 = data_02110b7c.mUnk_10->mUnk_08;
        }
    }
    func_02051cb8();
    if ((v1->mUnk_24 & 0x10) != 0) {
        func_02051b04();
    }
    if ((v1->mUnk_24 & 2) != 0 && func_0202bdf4(data_02110b7c.mUnk_10) != 0) {
        if ((v1->mUnk_24 & 4) == 0) {
            func_0202bfe4(data_02110b7c.mUnk_18, 0);
            func_0202bfe4(data_02110b7c.mUnk_10, 1);
            v1->mUnk_24 = v1->mUnk_24 | 4;
        } else {
            v1->mUnk_28 = 0;
            v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
            v10 = &v1->mUnk_24;
            v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
            if ((v1->mUnk_24 & 1) != 0) {
                *v10 = *v10 & 0xfffe;
            }
            data_02110b7c.mUnk_14->mUnk_06 = data_02110b7c.mUnk_10->mUnk_06;
            data_02110b7c.mUnk_14->mUnk_08 = data_02110b7c.mUnk_10->mUnk_08;
            data_02110b7c.mUnk_14->mUnk_1a = 0x1f;
            v1->mUnk_00 = (s32(*)()) func_020517bc;
        }
    }
    v11 = data_02110b7c.mUnk_10;
    func_0202b014(data_02110b7c.mUnk_18, v11->mUnk_06, v11->mUnk_08, (s16) (v11->mUnk_0a - 1));
    v12 = data_02110b7c.mUnk_10;
    func_0202b014(data_02110b7c.mUnk_1c, (s16) (v12->mUnk_06 + 0x58), (s16) (v12->mUnk_08 + 0x60),
                  (s16) (data_02110b7c.mUnk_00[0]->mUnk_0a - 1));
}

void func_02051cb8(void) {
    struct Unk02051cb8Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    s32 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    func_0206e764();
    v3 = v1->mUnk_24;
    if ((v3 & 1) == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_24 = v3 & 0xfffe;
        return;
    }
    if (v2->mUnk_00 > 0x80 && (v3 & 0x20) != 0) {
        v1->mUnk_24 = v3 & 0xffdf;
    }
    v4 = v1->mUnk_24;
    if ((v4 & 2) == 0) {
        v5 = data_02110b7c.mUnk_10;
        if (v5->mUnk_06 > 0x56 && v5->mUnk_08 < 0x75 && v2->mUnk_00 - 0x20 <= 0x6a && v2->mUnk_02 + 0x14 >= 0x6b &&
            (v4 & 0x20) == 0) {
            v1->mUnk_24 = v4 | 0x20;
            func_02051b80();
        }
    }
    if (v2->mUnk_00 - 0x10 > 0x6a || v2->mUnk_02 < 0x6b) {
        v1->mUnk_32 = data_02110b7c.mUnk_10->mUnk_06;
        v1->mUnk_34 = data_02110b7c.mUnk_10->mUnk_08;
        data_02110b7c.mUnk_10->mUnk_06 = v2->mUnk_00 - 0x10;
        data_02110b7c.mUnk_10->mUnk_08 = v2->mUnk_02;
        v6 = data_02110b7c.mUnk_10;
        if (v6->mUnk_08 < 0x3c) {
            v6->mUnk_08 = 0x3c;
        }
        return;
    }
    v7 = v1->mUnk_24;
    if ((v7 & 1) != 0) {
        v1->mUnk_24 = v7 & 0xfffe;
    }
}

void func_02051b80(void) {
    struct Unk02051b04Z *v1;
    struct Unk0211399c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s16 v5;
    s16 v6;
    u16 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (v1->mUnk_32 >= 0x80 && v1->mUnk_34 <= 0x60) {
        data_02110b7c.mUnk_10->mUnk_06 = 0x6a;
        data_02110b7c.mUnk_10->mUnk_08 = 0x6b;
        v3 = data_02110b7c.mUnk_10;
        func_0202b014(data_02110b7c.mUnk_18, v3->mUnk_06, v3->mUnk_08, (s16) (v3->mUnk_0a - 1));
        v4 = data_02110b7c.mUnk_10;
        func_0202b014(data_02110b7c.mUnk_1c, (s16) (v4->mUnk_06 + 0x58), (s16) (v4->mUnk_08 + 0x60),
                      (s16) (data_02110b7c.mUnk_00[0]->mUnk_0a - 1));
    }
    v5 = v2->mUnk_02 - v1->mUnk_34;
    v6 = v2->mUnk_00 - 0x10 - v1->mUnk_32;
    v7 = v6 * v6 + v5 * v5;
    if (v7 >= 0x190) {
        func_020519cc(v7);
    } else {
        v1->mUnk_24 = v1->mUnk_24 | 0x10;
        v1->mUnk_36 = 0;
        v1->mUnk_28 = 0;
    }
    v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
}

void func_02051b04(void) {
    struct Unk02051b04Z *v1;
    struct Unk0211399c *v2;
    s16 v3;
    s16 v4;
    u16 v5;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v2->mUnk_02 - v1->mUnk_34;
    v4 = v2->mUnk_00 - 0x10 - v1->mUnk_32;
    v5 = v4 * v4 + v3 * v3;
    if (v1->mUnk_36 < v5) {
        v1->mUnk_36 = v5;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 >= 5) {
        v1->mUnk_24 = v1->mUnk_24 ^ 0x10;
    }
}

s32 func_020519cc(u32 a0) {
    struct Unk020519ccZ *v1;

    v1 = func_0202f368();
    if (a0 >= 0xe10) {
        v1->mUnk_28 = 0;
        v1->mUnk_30 = 0;
        func_0202c03c(data_02110b7c.mUnk_10, 3);
        v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
        data_02110b7c.mUnk_14->mUnk_06 = data_02110b7c.mUnk_10->mUnk_06;
        data_02110b7c.mUnk_14->mUnk_08 = data_02110b7c.mUnk_10->mUnk_08;
        data_02110b7c.mUnk_14->mUnk_1a = 0x1f;
        func_0202ec14(0x5f);
        v1->mUnk_00 = (s32(*)()) func_020517bc;
        return 1;
    }
    if (a0 >= 0x190) {
        v1->mUnk_30 = v1->mUnk_30 + 1;
        if (v1->mUnk_30 >= 3) {
            v1->mUnk_30 = 0;
            func_0202bfe4(data_02110b7c.mUnk_10, 0);
            v1->mUnk_28 = 0;
            func_0202ec14(0x5e);
            v1->mUnk_24 = v1->mUnk_24 | 2;
        } else {
            func_0202ec14(0x5d);
            func_0202ec14(0x5d);
            func_0202ec14(0x5d);
        }
        return 1;
    }
    return 0;
}

// non-matching: order: 14 words differ (first +0x114)
void func_020517bc(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) &data_02110b7c + 0x14);
    v3 = *(s16 *) ((u8 *) v2 + 8);
    if (v3 < 0xb4) {
        *(u16 *) ((u8 *) v2 + 8) = v3 + 5;
        v4 = *(s32 *) ((u8 *) &data_02110b7c + 0x14);
        v5 = *(s16 *) ((u8 *) v4 + 6);
        if (v5 > 0x56) {
            return;
        }
        if (v5 <= 0xf) {
            return;
        }
        if (*(s16 *) ((u8 *) v4 + 8) < 0x7f) {
            return;
        }
        func_0202ec14(0x32);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b7c + 0x14) + 0x1a) = 0;
        func_0206ce88();
        (*(s32 *) ((u8 *) v1 + 0x2c))++;
        if (*(s32 *) ((u8 *) v1 + 0x2c) < 3 || *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b70) + 0x16) == 4) {
            *(s32 *) ((u8 *) v1 + 0x28) = 0;
            *(s32 *) ((u8 *) v1) = (s32) func_0205168c;
            return;
        }
        func_02051618();
        return;
    }
    v6 = *(s32 *) ((u8 *) v1 + 0x28);
    if (v6 != 0x14) {
        *(s32 *) ((u8 *) v1 + 0x28) = v6 + 1;
        return;
    }
    func_0202ec14(0x25);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b7c + 0x14) + 0x1a) = 0;
    func_0206dc78(1);
    *(s32 *) ((u8 *) v1 + 0x24) |= 0x40;
    func_0202b1a0((struct Unk0206dd7c **) ((s32) data_02110b8c));
    v7 = func_0202b024(1, (void *) ((s32) data_02110c04), 1, -1, 0);
    *(s32 *) ((u8 *) &data_02110b7c + 0x10) = (s32) v7;
    func_0202b014(v7, 0xc8, 0x3c, 3);
    func_0202b1a0((struct Unk0206dd7c **) ((s32) data_02110b94));
    v8 = func_0202b024(1, (void *) ((s32) &data_02110b9c), 4, -1, 0);
    v9 = *(s32 *) ((u8 *) &data_02110b7c + 0x10);
    *(s32 *) ((u8 *) &data_02110b7c + 0x18) = (s32) v8;
    func_0202b014(v8, *(s16 *) ((u8 *) v9 + 6), *(s16 *) ((u8 *) v9 + 8), (s16) (*(s16 *) ((u8 *) v9 + 0xa) - 1));
    v10 = *(s32 *) ((u8 *) &data_02110b7c + 0x10);
    func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_02110b7c + 0x1c)),
                  (s16) (*(s16 *) ((u8 *) v10 + 6) + 0x58), (s16) (*(s16 *) ((u8 *) v10 + 8) + 0x60),
                  (s16) (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b7c) + 0xa) - 1));
    *(s32 *) ((u8 *) v1 + 0x28) = 0;
    *(s32 *) ((u8 *) v1) = (s32) func_02051e14;
}
