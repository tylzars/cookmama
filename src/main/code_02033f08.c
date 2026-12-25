#include "main/code_02033f08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02032a5c.h"
#include "main/code_020335b0.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

u8 data_020b34e4[1820] = {
    3, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 5, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8,
    0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    7, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8,
    0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    3, 0, 0xc8,
    0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 8,    2, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10,
    1, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    4, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    4, 0, 0xc8, 0, 0, 0x10,
    4, 0, 0xc8, 0, 0, 8,    3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 5, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8,
    0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    2, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    1, 0, 0xc8, 0, 0, 0x10, 7, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8,
    0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x20, 7, 0, 0xc8, 0, 0, 0x10,
    3, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 5, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8,
    0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    4, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    7, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 8,    5, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8,
    0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    7, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    4, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x10, 7, 0, 0xc8,
    0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20,
    7, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8,
    0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    3, 0, 0xc8, 0, 0, 0x10, 5, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8,
    0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    6, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8,
    0, 0, 0x10, 5, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20,
    3, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 0x10, 6, 0, 0xc8, 0, 0, 8,    6, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8,
    0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    7, 0, 0xc8,
    0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20,
    6, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8,
    0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    3, 0, 0xc8, 0, 0, 0x10, 5, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10,
    3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    7, 0, 0xc8, 0, 0, 0x10,
    3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 8,    3, 0, 0xc8, 0, 0, 0x10, 2, 0, 0xc8,
    0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 7, 0, 0xc8, 0, 0, 0x10, 0, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10,
    4, 0, 0xc8, 0, 0, 8,    3, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    7, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10, 4, 0, 0xc8,
    0, 0, 0x10, 2, 0, 0xc8, 0, 0, 0x20, 3, 0, 0xc8, 0, 0, 0x10, 1, 0, 0xc8, 0, 0, 0x10, 3, 0, 0xc8, 0, 0, 0x10,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0, 0,    4, 0, 0xc8, 0, 0, 0x10, 0, 0, 0,
    0, 0, 0,    0, 0, 0,    0, 0, 0,    0, 0};
struct Unk0210bc68 *data_0210bc68;
struct Unk0210bc6c *data_0210bc6c;
s32 data_0210bc70;
u8 data_0210bdcc[8];

void func_02034a8c(void) {
    struct Unk0203270cZ *v1;
    struct Unk0210bc6c *v2;
    s32 *v3;
    struct Unk0210bc6c *v4;

    v1 = func_0202f368();
    v2 = data_0210bcb4.mUnk_114;
    v2->mUnk_08 = v2->mUnk_08 + 5;
    if (data_0210bcb4.mUnk_114->mUnk_08 < data_0210bcb4.mUnk_d8->mUnk_08) {
        return;
    }
    v3 = v1->mUnk_24;
    *v3 = *v3 | 0x2000;
    v1->mUnk_10 = 1;
    if ((*v1->mUnk_24 & 0x2000) != 0) {
        v4 = data_0210bcb4.mUnk_114;
        v4->mUnk_08 = v4->mUnk_08 - 5;
    }
}

void func_02034974(void) {
    struct Unk020346a0Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;

    v1 = func_0202f368();
    if (v1->mUnk_28 == 0) {
        v2 = data_0210bcb4.mUnk_118;
        v2->mUnk_08 = v2->mUnk_08 + 5;
        v3 = data_0210bcb4.mUnk_118;
        if (v3->mUnk_08 < data_0210bcb4.mUnk_d8->mUnk_08 - 0xb) {
            return;
        }
        func_0202c03c(v3, 5);
        data_0210bcb4.mUnk_118->mUnk_08 = data_0210bcb4.mUnk_d8->mUnk_08 - 0xb;
        data_0210bcb4.mUnk_118->mUnk_0a = 0xf;
        data_0210bcb4.mUnk_118->mUnk_0e = 0;
        v4 = data_0210bcb4.mUnk_118;
        v4->mUnk_0c = v4->mUnk_0e;
        v5 = v1->mUnk_24;
        *v5 = *v5 | 0x4000;
        v1->mUnk_28 = 1;
        return;
    }
    v6 = data_0210bcb4.mUnk_118;
    v6->mUnk_0c = v6->mUnk_0c + 0xc8;
    v7 = data_0210bcb4.mUnk_118;
    v7->mUnk_0e = v7->mUnk_0e + 0xc8;
    v8 = data_0210bcb4.mUnk_118;
    v9 = v8->mUnk_08;
    if (v9 > 0x46) {
        v8->mUnk_08 = v9 - 1;
    }
    v10 = data_0210bcb4.mUnk_118;
    if (v10->mUnk_0c < 0x1000) {
        return;
    }
    v10->mUnk_0e = 0x1000;
    v11 = data_0210bcb4.mUnk_118;
    v11->mUnk_0c = v11->mUnk_0e;
    v1->mUnk_10 = 1;
}

void func_02034900(void) {
    struct Unk0203270cZ *v1;
    s32 *v2;

    v1 = func_0202f368();
    if (func_0202bdf4(data_0210bcb4.mUnk_118) == 0) {
        return;
    }
    func_0202ec14(0x29);
    func_0202b1a0((struct Unk0206dd7c **) data_0210bdcc);
    data_0210bcb4.mUnk_00->mUnk_06 = 0x81;
    data_0210bcb4.mUnk_04->mUnk_06 = 0x81;
    func_0202ec14(0x26);
    v2 = v1->mUnk_24;
    *v2 = *v2 | 4;
    v1->mUnk_10 = 1;
}

void func_020348a4(void) {
    struct Unk02031a8cZ *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;

    v1 = func_0202f368();
    v2 = data_0210bcb4.mUnk_10c;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    v3 = data_0210bcb4.mUnk_00->mUnk_08 - 0xa;
    v4 = data_0210bcb4.mUnk_10c;
    if (v4->mUnk_08 < v3) {
        return;
    }
    v4->mUnk_08 = v3;
    func_0202bfe4(data_0210bcb4.mUnk_10c, 0);
    v1->mUnk_10 = 1;
}

void func_020347c0(void) {
    struct Unk020346a0Z *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    if (v2 == 0) {
        v3 = data_0210bcb4.mUnk_118;
        v3->mUnk_08 = v3->mUnk_08 + 5;
        v4 = data_0210bcb4.mUnk_118;
        if (v4->mUnk_08 < 0x3c) {
            return;
        }
        v4->mUnk_08 = data_0210bcb4.mUnk_d8->mUnk_08;
        func_0202bfe4(data_0210bcb4.mUnk_118, 0);
        data_0210bcb4.mUnk_118->mUnk_1a = 0;
        func_0202ec14(0x29);
        v5 = v1->mUnk_24;
        *v5 = *v5 | 0x4000;
        v1->mUnk_28 = 1;
        return;
    }
    if (v2 < 0x19) {
        v8 = data_0210bcb4.mUnk_118;
        v8->mUnk_1a = v8->mUnk_1a + 1;
    } else if (v2 >= 0x64) {
        v6 = data_0210bcb4.mUnk_118;
        v7 = v6->mUnk_1a;
        if (v7 != 0) {
            v6->mUnk_1a = v7 - 1;
        } else {
            v1->mUnk_10 = 1;
        }
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
}

void func_020346a0(void) {
    struct Unk020346a0Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 *v9;

    v1 = func_0202f368();
    if (v1->mUnk_28 == 0) {
        v2 = data_0210bcb4.mUnk_118;
        v2->mUnk_08 = v2->mUnk_08 + 5;
        v3 = data_0210bcb4.mUnk_118;
        if (v3->mUnk_08 < 0x3c) {
            return;
        }
        func_0202c03c(v3, 5);
        data_0210bcb4.mUnk_118->mUnk_0a = 5;
        data_0210bcb4.mUnk_118->mUnk_0e = 0;
        v4 = data_0210bcb4.mUnk_118;
        v4->mUnk_0c = v4->mUnk_0e;
        v1->mUnk_28 = 1;
        return;
    }
    v5 = data_0210bcb4.mUnk_118;
    v5->mUnk_0c = v5->mUnk_0c + 0xc8;
    v6 = data_0210bcb4.mUnk_118;
    v6->mUnk_0e = v6->mUnk_0e + 0xc8;
    v7 = data_0210bcb4.mUnk_118;
    v8 = v7->mUnk_08;
    if (v8 > 0x46) {
        v7->mUnk_08 = v8 - 1;
    }
    if (data_0210bcb4.mUnk_118->mUnk_0c < 0x1000) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) data_0210bdcc);
    data_0210bcb4.mUnk_00->mUnk_06 = 0x81;
    if (data_0210bc84 != 8) {
        data_0210bcb4.mUnk_04->mUnk_06 = 0x81;
    }
    func_0202ec14(0x26);
    v9 = v1->mUnk_24;
    *v9 = *v9 | 4;
    v1->mUnk_10 = 1;
}

s32 func_0203468c(s32 a0) {
    return (u32) (a0 - 5) <= 6;
}

s32 func_02034438(struct Unk0210bc6c **a0, s16 *a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    struct Unk0211399c *v1;
    s32 v11;
    s32 v12;

    v1 = func_0206e770();
    if (v1->mUnk_04 == 1) {
        if (a0[a5]->mUnk_06 - 0x14 <= v1->mUnk_00 && v1->mUnk_00 <= a0[a5]->mUnk_06 + 0x14) {
            if (a0[a5]->mUnk_08 - 0x14 <= v1->mUnk_02 && v1->mUnk_02 <= a0[a5]->mUnk_08 + 0x14 &&
                v1->mUnk_02 >= a0[a5]->mUnk_08 - 0xa) {
                a0[a5]->mUnk_06 = v1->mUnk_00;
                if (a0[a5]->mUnk_06 < a0[a4]->mUnk_06 - 0x1c) {
                    a0[a5]->mUnk_06 = a0[a4]->mUnk_06 - 0x1c;
                }
                if (a0[a5]->mUnk_06 > a0[a4]->mUnk_06 + 0x1c) {
                    a0[a5]->mUnk_06 = a0[a4]->mUnk_06 + 0x1c;
                }
                v11 = a0[a4]->mUnk_06;
                v12 = a0[a5]->mUnk_06;
                if (v12 < v11 - 0xa) {
                    *a1 = 2;
                    if (a2 != *a1) {
                        func_0202bfe4(a0[a3], 8);
                        func_0202bfe4(a0[a3 + 1], 8);
                        func_0202bfe4(a0[a3 + 2], 0xb);
                        func_0202bfe4(a0[a3 + 3], 0xb);
                        func_0202bfe4(a0[a3 + 4], 8);
                        func_0202bfe4(a0[a3 + 5], 0xb);
                        return 1;
                    }
                } else if (v12 < v11 + 0xc) {
                    *a1 = 1;
                    if (a2 != *a1) {
                        func_0202bfe4(a0[a3], 9);
                        func_0202bfe4(a0[a3 + 1], 9);
                        func_0202bfe4(a0[a3 + 2], 0xc);
                        func_0202bfe4(a0[a3 + 3], 0xc);
                        func_0202bfe4(a0[a3 + 4], 9);
                        func_0202bfe4(a0[a3 + 5], 0xc);
                        return 1;
                    }
                } else {
                    *a1 = 0;
                    if (a2 != *a1) {
                        func_0202bfe4(a0[a3], 0xa);
                        func_0202bfe4(a0[a3 + 1], 0xa);
                        func_0202bfe4(a0[a3 + 2], 0xd);
                        func_0202bfe4(a0[a3 + 3], 0xd);
                        func_0202bfe4(a0[a3 + 4], 0xa);
                        func_0202bfe4(a0[a3 + 5], 0xd);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

struct Unk0210bc68 *func_02034394(void *a0, void *a1) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc68 *v3;
    struct Unk0210bc68 *v4;

    v1 = func_0202b024(1, a0, 7, -1, 1);
    data_0210bc6c = v1;
    func_0202b014(v1, 0x80, 0x60, 1);
    data_0210bc6c->mUnk_0e = 0;
    v2 = data_0210bc6c;
    v2->mUnk_0c = v2->mUnk_0e;
    data_0210bc70 = -1;
    v3 = (struct Unk0210bc68 *) func_0202f564((s32(*)()) func_020341bc, 0x15);
    data_0210bc68 = v3;
    v3->mUnk_28 = a1;
    v4 = data_0210bc68;
    v4->mUnk_30 = 2;
    return v4;
}

void func_02034384(u8 *a0) {
    func_020342ec(a0, 0x60);
}

void func_020342ec(u8 *a0, s16 a1) {
    s32 v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = data_0210bc70;
    if (v1 != -1) {
        func_0202dcb0(3, v1);
    }
    v2 = data_0210bc6c;
    data_0210bc70 = -1;
    v2->mUnk_0e = 0;
    v3 = data_0210bc6c;
    v3->mUnk_0c = v3->mUnk_0e;
    data_0210bc6c->mUnk_08 = a1;
    data_0210bc68->mUnk_24 = 0;
    data_0210bc68->mUnk_2c = a0;
    data_0210bc68->mUnk_30 = 1;
    data_0210bc68->mUnk_32 = a1;
}

void func_020341bc(void) {
    struct Unk0210bc68 *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc68 *v5;
    struct Unk0210bc6c *v6;

    v1 = data_0210bc68;
    if (v1->mUnk_30 != 1) {
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = data_0210bc68->mUnk_24;
    if (v2 <= 5) {
        v3 = v2 << 0xc;
        data_0210bc6c->mUnk_0e = v3 / 5;
        v4 = data_0210bc6c;
        v4->mUnk_0c = v4->mUnk_0e;
    }
    v5 = data_0210bc68;
    if (v5->mUnk_24 == 5) {
        data_0210bc70 = func_0202d308(3, 0x80, v5->mUnk_32, 0, v5->mUnk_28, v5->mUnk_2c, -1, 0x10, 1);
    }
    if (data_0210bc68->mUnk_24 < 0x64) {
        return;
    }
    func_0202dcb0(3, data_0210bc70);
    data_0210bc6c->mUnk_0e = 0;
    v6 = data_0210bc6c;
    v6->mUnk_0c = v6->mUnk_0e;
    data_0210bc68->mUnk_30 = 2;
}

void func_02034174(void) {
    s32 v1;

    v1 = data_0210bc70;
    if (v1 != -1) {
        func_0202dcb0(3, v1);
        data_0210bc70 = -1;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&data_0210bc6c));
}

s32 func_020340d0(s32 a0, s32 a1) {
    s16 v1;
    s32 v2;

    if (a0 > 5) {
        a0 = 5;
    }
    v1 = 0;
    if (a0 == 2) {
        return 1;
    }
    if (a0 == 5) {
        return 2;
    }
    if (a0 >= 2) {
        v1 = 1;
    }
    v2 = a0 % 3;
    if (v2 == 0) {
        if (a1 % 3 == 0) {
            v1++;
        }
    }
    if (v2 == 1) {
        if (a1 % 3 != 0) {
            v1++;
        }
    }
    return v1;
}

void func_02033f08(void) {
    void *v1;
    s32 v2;
    s32 v3;
    struct Unk021139dc *v4;
    s32 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = (s32) func_020197fc();
    *(s32 *) ((u8 *) &data_0210b878) = v2 + 0x30;
    if (*(s16 *) ((u8 *) v2 + 0x16) != 4) {
        v3 = *(s16 *) ((u8 *) v2 + 0x14);
        if (v3 >= 0x24) {
            v3 = 0x23;
        }
        *(u16 *) ((u8 *) &data_0210b874) = v3;
    } else {
        do {
            v4 = func_0206eab8();
            *(s32 *) ((u8 *) v4) = *(s32 *) ((u8 *) v4 + 4) * *(s32 *) ((u8 *) v4) + *(s32 *) ((u8 *) v4 + 8);
            *(u16 *) ((u8 *) &data_0210b874) = (u32) (((u32) * (s32 *) ((u8 *) v4) >> 0x10) * 0x24) >> 0x10;
            v5 = *(s16 *) ((u8 *) &data_0210b874);
        } while (v5 == 3 || v5 == 6 || v5 == 0xf || v5 == 0x10 || v5 == 0x11 || v5 == 0x13 || v5 == 0x18 ||
                 v5 == 0x1c || v5 == 0x22 ||
                 ((u32) * (u8 *) ((u8 *) *(s32 *) ((u8 *) &data_0210b878)) >= 2 &&
                  *(s16 *) ((u8 *) data_020b21c4 + (s16) v5 * 0x24) <= 0xa));
    }
    *(u8 *) ((u8 *) v2 + 0x31) = 3;
    v6 = *(s16 *) ((u8 *) &data_0210b874);
    data_0210b880 = (struct Unk02032a5cY *) (v6 * 0x78 + (s32) data_020b34e4);
    *(s32 *) ((u8 *) &data_0210b87c) = v6 * 0x24 + (s32) data_020b21c4;
    func_02033e20();
    func_02033d64();
    func_0206df2c();
    func_0202f564((s32(*)())((s32) func_0202caf0), 0xff01);
    func_0202f564((s32(*)())((s32) func_0206e77c), 5);
    func_0202f564((s32(*)())((s32) func_0206e494), 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)())((s32) func_02033c40), 0x10);
    *(s32 *) ((u8 *) v1) = (s32) func_02038100;
    *(s32 *) ((u8 *) v1 + 0x14) = (s32) func_02033ec8;
    func_0202c1a0(1);
}
