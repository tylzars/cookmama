#include "main/code_0203611c.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_02033f08.h"
#include "main/code_020352f4.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 4 bytes smaller (0x484 vs 0x488); 84 words differ (first +0x90)
void func_0203611c(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;
    void *v20;

    v1 = func_0202b024(1, (void *) ((s32) data_0210be3c), 1, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4) = (s32) v1;
    func_0202b014(v1, 0x81, 0x3d, 0xd);
    if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74)) == 0) {
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4) + 6) = -0x64;
    }
    v2 = func_0202b024(1, (void *) ((s32) data_0210bea4), -1, 2, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xc) = (s32) v2;
    func_0202b014(v2, 0x81, 0x3d, 0x10);
    v3 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), 9, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0x11c) = (s32) v3;
    func_0202b014(v3, -0x32, 0x9f, 9);
    if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74)) == 0) {
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0xc) + 6) = -0x64;
    }
    v4 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), 2, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xd8) = (s32) v4;
    func_0202b014(v4, 0x81, 0x47, 0x14);
    v5 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), 5, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 8) = (s32) v5;
    func_0202b014(v5, 0x80, 0x47, 0x13);
    for (v6 = 0; v6 < 6; v6++) {
        v7 = v6 + 0x30;
        *(s32 *) ((u8 *) &data_0210bcb4 + (v7 << 2)) =
            (s32) func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 6, 0);
        v8 = func_0206eab8();
        *(s32 *) ((u8 *) v8) = *(s32 *) ((u8 *) v8 + 4) * *(s32 *) ((u8 *) v8) + *(s32 *) ((u8 *) v8 + 8);
        func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + (v7 << 2))),
                      (s16) ((u16) ((u32) (((u32) * (s32 *) ((u8 *) v8) >> 0x10) * 0x50) >> 0x10) + 0x59), 0x47, 0xb);
    }
    v9 = func_0202b024(1, (void *) ((s32) data_0210be3c), -1, 9, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 4) = (s32) v9;
    func_0202b014(v9, 0x81, 0x3d, 0xc);
    if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74)) == 0) {
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 4) + 6) = -0x64;
    }
    v10 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), 1, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0x100) = (s32) v10;
    func_0202b014(v10, 0xb4, 0xb3, 0xd);
    v11 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), 0, -1, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0x104) = (s32) v11;
    func_0202b014(v11, 0x98, 0xb4, 0xc);
    v12 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 8, 0x10);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xdc) = (s32) v12;
    func_0202b014(v12, 0x74, 0x77, 2);
    v13 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 8, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xe0) = (s32) v13;
    func_0202b014(v13, 0x8e, 0x77, 2);
    v14 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 0xb, 0x10);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xe4) = (s32) v14;
    func_0202b014(v14, 0x60, 0x63, 0x16);
    v15 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 0xb, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xe8) = (s32) v15;
    func_0202b014(v15, 0xa2, 0x63, 0x16);
    v16 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 8, 0x10);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xec) = (s32) v16;
    func_0202b014(v16, 0x74, 0x54, 0x16);
    v17 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 0xb, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xf0) = (s32) v17;
    func_0202b014(v17, 0x8e, 0x54, 0x16);
    v18 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 0xd, 0x10);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xf4) = (s32) v18;
    func_0202b014(v18, 0x74, 0x6c, 0x16);
    v19 = func_0202b024(1, (void *) ((s32) &data_0210bdd4), -1, 0xd, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xf8) = (s32) v19;
    func_0202b014(v19, 0x8e, 0x6c, 0x16);
    v20 = func_0202b024(1, (void *) ((s32) data_0210bea4), 0, 0, 0);
    *(s32 *) ((u8 *) &data_0210bcb4 + 0xfc) = (s32) v20;
    *(s16 *) ((u8 *) v20 + 6) = -0x32;
}
