#include "main/code_02039334.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b6648 data_020b6648[21] = {
    {2,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -20}},
     {0, 0, 0x19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -12}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {1},
     {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 0, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {2},
     {3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {8,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0x18, 0, 0, 0, 8,    0,    0, 0, 0xf8, 0xff, 0, 0, 0xe8, 0xff, 0, 0, 0xd8, 0xff,
      0,    0, 0, 0, 0xf0, 0xff, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0,    0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-64, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {6,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x48, 0}},
     {0x30, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0xe8, 0xff, 0, 0, 0xd0, 0xff,
      0,    0, 0, 0, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {7,
     {2},
     {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x20, 0, 0,    0,    0x10, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xe0, 0xff,
      0,    0, 0xd0, 0xff, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {9,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x42, 0}},
     {0x32, 0, 0,    0,    0x23, 0, 0,    0,    0x14, 0, 0,    0,    3, 0, 0, 0, 0xf6, 0xff,
      0,    0, 0xe4, 0xff, 0,    0, 0xd4, 0xff, 0,    0, 0xc4, 0xff, 0, 0, 0, 0, 0,    0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0xa,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-16, -16}},
     {0x10, 0, 0xf8, 0xff, 0xec, 0xff, 0,    0, 0x14, 0, 0,    0,    0xe7, 0xff, 0xf8, 0xff, 0x17, 0,
      8,    0, 0xec, 0xff, 0x14, 0,    0x14, 0, 0x14, 0, 0xf0, 0xff, 0x18, 0,    0xc,  0,    0x18, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0, 0, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x20, 0}},
     {8, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}},
    {5,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x10, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0,    0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}}};

struct PictureFiles data_0210cca8;

void func_02039ef0(void) {
    struct PictureFileNames *v1;
    struct Unk02039ef0Y *v2;

    v2 = GetCurrentTask();
    {
        struct PictureFileNames b4 = {{1, "data/tonaki/obj/MG014_sp12.NCGR", 0, "data/tonaki/obj/MG014_sp12.NCER",
                                       "data/tonaki/obj/MG014_sp12.NANR", "data/tonaki/obj/MG014_sp12.NCLR"}};

        v1 = &b4;
        func_020379c8(v1, 0x18, data_0210cc2c.mUnk_02[v2->mUnk_3a] + 0xc);
        LoadPictureFiles(&b4, &data_0210ce48);
        LoadPaletteRange(1, 1, 0, 5, b4.mSource.mPaletteName);
        LoadFontPalette(3);
    }
}

void func_02039e84(void) {
    struct Unk02039e84Z *v1;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    data_0210cc24 = &data_020b6648[(s16) data_0210cc20->mUnk_04[v1->mUnk_30]];
    func_02039cfc();
    func_02039ad4();
    v1->mUnk_00 = func_02039d00;
}

void func_02039d00(void) {
    struct Unk02039d00Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    u32 v5;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    for (v2 = 0; v2 < data_0210cc24->mUnk_00; v2++) {
        v3 = v2 + 2;
        data_0210cc3c[v3] = CreatePicture(1, &data_0210cca8, -1, 0, 8);
        SetPictureAnim(data_0210cc3c[v3], data_0210cc24->mUnk_04[v2]);
        PlacePicture(data_0210cc3c[v3], data_0210cc3c[v1->mUnk_34]->mX + data_0210cc24->mUnk_2c[v2].mUnk_00,
                     data_0210cc3c[v1->mUnk_34]->mY + data_0210cc24->mUnk_2c[v2].mUnk_02, 1);
        data_0210cc3c[v3]->mAlpha = 0;
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        v5 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = v5 | 0x2000;
        v5 = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = v5 | 0x20;
    }
    func_02038e60(data_0210cc24->mUnk_04[0]);
    v1->mUnk_2c = 0;
    v1->mUnk_00 = func_02039550;
}

s32 func_02039cfc(s32 a0) {
    return a0;
}

void func_02039ad4(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    u32 v5;

    v1 = GetCurrentTask();
    v3 = data_0210cc20->mUnk_0c[v1->mUnk_30] == 1 ? 0 : data_0210cc20->mUnk_10;
    for (v2 = 0; v2 < data_0210cc20->mUnk_0c[v1->mUnk_30]; v2++) {
        if (data_0210cc28 != 0xe) {
            v4 = v2 + 0xc;
            data_0210cc3c[v4] = CreatePicture(3, &data_0210ce48, data_0210cc20->mUnk_08[v1->mUnk_30] + 1, -1, 0);
            PlacePicture(data_0210cc3c[v4], 0x80 - v3 + v2 * v3 * 2, 0x5a, 1);
            SetPictureWindowMode(data_0210cc3c[v4]);
        }
        data_0210cc3c[v2] = CreatePicture(3, &data_0210ce48, data_0210cc20->mUnk_08[v1->mUnk_30], -1, 0);
        PlacePicture(data_0210cc3c[v2], 0x80 - v3 + v2 * v3 * 2, 0x5a, 2);
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        v5 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = v5 | 0x2000;
        v5 = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = v5 | 0x20;
        return;
    }
    for (v2 = 0; v2 < 0xa; v2++) {
        v4 = v2 + 0xe;
        data_0210cc3c[v4] = CreatePicture(3, &data_0210ce48, v2 + 6, -1, 0);
        PlacePicture(data_0210cc3c[v4], 0x80, 0x5a, 2);
    }
}

void func_02039550(void) {
    struct Unk02039550Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Task *v8;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = v1->mUnk_28 % data_0210cc24->mUnk_00 + 2;
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    if ((v1->mUnk_24 & 0x80) == 0 && v2->mUnk_04 == 1 && data_0210cc34.mUnk_02 <= v2->mUnk_02 &&
        v2->mUnk_02 <= data_0210cc34.mUnk_06 && data_0210cc34.mUnk_00 <= v2->mUnk_00 &&
        v2->mUnk_00 <= data_0210cc34.mUnk_04) {
        v1->mUnk_24 |= 0x80;
        v1->mUnk_36 = v3->mUnk_00;
        v1->mUnk_38 = v3->mUnk_02;
    }
    if (v2->mUnk_04 != 1) {
        if ((v1->mUnk_24 & 0x80) != 0) {
            v1->mUnk_24 &= 0xff7f;
        }
        if ((v1->mUnk_24 & 4) != 0) {
            v1->mUnk_24 &= 0xfffb;
        }
        if ((v1->mUnk_24 & 8) != 0) {
            v1->mUnk_24 &= 0xfff7;
        }
    } else {
        v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00];
        if (v6 == 0) {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210cc34.mUnk_04) {
                if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            } else {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            }
        } else if (v6 == 1 || v6 == 4) {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_02 <= v2->mUnk_02 && v2->mUnk_02 <= data_0210cc34.mUnk_06) {
                if (v2->mUnk_00 < data_0210cc34.mUnk_00 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_00 > data_0210cc34.mUnk_04 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            } else {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            }
        } else {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210cc34.mUnk_04) {
                if (v2->mUnk_00 == v1->mUnk_36 && v2->mUnk_02 == v1->mUnk_38) {
                    v4 = 1;
                } else {
                    v6 = v6 == 2 ? 0 : 3;
                    v7 = FX_Atan2Idx((s16) (v2->mUnk_00 - v1->mUnk_36), (s16) (v2->mUnk_02 - v1->mUnk_38));
                    if ((v6 - 1) * 0xffff / 8 <= v7 && v7 <= (v6 + 1) * 0xffff / 8) {
                        v4 = 1;
                    } else {
                        v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00] == 2 ? 4 : 7;
                        if ((v6 - 1) * 0xffff / 8 <= v7 && v7 <= (v6 + 1) * 0xffff / 8) {
                            v4 = 1;
                        }
                    }
                }
                v1->mUnk_36 = v2->mUnk_00;
                v1->mUnk_38 = v2->mUnk_02;
            }
            if (v4 == 0) {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            } else {
                if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            }
        }
    }
    if ((v1->mUnk_24 & 4) == 0 || (v1->mUnk_24 & 8) == 0) {
        return;
    }
    PlaySoundEffect(data_0210cc20->mUnk_14);
    data_0210cc3c[v5]->mAlpha = 0x1f;
    v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00];
    SetPictureAnim(data_0210cc3c[v5], v6 != 4 ? v6 + 5 : 6);
    v1->mUnk_28++;
    v1->mUnk_24 &= 0xfffb;
    v1->mUnk_24 &= 0xfff7;
    v1->mUnk_24 &= 0xff7f;
    v1->mUnk_2c = 0;
    if (v1->mUnk_28 % data_0210cc24->mUnk_00 == 0) {
        v1->mUnk_00 = func_02039334;
        return;
    }
    if (data_0210cc28 != 0xe) {
        v8 = AddTask(func_02039430, 0x15);
        v8->mUnk_1c = &v1->mUnk_28;
        v8->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_28;
        v8->mUnk_24 = 0;
    } else {
        SetPictureAnim(data_0210cc3c[v1->mUnk_28 + 0xd], v1->mUnk_28 - 1);
    }
    func_02038e60(data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00]);
}

void func_02039430(void) {
    struct Unk02039430Z *v1;
    s16 v6;
    s16 v7;
    s32 v3;
    s32 v9;

    v1 = GetCurrentTask();
    v3 = (v1->mUnk_20 - 1) % data_0210cc24->mUnk_00 + 2;
    if (*v1->mUnk_1c % data_0210cc24->mUnk_00 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    if (v1->mUnk_24 < 0x14) {
        v1->mUnk_24++;
        if (v1->mUnk_24 != 0x14) {
            return;
        }
        v6 = data_0210cc3c[v3]->mX;
        v7 = data_0210cc3c[v3]->mY;
        FreePictureAndClearPointer((&data_0210cc3c[v3]));
        data_0210cc3c[v3] = CreatePicture(3, &data_0210ce48, 0, -1, 0);
        v9 = data_0210cc24->mUnk_04[(v1->mUnk_20 - 1) % data_0210cc24->mUnk_00];
        if (v9 == 4) {
            v9 = 1;
        }
        SetPictureCell(data_0210cc3c[v3], v9);
        PlacePicture(data_0210cc3c[v3], v6, v7, 1);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_02039334(void) {
    s32 v2;
    struct Unk02039284Z *v1;
    s32 v4;
    s32 v6;
    s32 v3;
    s32 v5;

    v1 = GetCurrentTask();
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
        v2 = data_0210cc24->mUnk_00;
        v3 = (v1->mUnk_28 - 1) / v2;
        v4 = 0;
        if (v2 - 1 > 0) {
            do {
                v5 = v4 + 2;
                if (data_0210cc3c[v5]) {
                    FreePictureAndClearPointer((&data_0210cc3c[v5]));
                }
                v4++;
            } while (v4 < data_0210cc24->mUnk_00 - 1);
        }
        SetPictureAnim(data_0210cc3c[v3], v1->mUnk_30);
        FreePictureAndClearPointer((&data_0210cc3c[v3 + 0xc]));
    } else {
        v6 = v1->mUnk_28;
        SetPictureAnim(data_0210cc3c[v6 + 0xd], v6 - 1);
    }
    v1->mUnk_2c = 0;
    func_02038384(0);
    v1->mUnk_00 = func_02039284;
}
