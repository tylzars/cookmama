#include "main/code_0203ac18.h"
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
#include "main/code_02039f88.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210d024;
struct PictureFiles data_0210d08c;

struct Unk0210bc6c *data_0210d114[0x2b];

void func_0203af38(s32 a0) {
    struct Unk0203af38Z *v1;
    struct RandomState *v3;
    struct RandomState *v4;
    struct Unk0210bc6c *v5;
    s16 v7;
    s16 v8;
    struct RandomState *v9;

    v1 = GetCurrentTask();
    do {
        v3 = GetRandomState();
        v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
        data_0210d114[a0]->mX = (u16) ((u32) ((v3->mValue >> 0x10) * 0x8c) >> 0x10) + 0x3c;
        v4 = GetRandomState();
        v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
        data_0210d114[a0]->mY = (u16) ((u32) ((v4->mValue >> 0x10) * 0x8c) >> 0x10) + 0xa;
        v5 = data_0210d114[a0];
        v8 = v5->mX - 0x82;
        v7 = v5->mY - 0x50;
    } while (v8 * v8 + v7 * v7 > v1->mUnk_3c * v1->mUnk_3c);
    v9 = GetRandomState();
    v9->mValue = v9->mMultiplier * v9->mValue + v9->mIncrement;
    SetPictureAnim(data_0210d114[a0], (u16) ((u32) ((v9->mValue >> 0x10) * 2) >> 0x10));
    PlaySoundEffect(0x67);
}

void func_0203af04(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    func_020380f0(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0203ad5c(void) {
    struct Unk02008cf8B *v1;
    struct CookingState *v2;
    struct Unk0203ad5cX *v3;
    s32 v4;
    s32 v5;
    struct RandomState *v6;
    s32 v7;

    v1 = GetCurrentTask();
    func_0203ac90();
    func_0203ac18();
    v2 = GetCooking();
    data_0210ceb0 = v2;
    v2->mStage.mStageCount = 4;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    func_020380f0(0);
    v3 = (struct Unk0203ad5cX *) AddTask(func_0203ad38, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0203acfc;
    PrintStepTitle(&data_0210d08c);
    v3->mUnk_30 = 0;
    v3->mUnk_2e = 3;
    AddTask(func_02038288, 0x15);
    func_02038384(1);
    func_02038394(0x7d0);
    func_0206d550(0x21, v3->mUnk_2e);
    v4 = 0;
    v5 = 0;
    do {
        v6 = GetRandomState();
        v7 = v4 + 0x11;
        v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
        ((s32 *) &data_0210cf34)[v7] =
            (s32) CreatePicture(1, &data_0210cfbc, -1, (u16) ((u32) ((v6->mValue >> 0x10) * 2) >> 0x10), 0);
        PlacePicture((struct Unk0210bc6c *) ((s32 *) &data_0210cf34)[v7], -0x32, 0, 7);
        data_0210ceb4[v4].mUnk_00 = 0;
        v4++;
    } while (v4 < 0x10);
    func_0203ab9c();
    func_0203aa48();
    SetDisplaysOn(1);
}

void func_0203ad38(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *v1 = func_0203aba0;
    }
}

void func_0203acfc(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x22; v1++) {
        data_0210cf34.mUnk_00[v1] = 0;
    }
    func_0203abe4();
}

s32 func_0203ac90(void) {
    s32 v1;
    struct BackgroundFileNames b0 = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b0, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

void func_0203ac18(void) {
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/tonaki/obj/MG033_sp00.NCBR", "data/tonaki/obj/MG033_sp00.NCER", "data/tonaki/obj/MG033_sp00.NANR",
          "data/tonaki/obj/MG033_sp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&b0[0], &data_0210cfbc);
    LoadPictureFiles(&b0[1], &data_0210d024);
    LoadPictureFiles(&b0[2], &data_0210d08c);
    func_020383bc(0);
    LoadFontPalette(3);
}
