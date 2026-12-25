#include "main/code_0203b950.h"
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
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203ac18.h"
#include "main/code_0203b054.h"
#include "main/code_0203c170.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0210bc6c *data_0210d364[4];

struct StageProgress *data_0210d360;

u8 data_020b7100[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles data_0210d1c0;
struct PictureFiles data_0210d228;
struct PictureFiles data_0210d290;
struct PictureFiles data_0210d2f8;

void func_0203c10c(void) {
    struct Unk0203c10cZ *v1;

    v1 = GetCurrentTask();
    if (IsPictureAnimFinished(data_0210d364[2]) == 0) {
        return;
    }
    v1->mUnk_28 = 0;
    FreePictureAndClearPointer(&data_0210d364[2]);
    FreePictureAndClearPointer(&data_0210d364[3]);
    if ((v1->mUnk_24 & SEPARATE_YOLK_DROPPED) == 0) {
        v1->mUnk_00 = func_0203c058;
        return;
    }
    func_0203be8c();
}

void func_0203c058(void) {
    struct Unk0203c058Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_34;
    if (v1->mUnk_28 <= 0x10) {
        if (v1->mUnk_28 % 4 == 0) {
            data_0210d364[v2]->mAngle -= v2 == 0 ? 0xccc : -0xccc;
            data_0210d364[v2]->mY += 4;
        }
    } else {
        v1->mUnk_28 = 0;
        data_0210d364[v2]->mAngle = 0;
        data_0210d364[v2]->mY = 0x60;
        v1->mUnk_00 = func_0203bf5c;
        return;
    }
    v1->mUnk_28++;
}

void func_0203bf5c(void) {
    struct Unk0203bf5cZ *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_34;
    v3 = v2 == 0 ? -4 : 4;
    if ((v2 == 0 && data_0210d364[v2]->mX > 0x5a) || (v2 == 1 && data_0210d364[v2]->mX < 0x96)) {
        data_0210d364[v2]->mX += v3;
        return;
    }
    data_0210d364[v2]->mX = v2 * 0x3c + 0x5a;
    v1->mUnk_34 = v1->mUnk_34 ^ 1;
    if (v1->mUnk_34 == 0) {
        ShowYaji((s16) (data_0210d364[0]->mX - 0x32), 0x7d, 0, 5);
    } else {
        ShowYaji((s16) (data_0210d364[1]->mX + 0x32), 0x7d, 0, 4);
    }
    SetYajiState(1);
    v1->mUnk_00 = SeparateYolkPlay;
}

void func_0203bf28(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    func_020380f0(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0203be8c(void) {
    struct Unk0203be8cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct StageProgress *v5;
    s32 v6;
    s32 v7;

    v1 = GetCurrentTask();
    if ((v1->mUnk_24 & SEPARATE_YOLK_DROPPED) != 0) {
        v2 = 2;
    } else {
        v3 = v1->mUnk_2c;
        v4 = v1->mUnk_30;
        v2 = v4 >= v3 ? 0 : v4 >= v3 / 2 ? 1 : 2;
    }
    if (v2 == 0) {
        v5 = data_0210d360;
        v6 = v5->mStageIndex;
        v7 = v5->mStageCount - 1;
        if (v7 <= v6) {
            v5->mOutcome = 2;
        }
    } else {
        data_0210d360->mOutcome = 1;
    }
    func_0203773c(v2);
    func_02038384(0);
    v1->mUnk_00 = func_0203bf28;
}

void func_0203bdfc(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    func_0203bd34();
    func_0203bcb0();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    func_020380f0(0);
    AddTask(func_0203bc00, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0203bdc0;
    SetDisplaysOn(1);
}

void func_0203bdc0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x2b; v1++) {
        data_0210d114[v1] = 0;
    }
    func_0203bc7c();
}

s32 func_0203bd34(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4, 0);
    LoadPaletteRange(0, 1, 5, 8, data_020b7100);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0203bcb0(void) {
    void *v1 = GetCurrentTask();
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG022_sp00.NCBR", "data/tonaki/obj/MG022_sp00.NCER", "data/tonaki/obj/MG022_sp00.NANR",
          "data/tonaki/obj/MG022_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&b0[0], &data_0210d1c0);
    LoadPictureFiles(&b0[1], &data_0210d228);
    LoadPictureFiles(&b0[2], &data_0210d290);
    LoadPictureFiles(&b0[3], &data_0210d2f8);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_0203bc7c(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210d1c0;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0203bc00(void) {
    struct Unk0203bc00Z *v1;

    v1 = GetCurrentTask();
    v1->mUnk_30 = 0;
    v1->mUnk_3c = 0x28;
    func_0203bbbc();
    func_0203b950();
    v1->mUnk_32 = 0x2bc;
    AddTask(func_02038288, 0x15);
    func_02038384(0);
    func_02038394(v1->mUnk_32);
    v1->mUnk_28 = -1;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_3a = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_00 = func_0203bbd0;
}

void func_0203bbd0(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_0203b054;
}

s32 func_0203bbbc(void) {
    return PrintStepTitle(&data_0210d2f8);
}

static inline u16 func_0203b950_inline(u16 a0) {
    struct RandomState *v1;

    v1 = GetRandomState();
    v1->mValue = v1->mMultiplier * v1->mValue + v1->mIncrement;
    if (a0 == 0) {
        return v1->mValue >> 0x10;
    }
    return ((v1->mValue >> 0x10) * a0) >> 0x10;
}

void func_0203b950(void) {
    s32 v1;

    GetCurrentTask();
    data_0210d114[0] = CreatePicture(1, &data_0210d1c0, 3, -1, 0xa);
    PlacePicture(data_0210d114[0], 0x82, 0x50, 0xc);
    data_0210d114[0]->mAlpha = 0;
    data_0210d114[1] = CreatePicture(1, &data_0210d1c0, 4, -1, 2);
    PlacePicture(data_0210d114[1], 0x82, 0x50, 0x23);
    for (v1 = 0; v1 <= 0x28; v1++) {
        data_0210d114[v1 + 2] = CreatePicture(1, &data_0210d1c0, -1, 0, 0);
        data_0210d114[v1 + 2]->mPriority = 0xb;
        SetPictureAnim(data_0210d114[v1 + 2], func_0203b950_inline(2));
        data_0210d114[v1 + 2]->mX = -0x14;
    }
    data_0210d114[0x2a] = CreatePicture(1, &data_0210d228, 0, -1, 0);
    PlacePicture(data_0210d114[0x2a], 0x82, 0x50, data_0210d114[1]->mPriority + 1);
    for (v1 = 0; v1 < 4; v1++) {
        data_0210d0f4[v1].mUnk_00 = CreatePicture(1, &data_0210d1c0, 0, -1, 0);
        data_0210d0f4[v1].mUnk_06 = 0x14;
        data_0210d0f4[v1].mUnk_04 = v1 * 0xffff / 4;
        data_0210d0f4[v1].mUnk_00->mX =
            data_0210d0f4[v1].mUnk_06 * data_0207c53c->mUnk_00[(data_0210d0f4[v1].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
            0x82;
        data_0210d0f4[v1].mUnk_00->mY =
            data_0210d0f4[v1].mUnk_06 * data_0207c53c->mUnk_00[(data_0210d0f4[v1].mUnk_04 >> 4) * 2] / 0x1000 + 0x50;
        data_0210d0f4[v1].mUnk_00->mPriority = v1 * 5 + 0xf;
    }
    ShowYaji(0x80, 0x51, 4, -1);
}
