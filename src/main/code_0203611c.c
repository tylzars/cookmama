#include "main/code_0203611c.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_02033f08.h"
#include "main/code_020352f4.h"
#include "main/code_0206e6a4.h"

struct Unk020d34c4 data_0210bdd4;
struct Unk020d34c4 data_0210be3c;
struct Unk020d34c4 data_0210bea4;

void func_0203611c(void) {
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    struct Unk0210bc6c *v20;

    data_0210bcb4.mUnk_00 = func_0202b024(1, &data_0210be3c, 1, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_00, 0x81, 0x3d, 0xd);
    if (data_0210bc74->mUnk_00 == 0) {
        data_0210bcb4.mUnk_00->mUnk_06 = -0x64;
    }
    data_0210bcb4.mUnk_0c = func_0202b024(1, &data_0210bea4, -1, 2, 0);
    func_0202b014(data_0210bcb4.mUnk_0c, 0x81, 0x3d, 0x10);
    data_0210bcb4.mUnk_11c = func_0202b024(1, &data_0210bdd4, 9, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_11c, -0x32, 0x9f, 9);
    if (data_0210bc74->mUnk_00 == 0) {
        data_0210bcb4.mUnk_0c->mUnk_06 = -0x64;
    }
    data_0210bcb4.mUnk_d8 = func_0202b024(1, &data_0210bdd4, 2, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_d8, 0x81, 0x47, 0x14);
    data_0210bcb4.mUnk_08 = func_0202b024(1, &data_0210bdd4, 5, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_08, 0x80, 0x47, 0x13);
    for (v6 = 0; v6 < 6; v6++) {
        v7 = v6 + 0x30;
        ((struct Unk0210bc6c **) &data_0210bcb4)[v7] = func_0202b024(1, &data_0210bdd4, -1, 6, 0);
        v8 = func_0206eab8();
        v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
        func_0202b014(((struct Unk0210bc6c **) &data_0210bcb4)[v7],
                      (u16) (((v8->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x59, 0x47, 0xb);
    }
    data_0210bcb4.mUnk_04 = func_0202b024(1, &data_0210be3c, -1, 9, 0);
    func_0202b014(data_0210bcb4.mUnk_04, 0x81, 0x3d, 0xc);
    if (data_0210bc74->mUnk_00 == 0) {
        data_0210bcb4.mUnk_04->mUnk_06 = -0x64;
    }
    data_0210bcb4.mUnk_100 = func_0202b024(1, &data_0210bdd4, 1, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_100, 0xb4, 0xb3, 0xd);
    data_0210bcb4.mUnk_104 = func_0202b024(1, &data_0210bdd4, 0, -1, 0);
    func_0202b014(data_0210bcb4.mUnk_104, 0x98, 0xb4, 0xc);
    data_0210bcb4.mUnk_dc = func_0202b024(1, &data_0210bdd4, -1, 8, 0x10);
    func_0202b014(data_0210bcb4.mUnk_dc, 0x74, 0x77, 2);
    data_0210bcb4.mUnk_e0 = func_0202b024(1, &data_0210bdd4, -1, 8, 0);
    func_0202b014(data_0210bcb4.mUnk_e0, 0x8e, 0x77, 2);
    data_0210bcb4.mUnk_e4 = func_0202b024(1, &data_0210bdd4, -1, 0xb, 0x10);
    func_0202b014(data_0210bcb4.mUnk_e4, 0x60, 0x63, 0x16);
    data_0210bcb4.mUnk_e8 = func_0202b024(1, &data_0210bdd4, -1, 0xb, 0);
    func_0202b014(data_0210bcb4.mUnk_e8, 0xa2, 0x63, 0x16);
    data_0210bcb4.mUnk_ec = func_0202b024(1, &data_0210bdd4, -1, 8, 0x10);
    func_0202b014(data_0210bcb4.mUnk_ec, 0x74, 0x54, 0x16);
    data_0210bcb4.mUnk_f0 = func_0202b024(1, &data_0210bdd4, -1, 0xb, 0);
    func_0202b014(data_0210bcb4.mUnk_f0, 0x8e, 0x54, 0x16);
    data_0210bcb4.mUnk_f4 = func_0202b024(1, &data_0210bdd4, -1, 0xd, 0x10);
    func_0202b014(data_0210bcb4.mUnk_f4, 0x74, 0x6c, 0x16);
    data_0210bcb4.mUnk_f8 = func_0202b024(1, &data_0210bdd4, -1, 0xd, 0);
    func_0202b014(data_0210bcb4.mUnk_f8, 0x8e, 0x6c, 0x16);
    v20 = func_0202b024(1, &data_0210bea4, 0, 0, 0);
    data_0210bcb4.mUnk_fc = v20;
    v20->mUnk_06 = -0x32;
}
