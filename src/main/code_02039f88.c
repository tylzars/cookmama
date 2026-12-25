#include "main/code_02039f88.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02053080.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0203a200W data_020b6104[3] = {{0xf0, 0x10}, {0xf0, 0x2e}, {0xf0, 0x4c}};
struct Unk0203a200V data_020b63b0[17] = {
    {1, {6, 0, 0}},    {3, {0, 3, 7}},    {3, {3, 9, 7}},    {1, {0xb, 0, 0}},  {2, {0xd, 0xc, 0}}, {1, {7, 0, 0}},
    {1, {3, 0, 0}},    {1, {0xe, 0, 0}},  {3, {0, 9, 7}},    {3, {0, 9, 7}},    {1, {0xf, 0, 0}},   {1, {0x10, 0, 0}},
    {1, {0x11, 0, 0}}, {1, {0x13, 0, 0}}, {1, {0x12, 0, 0}}, {1, {0x14, 0, 0}}, {1, {0x15, 0, 0}}};
struct Unk020b6438 data_020b6438[22] = {
    {0x2d0, 2, {1, 4}, {4, 4}, {1, 2}, 0x18, {0, 0}, 0x54},  {0x258, 2, {1, 3}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},  {0x294, 2, {1, 6}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},  {0x1a4, 2, {1, 2}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x21c, 1, {7, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},     {0xb4, 1, {8, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},
    {0x64, 1, {9, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},      {0x168, 2, {0, 0xa}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},
    {0x168, 2, {0, 0xb}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x58},
    {0x212, 2, {0xc, 0xd}, {4, 6}, {1, 1}, 0, {0, 0}, 0x63}, {0x64, 1, {2, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x1e0, 1, {0xe, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x56},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x258, 1, {0xf, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},   {0x12c, 1, {0x10, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x320, 1, {0x11, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x5a},  {0x1e0, 1, {0x12, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x168, 1, {0x13, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},  {0x1e0, 1, {0x14, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54}};
struct Unk020d3328 *data_0210ceb0;
struct Unk0210ceb4 data_0210ceb4[0x10];
struct Unk0210cf34 data_0210cf34;
struct PictureFiles data_0210cfbc;

u8 data_020b6d2c[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct Unk020b6eac data_020b6eac[8] = {{0, -53},    {-13, 0},    {-27, -19}, {5, -24},
                                       {0x1d, -11}, {-11, 0x1f}, {8, 0x14},  {0x1d, 0x22}};
struct Unk0203aa48Y data_020b6ecc[9] = {{-14, -41},  {0xf, -37}, {-15, -22},   {-30, 0},   {3, -4},
                                        {-11, 0x19}, {0x13, -7}, {0x1f, 0x15}, {0xb, 0x2d}};
struct Unk020b6ef0 data_020b6ef0[8] = {{{0, 1, -1, 0, 0}}, {{2, 3, 4, 5, -1}}, {{0, 2, 3, -1, 0}}, {{0, 1, 2, 4, 6}},
                                       {{1, 6, 7, -1, 0}}, {{3, 5, 8, -1, 0}}, {{4, 5, 6, 7, 8}},  {{7, 8, -1, 0, 0}}};
struct PictureFiles data_0210cd10;
struct PictureFiles data_0210cd78;
struct PictureFiles data_0210cde0;

void func_0203abe4(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210cfbc;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0203aba0(void) {
    struct Unk0203aba0Z *v1;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    func_020537c4(v1->mUnk_32, 0, 0x12);
    func_020537c4(v1->mUnk_44, 0, 0x10);
    v1->mUnk_00 = func_0203a6f4;
}

void func_0203ab9c(void) {}

void func_0203aa48(void) {
    s32 v1;

    GetCurrentTask();
    data_0210cf34.mUnk_84 = CreatePicture(1, &data_0210cfbc, 0, -1, 0);
    PlacePicture(data_0210cf34.mUnk_84, 0x80, 0x60, 0xa);
    for (v1 = 0; v1 < 8; v1++) {
        data_0210cf34.mUnk_00[v1] = CreatePicture(1, &data_0210cfbc, v1 + 1, -1, 0);
        PlacePicture(data_0210cf34.mUnk_00[v1], data_020b6eac[v1].mUnk_00 + 0x80, data_020b6eac[v1].mUnk_02 + 0x60, 9);
    }
    for (v1 = 0; v1 < 9; v1++) {
        data_0210cf34.mUnk_00[v1 + 8] = CreatePicture(1, &data_0210cfbc, v1 * 3 + 0xa, -1, 0);
        PlacePicture(data_0210cf34.mUnk_00[v1 + 8], data_020b6ecc[v1].mUnk_00 + 0x80, data_020b6ecc[v1].mUnk_02 + 0x60,
                     8);
    }
}

static inline u16 func_0203a6f4_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_0203a6f4(void) {
    struct Unk0203aba0Z *v1;
    s32 v2;
    s32 v3;
    s32 v5;
    struct Unk0203a624Z *v6;

    v1 = GetCurrentTask();
    func_0206e770();
    if (func_02038374() == 2 || (data_0210ceb0->mUnk_16 != 4 && v1->mUnk_30 >= v1->mUnk_2e)) {
        func_0203a4ac();
        return;
    }
    for (v2 = 0; v2 < 9; v2++) {
        if (IsPicturePressed(data_0210cf34.mUnk_00[v2 + 8], 0) != 0 && v1->mUnk_32[v2] < 3) {
            v1->mUnk_32[v2]++;
            if (v1->mUnk_32[v2] < 3) {
                SetPictureCell(data_0210cf34.mUnk_00[v2 + 8], v2 * 3 + 0xa + v1->mUnk_32[v2]);
            } else {
                data_0210cf34.mUnk_00[v2 + 8]->mX = -0x32;
            }
            PlaySoundEffect(0x6e);
            return;
        }
    }
    if ((v1->mUnk_24 & 1) == 0) {
        for (v2 = 0; v2 < 8; v2++) {
            if (IsPicturePressed(data_0210cf34.mUnk_00[v2], 0) != 0 && v1->mUnk_44[v2] == 0) {
                v5 = 1;
                for (v3 = 0; v3 < 5; v3++) {
                    if (data_020b6ef0[v2].mUnk_00[v3] == -1) {
                        break;
                    }
                    if (v1->mUnk_32[data_020b6ef0[v2].mUnk_00[v3]] < 3) {
                        v5 = 0;
                        break;
                    }
                }
                if (v5 == 1) {
                    data_0210cf34.mUnk_00[v2]->mPriority = 6;
                    v1->mUnk_2c = v2;
                    v1->mUnk_44[v1->mUnk_2c] = 1;
                    v6 = (struct Unk0203a624Z *) AddTask(func_0203a624, 0x15);
                    v6->mUnk_24 = 6;
                    v6->mUnk_26 = v1->mUnk_2c;
                    PlaySoundEffect(0x6f);
                    for (v3 = 0; v3 < 2; v3++) {
                        PlacePicture(data_0210cf34.mUnk_00[v3 + 0x11 + v2 * 2],
                                     data_020b6eac[v2].mUnk_00 + 0x76 + func_0203a6f4_inline(0x14),
                                     data_020b6eac[v2].mUnk_02 + 0x56 + func_0203a6f4_inline(0x14), 3);
                        data_0210ceb4[v2 * 2 + v3].mUnk_00 = 1;
                        data_0210ceb4[v2 * 2 + v3].mUnk_04 = func_0203a6f4_inline(2) + 2;
                    }
                    break;
                }
            }
        }
    }
    func_0203a678();
    v5 = 1;
    for (v3 = 0; v3 < 8; v3++) {
        if (v1->mUnk_44[v3] == 0) {
            v5 = 0;
        }
    }
    if (v5 == 1) {
        v1->mUnk_00 = func_0203a518;
    }
}

void func_0203a678(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    GetCurrentTask();
    for (v1 = 0; v1 < 0x10; v1++) {
        if (data_0210ceb4[v1].mUnk_00 == 1) {
            v2 = v1 + 0x11;
            v3 = data_0210cf34.mUnk_00[v2];
            v3->mY = v3->mY + data_0210ceb4[v1].mUnk_04;
            v4 = data_0210cf34.mUnk_00[v2];
            if (v4->mY >= 0xc0) {
                v4->mY = 0xfa;
                data_0210ceb4[v1].mUnk_00 = 0;
            }
        }
    }
}

void func_0203a624(void) {
    struct Unk0203a624Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = GetCurrentTask();
    v2 = data_0210cf34.mUnk_00[v1->mUnk_26];
    v2->mY = v2->mY + v1->mUnk_24;
    v3 = data_0210cf34.mUnk_00[v1->mUnk_26];
    if (v3->mY >= 0xc0) {
        v3->mY = 0xfa;
        v1->mUnk_10 = 1;
    }
}

void func_0203a518(void) {
    struct Unk0203aba0Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    func_0203a678();
    data_0210cf34.mUnk_84->mY -= 4;
    if (data_0210cf34.mUnk_84->mY >= -0x3c) {
        return;
    }
    if (data_0210cf34.mUnk_84 != 0) {
        FreePictureAndClearPointer((struct Unk0210bc6c **) &data_0210cf34.mUnk_84);
    }
    for (v2 = 0; v2 < 8; v2++) {
        if (data_0210cf34.mUnk_00[v2] != 0) {
            FreePictureAndClearPointer((struct Unk0210bc6c **) &data_0210cf34.mUnk_00[v2]);
        }
    }
    for (v2 = 0; v2 < 9; v2++) {
        if (data_0210cf34.mUnk_00[v2 + 8] != 0) {
            FreePictureAndClearPointer((struct Unk0210bc6c **) &data_0210cf34.mUnk_00[v2 + 8]);
        }
    }
    v1->mUnk_30++;
    func_0206ce88();
    func_0203ab9c();
    if (data_0210ceb0->mUnk_16 == 4 || v1->mUnk_30 < v1->mUnk_2e) {
        func_0203aa48();
    }
    v1->mUnk_00 = func_0203aba0;
}

void func_0203a4ac(void) {
    struct Unk0203aba0Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_30;
    v3 = v2 >= v1->mUnk_2e ? 0 : v2 > 1 ? 1 : 2;
    v4 = data_0210ceb0;
    if (v4->mUnk_16 == 4) {
        v4->mUnk_30.mUnk_02 = v2;
        data_0210ceb0->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = func_0203a474;
}

void func_0203a474(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    func_0203a678();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0203a200(void) {
    s32 v3;
    s32 v4;
    s16 v2;
    struct Unk0203a200X *v5;
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    v2 = 0;
    v3 = func_020197fc()->mUnk_14;
    if (v3 >= 0x11) {
        v3 = 0x10;
    }
    data_0210cc28 = v3;
    data_0210cc2c.mUnk_00 = data_020b63b0[data_0210cc28].mUnk_00;
    for (v4 = 0; v4 < data_0210cc2c.mUnk_00; v4++) {
        data_0210cc2c.mUnk_02[v4] = data_020b63b0[data_0210cc28].mUnk_02[v4];
        if (data_0210cc2c.mUnk_02[v4] == 0 || data_0210cc2c.mUnk_02[v4] == 3) {
            data_0210cc2c.mUnk_02[v4] += func_0203a6f4_inline(3);
        }
        if (data_0210cc2c.mUnk_02[v4] == 7 || data_0210cc2c.mUnk_02[v4] == 9) {
            data_0210cc2c.mUnk_02[v4] += func_0203a6f4_inline(2);
        }
        v2 += data_020b6438[data_0210cc2c.mUnk_02[v4]].mUnk_00;
    }
    func_0203a0ec();
    func_0203a06c();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02038288, 0x15);
    func_02038384(0);
    func_02038394(v2);
    func_020380f0(0);
    v5 = (struct Unk0203a200X *) AddTask(func_0203a1d0, 0x10);
    v5->mUnk_30 = 0;
    v5->mUnk_3c = 0;
    v5->mUnk_3a = -1;
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0203a194;
    for (v4 = 0; v4 < data_0210cc2c.mUnk_00; v4++) {
        func_0206d914(v4, &data_0210cd10, data_020b6104[v4].mUnk_00, data_020b6104[v4].mUnk_02,
                      data_0210cc2c.mUnk_02[v4] + 0x1d);
    }
    func_02019b4c(&data_0210cde0);
    SetDisplaysOn(1);
}

void func_0203a1d0(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_02039f88;
}

void func_0203a194(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x1b; v1++) {
        data_0210cc3c[v1] = 0;
    }
    func_0203a038();
}

s32 func_0203a0ec(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020b6d2c);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0203a06c(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG014_ic00.NCBR", "data/tonaki/obj/MG014_ic00.NCER", "data/tonaki/obj/MG014_ic00.NANR",
          "data/tonaki/obj/MG014_ic00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&b0[0], &data_0210cca8);
    LoadPictureFiles(&b0[1], &data_0210cd10);
    LoadPictureFiles(&b0[2], &data_0210cd78);
    LoadPictureFiles(&b0[3], &data_0210cde0);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_0203a038(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210cca8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_02039f88(void) {
    struct Unk02039f88Z *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    func_0206e770();
    v2 = func_0206d7c8();
    for (v3 = 0; v3 < data_0210cc2c.mUnk_00; v3++) {
        if (v3 == v2) {
            v1->mUnk_3a = v3;
            PlaySoundEffect(0xc);
            data_0210cc20 = &data_020b6438[data_0210cc2c.mUnk_02[v3]];
            func_02039ef0();
            v1->mUnk_00 = func_02039e84;
            return;
        }
    }
    if (func_02038374() != 2) {
        return;
    }
    func_02038f70();
}
