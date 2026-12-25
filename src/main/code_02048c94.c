#include "main/code_02048c94.h"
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
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_02048438.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_0210f7d8;
struct Unk020d34c4 data_0210f840;

void func_02049594(void) {
    struct Unk02049594Z *v1;
    struct Unk0210bc6c *v2;
    s16 *v3;
    s32 *v4;

    v1 = func_0202f368();
    v2 = data_0210f8a8.mUnk_00[v1->mUnk_1c];
    v2->mUnk_08 = v2->mUnk_08 + 3;
    if (data_0210f8a8.mUnk_00[v1->mUnk_1c]->mUnk_08 < v1->mUnk_1e) {
        return;
    }
    v3 = v1->mUnk_20;
    *v3 = *v3 - 1;
    v4 = v1->mUnk_24;
    *v4 = *v4 | 4;
    data_0210f8a8.mUnk_00[v1->mUnk_1c]->mUnk_08 = v1->mUnk_1e;
    v1->mUnk_10 = 1;
}

void func_02049560(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204953c(void) {
    func_0202b284(0x2000);
    func_0202e5e0(&data_0210f968);
}

void func_020494b0(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02049408();
    func_02049388();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020492e4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02049474;
    func_0202c1a0(1);
}

void func_02049474(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x40; v1++) {
        data_0210f608[v1] = 0;
    }
    func_02049354();
}

s32 func_02049408(void) {
    s32 v1;
    struct Unk02019338 b0[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b0[0], 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02049388(void) {
    struct Unk020226d0 v1[4] = {
        {{0, 0, "data/tonaki/obj/MG062_sp00.NCBR", "data/tonaki/obj/MG062_sp00.NCER", "data/tonaki/obj/MG062_sp00.NANR",
          "data/tonaki/obj/MG062_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG062_sp10.NCBR", "data/tonaki/obj/MG062_sp10.NCER", "data/tonaki/obj/MG062_sp10.NANR",
          "data/tonaki/obj/MG062_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_0202e0b8(&v1[0], &data_0210f708);
    func_0202e0b8(&v1[1], &data_0210f770);
    func_0202e0b8(&v1[2], &data_0210f7d8);
    func_0202e0b8(&v1[3], &data_0210f840);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02049354(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210f708;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_020492e4(void) {
    struct Unk020492e4Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 0;
    v1->mUnk_52 = 0;
    func_02049288();
    func_02048c94();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0xa8c);
    func_0206d550(0x3e, 0xe);
    v1->mUnk_00 = (s32(*)()) func_0204929c;
}

void func_0204929c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202ec14(0x27);
    func_0202f564((s32(*)()) func_02048044, 0x15);
    *v1 = (s32(*)()) func_02048bd4;
}

s32 func_02049288(void) {
    return func_02019b4c(&data_0210f840);
}

void func_02048c94(void) {
    s32 v1;
    struct Unk021139dc *v2;
    u16 v3;
    struct Unk021139dc *v4;

    func_0202f368();
    data_0210f608[0] = func_0202b024(1, &data_0210f708, 0, -1, 0);
    func_0202b014(data_0210f608[0], 0x80, 0x60, 0x14);
    for (v1 = 0; v1 < 6; v1++) {
        data_0210f608[v1 + 0x3a] = func_0202b024(1, &data_0210f708, -1, 1, 0);
        v2 = func_0206eab8();
        v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
        v3 = (u32) ((v2->mUnk_00 >> 0x10) * 0xa0) >> 0x10;
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        func_0202b014(data_0210f608[v1 + 0x3a], (s16) (v3 + 0x30),
                      (s16) ((u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
    }
    for (v1 = 0; v1 < 3; v1++) {
        data_0210f608[v1 + 0x2b] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x2b], (s16) (0xa3 - v1 * 0x23), 0x38, (s16) (data_0210f608[0]->mUnk_0a - 2));
        data_0210f608[v1 + 0x1d] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x1d], (s16) (0xa3 - v1 * 0x23), 0x38,
                      (s16) (data_0210f608[v1 + 0x2b]->mUnk_0a - 2));
    }
    for (v1 = 3; v1 < 7; v1++) {
        data_0210f608[v1 + 0x2b] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x2b], (s16) (0xb4 - (v1 - 3) * 0x23), 0x48,
                      (s16) (data_0210f608[0]->mUnk_0a - 2));
        data_0210f608[v1 + 0x1d] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x1d], (s16) (0xb4 - (v1 - 3) * 0x23), 0x48,
                      (s16) (data_0210f608[v1 + 0x2b]->mUnk_0a - 2));
    }
    for (v1 = 7; v1 < 0xb; v1++) {
        data_0210f608[v1 + 0x2b] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x2b], (s16) (0xb4 - (v1 - 7) * 0x23), 0x60,
                      (s16) (data_0210f608[0]->mUnk_0a - 2));
        data_0210f608[v1 + 0x1d] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x1d], (s16) (0xb4 - (v1 - 7) * 0x23), 0x60,
                      (s16) (data_0210f608[v1 + 0x2b]->mUnk_0a - 2));
    }
    for (v1 = 0xb; v1 < 0xe; v1++) {
        data_0210f608[v1 + 0x2b] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x2b], (s16) (0xa3 - (v1 - 0xb) * 0x23), 0x70,
                      (s16) (data_0210f608[0]->mUnk_0a - 2));
        data_0210f608[v1 + 0x1d] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x1d], (s16) (0xa3 - (v1 - 0xb) * 0x23), 0x70,
                      (s16) (data_0210f608[v1 + 0x2b]->mUnk_0a - 2));
    }
    data_0210f608[0x39] = func_0202b024(1, &data_0210f770, 8, -1, 0x80);
    func_0202b014(data_0210f608[0x39], 0xbc, 0x51, 2);
    for (v1 = 0; v1 < 0xe; v1++) {
        data_0210f608[v1 + 0x1d] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        func_0202b014(data_0210f608[v1 + 0x1d], data_0210f608[v1 + 0x2b]->mUnk_06, data_0210f608[v1 + 0x2b]->mUnk_08,
                      (s16) (data_0210f608[v1 + 0x2b]->mUnk_0a - 2));
        data_0210f608[v1 + 0xf] = func_0202b024(1, &data_0210f770, 0xe, -1, 0);
        func_0202b014(data_0210f608[v1 + 0xf], data_0210f608[v1 + 0x1d]->mUnk_06, -0x32,
                      (s16) (data_0210f608[0x1d]->mUnk_0a - 2));
    }
    data_0210f608[1] = func_0202b024(1, &data_0210f708, -1, 0, 2);
    func_0202b014(data_0210f608[1], data_0210f608[0x39]->mUnk_06, (s16) (data_0210f608[0x39]->mUnk_08 - 0x28), 1);
    data_0210f608[1]->mUnk_10 = 0xbfff;
}
