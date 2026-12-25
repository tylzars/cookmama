#include "main/code_02031cc4.h"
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
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0210b584 data_0210b584;
struct Unk0210bc6c *data_0210b8ac[0x53];

struct Unk020b0604 data_020b0604[5] = {{800, 500}, {1200, 1000}, {1000, 1200}, {1000, 1500}, {1500, 2000}};
struct Unk020b0618 data_020b0618[3] = {{10, 0, 1}, {11, 1, 0}, {12, 1, 0}};
struct Unk020d3328 *data_0210b548;
struct PictureFiles data_0210b66c[5];

s32 data_0210b54c;
s16 data_0210b550[26];
s16 data_0210b874;
struct Unk020b21c4 *data_0210b87c;

void func_020327f8(void) {
    struct Unk020327f8Z *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    if (v1->mUnk_1c == 0x30) {
        (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0->mPriority = 0x26;
    }
    if (IsPictureAnimFinished((*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0) == 0) {
        return;
    }
    (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_e0->mPriority = 0x22;
    v1->mUnk_10 = 1;
}

void func_0203270c(void) {
    struct Unk0203270cZ *v1;
    struct Unk0203270cY *v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    s32 *v6;

    v1 = GetCurrentTask();
    v2 = (*(struct Unk0203270cW *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk0203270cW *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&data_0210b8ac[0x51]);
    v3 = data_0210b874;
    if (v3 != 1 && v3 != 0x16) {
        for (v4 = 0; v4 < 6; v4++) {
            v5 = func_0206eab8();
            v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
            SetPictureAnim((*(struct Unk0203270cW *) data_0210b8ac).mUnk_00[v4 + 0x39],
                           (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 3) >> 0x10) + 1);
        }
    }
    SetPictureCell((*(struct Unk0203270cW *) data_0210b8ac).mUnk_138, 0);
    v6 = v1->mUnk_24;
    *v6 = *v6 | 0x800;
    v1->mUnk_10 = 1;
}

void func_020326c0(void) {
    struct Unk02031a8cZ *v1;
    struct Unk02032598 *v2;

    v1 = GetCurrentTask();
    v2 = (*(struct Unk0210b8ac *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk0210b8ac *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&data_0210b8ac[0x51]);
    v1->mUnk_10 = 1;
}

void func_02032598(void) {
    struct Unk02032598Z *v1;
    struct Unk02032598Y *v2;
    s32 v5;
    s32 v6;

    v1 = GetCurrentTask();
    v2 = (*(struct Unk02032598V *) data_0210b8ac).mUnk_144;
    v2->mUnk_08 = v2->mUnk_08 + 4;
    if ((*(struct Unk02032598V *) data_0210b8ac).mUnk_144->mUnk_08 < 0x3f) {
        return;
    }
    for (v5 = *v1->mUnk_34 * 3; v5 < (*v1->mUnk_34 + 1) * 3; v5++) {
        v6 = v5 + 0x3f;
        (*(struct Unk02032598V *) data_0210b8ac).mUnk_00[v6] =
            CreatePicture(1, &data_0210ba60, -1, (v5 / 3 + data_0210b87c->mUnk_06) * 3 + 0xb, 0);
        (*(struct Unk02032598V *) data_0210b8ac).mUnk_00[v6]->mUnk_0a = 5;
        func_020324b4(v6);
    }
    *v1->mUnk_34 += 1;
    func_02032410((s16) *v1->mUnk_34 * 3);
    FreePictureAndClearPointer(&data_0210b8ac[0x51]);
    v1->mUnk_10 = 1;
}

void func_020324b4(s32 a0) {
    struct Unk020b21c4 *v1;
    s32 v2;
    s16 v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    u16 v6;
    u16 v7;

    v1 = data_0210b87c;
    if (v1->mUnk_04 != 2) {
        v2 = 0;
    } else {
        v2 = 0x10;
    }
    v3 = 0x20 - v1->mUnk_08;
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    data_0210b8ac[a0]->mX = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x3c) >> 0x10) + 0x63;
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    v6 = v3;
    if (v6 == 0) {
        v7 = v5->mUnk_00 >> 0x10;
    } else {
        v7 = (u32) ((v5->mUnk_00 >> 0x10) * v6) >> 0x10;
    }
    v2 = v2 + 0x3f - v3;
    data_0210b8ac[a0]->mY = v2 + v7;
}

void func_02032464(void) {
    s32 v1;

    v1 = ((struct Unk02032464Z *) GetCurrentTask())->mUnk_32;
    if (v1 == 0) {
        StopSound(0x2c);
        return;
    }
    if (v1 == 1) {
        StopSound(0x2d);
        return;
    }
    StopSound(0x2e);
}

void func_02032430(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02032410(s32 a0) {
    func_02037748(data_0210b8ac, a0, 0x3f, 0xa);
}

s32 func_020323fc(s32 a0) {
    return (u32) (a0 - 5) <= 2;
}

void func_0203233c(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_0210b548 = v2;
    v3 = v2->mUnk_14;
    if (v3 >= 3) {
        v3 = 2;
    }
    data_0210b54c = v3;
    v2->mUnk_30.mUnk_01 = 5;
    func_02032258();
    func_02032174();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    func_0206df2c();
    func_020380f0(0);
    AddTask(func_02032068, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_02032300;
    SetDisplaysOn(1);
}

void func_02032300(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x3a; v1++) {
        data_0210b584.mUnk_00[v1] = 0;
    }
    func_02032140();
}

s32 func_02032258(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_b00b.NCLR");
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02032174(void) {
    struct PictureFileNames b0[5] = {
        {{0, 0, "data/tonaki/obj/MG043_sp00*.NCBR", "data/tonaki/obj/MG043_sp00.NCER",
          "data/tonaki/obj/MG043_sp00.NANR", "data/tonaki/obj/MG043_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG043_sp10.NCBR", "data/tonaki/obj/MG043_sp10.NCER", 0,
          "data/tonaki/obj/MG043_sp10.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020379c8(&b0[0], 0x18, data_020b0618[data_0210b54c].mUnk_02);
    func_020379c8(&b0[1], 0x18, data_020b0618[data_0210b54c].mUnk_00);
    LoadPictureFiles(&b0[0], &data_0210b66c[0]);
    LoadPictureFiles(&b0[1], &data_0210b66c[1]);
    LoadPictureFiles(&b0[2], &data_0210b66c[2]);
    LoadPictureFiles(&b0[3], &data_0210b66c[3]);
    LoadPictureFiles(&b0[4], &data_0210b66c[4]);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_02032140(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = data_0210b66c;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_02032068(void) {
    struct Unk02032068Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = GetCurrentTask();
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_28 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = v2;
    for (v3 = 0; v3 < 0x1a; v3++) {
        data_0210b550[v3] = 0;
    }
    AddTask(func_02038288, 0x15);
    func_02038384(0);
    v4 = data_0210b548;
    if (v4->mUnk_16 != 4) {
        v1->mUnk_34 = 0x1f4;
        func_02038394(0x1f4);
    } else {
        v1->mUnk_34 = data_020b0604[v4->mUnk_30.mUnk_00].mUnk_02;
        func_02038394(data_020b0604[data_0210b548->mUnk_30.mUnk_00].mUnk_00);
    }
    func_02032024();
    func_02031f18();
    func_0206ce78(&v1->mUnk_2c, v1->mUnk_34);
    v1->mUnk_00 = func_02032038;
}

void func_02032038(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_02031cc4;
}

s32 func_02032024(void) {
    return func_02019b4c(&data_0210b66c[4]);
}

void func_02031f18(void) {
    s32 v9;
    struct Unk02081cc8B b4[26] = {
        {-44, -27}, {-25, -27}, {-14, -27}, {-8, -27}, {16, 19},  {4, 13},   {-20, 13}, {-56, 12}, {-62, 6},
        {-62, -6},  {-16, -13}, {-44, -7},  {-38, 5},  {-26, -7}, {-8, -5},  {10, 7},   {4, -11},  {22, -11},
        {28, 7},    {34, -5},   {52, -5},   {46, 7},   {58, 1},   {16, -24}, {24, -20}, {44, -18},
    };

    data_0210b584.mUnk_e0 = CreatePicture(1, &data_0210b66c[1], 0, -1, 1);
    PlacePicture(data_0210b584.mUnk_e0, 0x80, 0x60, 0xc);
    for (v9 = 0; v9 < 0x1a; v9++) {
        data_0210b584.mUnk_00[v9] = CreatePicture(1, &data_0210b66c[0], 3, -1, 9);
        PlacePicture(data_0210b584.mUnk_00[v9], (s16) (b4[v9].mUnk_00 + 0x80), (s16) (b4[v9].mUnk_02 + 0x60), 0xa);
        data_0210b584.mUnk_00[v9]->mAlpha = 0;
    }
    func_0206dd6c(0x80, 0x60);
}

void func_02031cc4(void) {
    struct Unk02031cc4Z *v1;
    struct Unk02031cc4Y *v2;
    s32 v3;
    struct Task *v7;
    struct Unk020d3328 *v10;
    s32 v11;
    s32 v12;

    v1 = GetCurrentTask();
    v2 = (struct Unk02031cc4Y *) func_0206e770();
    if (func_02038374() == 2) {
        if (v1->mUnk_32 > 0) {
            return;
        }
        data_0210b548->mUnk_30.mUnk_04 = 1;
        func_0203773c(2);
        v1->mUnk_00 = func_02031a8c;
        return;
    }
    for (v3 = 0; v3 < 0x1a; v3++) {
        if (IsPicturePressed(data_0210b584.mUnk_00[v3], 0) != 0 && v1->mUnk_32 < 6) {
            if ((v1->mUnk_24 & 2) == 0) {
                func_0206dc78(2);
                v1->mUnk_24 = v1->mUnk_24 | 2;
            }
            data_0210b584.mUnk_00[v1->mUnk_30 + 0x32] = CreatePicture(1, &data_0210b66c[0], -1, 0, 0);
            if (data_020b0618[data_0210b54c].mUnk_04 == 1) {
                PlacePicture(data_0210b584.mUnk_00[v1->mUnk_30 + 0x32], v2->mUnk_00, (s16) (v2->mUnk_02 + 0x34),
                             (s16) (v1->mUnk_30 + 1));
                PlaySoundEffect(0x76);
            } else {
                PlacePicture(data_0210b584.mUnk_00[v1->mUnk_30 + 0x32], (s16) ((u16) v2->mUnk_00 + 0xa),
                             (s16) (v2->mUnk_02 - 0x28), (s16) (v1->mUnk_30 + 1));
                PlaySoundEffect(0x33);
            }
            v7 = AddTask(func_02031ac0, 0x15);
            v7->mUnk_24 = 0;
            v7->mUnk_28 = 0;
            v7->mUnk_30 = v1->mUnk_30;
            v7->mUnk_2c = &v1->mUnk_2c;
            v7->mUnk_32 = v3;
            v7->mUnk_34 = &v1->mUnk_32;
            v7->mUnk_38 = v1->mUnk_34;
            v1->mUnk_30 = (v1->mUnk_30 + 1) % 6;
            v1->mUnk_32 = v1->mUnk_32 + 1;
            break;
        }
    }
    if (v1->mUnk_2c != v1->mUnk_34) {
        return;
    }
    v10 = data_0210b548;
    v11 = v10->mUnk_30.mUnk_00;
    v12 = v10->mUnk_30.mUnk_01 - 1;
    if (v12 <= v11) {
        v10->mUnk_30.mUnk_04 = 2;
    }
    func_0203773c(0);
    v1->mUnk_00 = func_02031a8c;
}
