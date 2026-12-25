#include "main/code_02072cb0.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "code_02073e2c.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_020717b0.h"
#include "main/code_02072074.h"
#include "registers.h"

struct Unk020722b8S data_020c23e8[48] = {
    {0xe, {2, 1, 0, -1, -1, -1, -1, -1}},     {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xd, {0, 1, 2, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 3, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 5, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {6, 7, 0xa, 0xb, 0xc, -1, -1, -1}}, {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0xf, {2, 3, 4, 1, 0, -1, -1, -1}},       {0x16, {1, 5, 0, 2, 4, -1, -1, -1}},
    {0x10, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x16, {1, 2, 3, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x11, {1, 0, 2, 3, -1, -1, -1, -1}},     {0x19, {1, 2, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0x19, {3, 0, 1, 2, -1, -1, -1, -1}},
    {0x12, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x13, {0, 1, -1, -1, -1, -1, -1, -1}},
    {0xa, {8, 1, 2, 9, 0xa, 0xb, 0xc, 0xd}},  {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xb, {1, 2, 3, 9, 0xa, 0xb, -1, -1}},    {0x12, {0, 1, 2, 3, 4, -1, -1, -1}},
    {0x13, {2, 1, 0, -1, -1, -1, -1, -1}},    {0xb, {0, 8, 0xa, 0xc, 6, -1, -1, -1}},
    {0x18, {3, 2, 0, 1, -1, -1, -1, -1}},     {0xc, {1, 2, -1, -1, -1, -1, -1, -1}},
    {0xd, {7, 8, 9, -1, -1, -1, -1, -1}},     {0xb, {4, 8, 0xa, 5, 6, -1, -1, -1}},
    {0xc, {3, 4, 5, 2, -1, -1, -1, -1}},      {0xf, {5, 2, 1, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x14, {0, 1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x15, {0, 1, 2, -1, -1, -1, -1, -1}},    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x17, {0, 1, 2, 3, -1, -1, -1, -1}},     {0xe, {4, 3, 1, 0, -1, -1, -1, -1}},
    {0x16, {2, 1, 0, -1, -1, -1, -1, -1}},    {0x12, {5, 0, 1, -1, -1, -1, -1, -1}}};
u8 data_020c2aa8[12] = "%02d.NCBR";
u8 data_020c2ab4[12] = "%02d.NCER";
u8 data_020c2ac0[12] = "%02d.NANR";
u8 data_020c2acc[12] = "%02d.NCLR";
u8 data_020c2ad8[12] = "%02d.NCGR";
u8 data_020c2ae4[12] = "%02d.NCER";
u8 data_020c2af0[12] = "%02d.NCLR";

void func_02073068(void) {
    func_02073e2c();
}

void func_02072f10(void) {
    struct Unk02008cf8B *v1 = func_0202f368();
    struct Unk020d3328 *v2 = func_020197fc();
    s32 v3 = v2->mUnk_14;
    s32 v4[5] = {37, 29, 10, 28, 26};

    data_02113de0 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        v3 = v4[v2->mUnk_30.mUnk_00];
    } else {
        if (v3 >= 0x30) {
            v3 = 0;
        }
        if (data_020c23e8[v3].mUnk_00 == -1) {
            v3 = 0;
        }
    }
    data_02113de8 = &data_020c23e8[v3];
    data_02113de4 = data_020c18ac[data_020c23e8[v3].mUnk_00 - 0xa];
    data_02113ddc = 0;
    func_02072e2c();
    func_02072cb0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02072ac8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02072ed4;
    v1->mUnk_14 = (s32(*)()) func_02072eb4;
    func_0202c1a0(1);
}

void func_02072ed4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = func_0202f368();
    v2 = data_02113de0;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = func_0202f834;
        data_02113de0 = 0;
    }
}

void func_02072eb4(void) {
    func_02034174();
    func_0202dd48();
    func_0202b0f0();
    func_02072c7c();
}

s32 func_02072e2c(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02072cb0(void) {
    struct Unk020226d0 v1[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG006_sp10.NCBR", "data/yama/sp/MG006_sp10.NCER", "data/yama/sp/MG006_sp10.NANR",
          "data/yama/sp/MG006_sp10.NCLR"}},
        {{2, "data/yama/obj/MG006_up10.NCGR", 0, "data/yama/obj/MG006_up10.NCER", 0, "data/yama/obj/MG006_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    OS_SPrintf((char *) &v1[1].mUnk_00.mUnk_08[0x15], (char *) data_020c2aa8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mUnk_00.mUnk_0c[0x15], (char *) data_020c2ab4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mUnk_00.mUnk_10[0x15], (char *) data_020c2ac0, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mUnk_00.mUnk_14[0x15], (char *) data_020c2acc, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mUnk_00.mUnk_04[0x16], (char *) data_020c2ad8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mUnk_00.mUnk_0c[0x16], (char *) data_020c2ae4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mUnk_00.mUnk_14[0x16], (char *) data_020c2af0, data_02113de8->mUnk_00);
    func_0202e0b8(&v1[0], &data_02113dec);
    func_0202e0b8(&v1[1], data_02113e54);
    func_0202e0b8(&v1[2], data_02113ebc);
    func_0202e0b8(&v1[3], data_02113f24);
    func_020383bc(0);
    func_0206ea34(2, data_02113f8c);
    func_0206ea34(1, data_02113ff4);
}
