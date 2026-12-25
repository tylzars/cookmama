#include "main/code_020365a4.h"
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
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_020352f4.h"
#include "main/code_0203611c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b4cf4 data_020b4cf4[12] = {
    {1, 15, 0, 10, 0, 1},
    {0, 6, 3, 11, 0, 0, {0}, "\x83\x5e\x83\x7d\x83\x53", "\x82\xdd\x82\xb8"},
    {1, 18, 0, 10, 0, 1, {0}, "\x82\xdf\x82\xbe\x82\xdc\x82\xe2\x82\xab"},
    {1, 11, 0, 10, 0, 1},
    {1, 17, 0, 12, 2, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 19, 0, 13, 0, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 15, 0, 15, 0, 1},
    {1, 17, 0, 14, 0, 3},
    {0, 9, 2, 16, 0, 4, {0}, "\x83\x4a\x83\x6a\x83\x5e\x83\x7d"},
    {1, 11, 0, 10, 0, 1},
    {0, 10, 1, 17, 0, 5, {0}, "\x82\xbd\x82\xcb"},
    {1, 14, 0, 10, 0, 3, {0}, "\x83\x67\x83\x7d\x83\x67\x83\x73\x83\x85\x81\x5b\x83\x8c"},
};
struct Unk020b5354 data_020b5354[12] = {
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{8, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {9, {0xc8, 0}, 0x1000}, {0, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {5, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000},   {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000},   {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {0xa, {0xc8, 0}, 0x1000},
      {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x800}, {2, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x1000},   {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800}, {3, {0xc8, 0}, 0x800},
      {4, {0xc8, 0}, 0x2000},   {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0}}},
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {6, {0xc8, 0}, 0x1000},
      {2, {0xc8, 0}, 0x2000}, {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}}};
u8 data_020b58f4[32] = "data/com/bg/MG_bg02_b00b.NCLR";
u8 data_0210bfdc[104];
u8 data_0210c044[104];

void func_02036eb8(void) {
    struct Unk0203058cZ *v1;
    struct Unk0210bc6c *v2;
    u32 v3;
    struct Unk0210bc6c *v4;

    v1 = func_0202f368();
    func_0206e764();
    if ((v1->mUnk_24 & 2) != 0) {
        v2 = data_0210c0b0.mUnk_00;
        v3 = v2->mUnk_0c;
        if (v3 != 0) {
            if (v3 >= 0x14) {
                v2->mUnk_0c = v3 - 0x14;
            } else {
                v2->mUnk_0c = 0;
            }
            v4 = data_0210c0b0.mUnk_00;
            v4->mUnk_0e = v4->mUnk_0c;
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02036b74(void) {
    s16 v7;
    s16 v8;
    s16 v9;
    s16 v10;
    s32 v6;
    s32 v11;
    s32 v5;
    s32 v4;
    s16 v2;
    s16 v3;
    struct Unk02036b74X *v1;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c - 0xc;
    v3 = v1->mUnk_2e - 0xc;
    v4 = 1;
    if (v1->mUnk_30 >= 0x168) {
        return;
    }
    for (v5 = 0; v5 < v1->mUnk_34; v5++) {
        if (data_0210c344[v5]->mUnk_06 - 2 < v2 + 2 && v2 - 2 <= data_0210c344[v5]->mUnk_06 + 2 &&
            data_0210c344[v5]->mUnk_08 - 2 < v3 + 2 && v3 - 2 <= data_0210c344[v5]->mUnk_08 + 2) {
            v4 = 0;
        }
    }
    if (v4 == 1) {
        data_0210c344[v1->mUnk_34] = func_0202b024(2, &data_0210c1a4[1], 3, -1, 8);
        data_0210c344[v1->mUnk_34]->mUnk_06 = v2;
        data_0210c344[v1->mUnk_34]->mUnk_08 = v3;
        data_0210c344[v1->mUnk_34]->mUnk_0a = 9;
        data_0210c344[v1->mUnk_34]->mUnk_1a = 0x10;
        func_0202b464((struct Unk0210c0bc *) (data_0210c344[v1->mUnk_34]), 0, 0, 0x18, 0x18);
        data_0210c344[v1->mUnk_34]->mUnk_24->mUnk_18 = 0;
        v1->mUnk_34 = v1->mUnk_34 + 1;
    }
    v1->mUnk_30 = v1->mUnk_30 + 1;
    if (v1->mUnk_30 % 0x14 == 0) {
        data_0210c0bc[v1->mUnk_38] = func_0202b024(1, &data_0210c1a4[1], -1, 1, 0);
        data_0210c0bc[v1->mUnk_38]->mUnk_06 = v1->mUnk_2c;
        data_0210c0bc[v1->mUnk_38]->mUnk_08 = v1->mUnk_2e;
        data_0210c0bc[v1->mUnk_38]->mUnk_0a = 4;
        v1->mUnk_38 = v1->mUnk_38 + 1;
    }
    for (v5 = 0; v5 < 0x10; v5++) {
        v9 = ((s16 *) data_0207c53c)[(v5 * 0xffff / 16 >> 4) * 2 + 1];
        v10 = ((s16 *) data_0207c53c)[(v5 * 0xffff / 16 >> 4) * 2];
        for (v6 = 0; v6 < 5; v6++) {
            v11 = v6 * 0x3c / 5;
            v8 = v11 * v9 / 0x1000 + 0x80;
            v7 = v11 * v10 / 0x1000 + 0x58;
            if (v1->mUnk_2c - 0xc <= v8 && v8 <= v1->mUnk_2c + 0xc && v1->mUnk_2e - 0xc <= v7 &&
                v7 <= v1->mUnk_2e + 0xc && data_0210c104[v5 + v6 * 0x10] == 0) {
                data_0210c104[v5 + v6 * 0x10] = 1;
            }
        }
    }
}

void func_020369dc(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk021139dc *v4;
    u16 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0210bc78 = &v2->mUnk_30;
    if (v2->mUnk_16 != 4) {
        v3 = v2->mUnk_14;
        if (v3 >= 0xc) {
            v3 = 0xb;
        }
        data_0210bc84 = v3;
    } else {
        do {
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0xc) >> 0x10;
            data_0210bc84 = v5;
        } while (v5 == 3 || v5 == 9 || (data_0210bc78->mUnk_00 != 0 && data_020b4cf4[v5].mUnk_04 <= 8));
    }
    v2->mUnk_30.mUnk_01 = 3;
    v6 = data_0210bc84;
    data_0210bc74 = &data_020b4cf4[v6];
    data_0210bc88 = &data_020b5354[v6];
    func_020368f4();
    func_020367f0();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020366e0, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203699c;
    func_0202c1a0(1);
}

void func_0203699c(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x48; v1++) {
        ((s32 *) &data_0210bcb4)[v1] = 0;
    }
    func_02034174();
    func_020367bc();
}

s32 func_020368f4(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b58f4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_020367f0(void) {
    struct Unk020226d0 b0[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG001_sp10.NCBR", "data/tonaki/obj/MG001_sp10.NCER", "data/tonaki/obj/MG001_sp10.NANR",
          "data/tonaki/obj/MG001_sp10.NCLR", 0, 97280}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_ic01.NCBR", "data/tonaki/obj/MG001_ic01.NCER", "data/tonaki/obj/MG001_ic01.NANR",
          "data/tonaki/obj/MG001_ic01.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_0210bc74->mUnk_08);
    func_020379c8(&b0[2], 0x18, data_0210bc74->mUnk_0a);
    func_020379c8(&b0[3], 0x18, data_0210bc74->mUnk_0c);
    func_0202e0b8(&b0[0], &data_0210bdd4);
    func_0202e0b8(&b0[1], (struct Unk020d34c4 *) data_0210be3c);
    func_0202e0b8(&b0[2], (struct Unk020d34c4 *) data_0210bea4);
    func_0202e0b8(&b0[3], (struct Unk020d34c4 *) data_0210bf0c);
    func_0202e0b8(&b0[5], (struct Unk020d34c4 *) data_0210bfdc);
    func_0202e0b8(&b0[6], (struct Unk020d34c4 *) data_0210c044);
    func_0202e0b8(&b0[4], (struct Unk020d34c4 *) data_0210bf74);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_020367bc(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210bdd4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

void func_020366e0(void) {
    struct Unk020366e0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    func_020365a4();
    func_0203611c();
    func_02034394(&data_0210bdd4, data_0210c044);
    if (data_0210bc74->mUnk_00 == 0) {
        v1->mUnk_24 = 0;
    } else {
        v1->mUnk_24 = 4;
    }
    v1->mUnk_28 = 0;
    v1->mUnk_2a = 0;
    v1->mUnk_2e = 2;
    v1->mUnk_30 = v1->mUnk_2e;
    v1->mUnk_32 = 0;
    v1->mUnk_34 = data_0210bc74->mUnk_04;
    v1->mUnk_38 = 0;
    v1->mUnk_3a = 0;
    v1->mUnk_36 = 0;
    v1->mUnk_3e = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_3c = data_0210bc78->mUnk_00 + 1;
    for (v2 = 0; v2 < 0x14; v2++) {
        data_0210bc8c[v2] = 0;
    }
    v1->mUnk_00 = (s32(*)()) func_02036698;
}

void func_02036698(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    if (data_0210bc74->mUnk_00 == 1) {
        func_0202ec14(0x28);
    }
    *v1 = (s32(*)()) func_020352f4;
}

void func_020365a4(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210c044);
    v2 = func_0202b024(4, data_0210bf74, 0, -1, 0);
    data_0210bcb4.mUnk_b8 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210bf74, 1, -1, 0);
    data_0210bcb4.mUnk_bc = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210bf74, -1, 0, 0);
    data_0210bcb4.mUnk_14 = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    data_0210bcb4.mUnk_10 = v5;
    func_0202b014(v5, 0x14, 0xa8, 0);
}
