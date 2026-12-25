#include "main/code_0203ac18.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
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
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"
#include "main/code_0203b950.h"

struct PictureFiles gPeelEggMainFontFiles;
struct PictureFiles gPeelEggFontFiles;

struct Picture *gBeatEggSprites[0x2b];

void BeatEggAddSplash(s32 slot) {
    struct BeatEggWork *work;
    struct RandomState *randomX;
    struct RandomState *randomY;
    struct Picture *splash;
    s16 deltaY;
    s16 deltaX;
    struct RandomState *randomAnim;

    work = GetCurrentTask();
    do {
        randomX = GetRandomState();
        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
        gBeatEggSprites[slot]->mX = (u16) ((u32) ((randomX->mValue >> 0x10) * 0x8c) >> 0x10) + 0x3c;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        gBeatEggSprites[slot]->mY = (u16) ((u32) ((randomY->mValue >> 0x10) * 0x8c) >> 0x10) + 0xa;
        splash = gBeatEggSprites[slot];
        deltaX = splash->mX - 0x82;
        deltaY = splash->mY - 0x50;
    } while (deltaX * deltaX + deltaY * deltaY > work->mSplashRadius * work->mSplashRadius);
    randomAnim = GetRandomState();
    randomAnim->mValue = randomAnim->mMultiplier * randomAnim->mValue + randomAnim->mIncrement;
    SetPictureAnim(gBeatEggSprites[slot], (u16) ((u32) ((randomAnim->mValue >> 0x10) * 2) >> 0x10));
    PlaySoundEffect(0x67);
}

void BeatEggWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void PeelEggInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;
    struct PeelEggWork *work;
    s32 i;
    s32 unused;
    struct RandomState *random;
    s32 slot;

    task = GetCurrentTask();
    PeelEggLoadScreen();
    PeelEggLoad();
    cooking = GetCooking();
    gPeelEggCooking = cooking;
    cooking->mStage.mStageCount = 4;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    work = (struct PeelEggWork *) AddTask(PeelEggWaitStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PeelEggExit;
    PrintStepTitle(&gPeelEggFontFiles);
    work->mDoneCount = 0;
    work->mRoundCount = 3;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(0x7d0);
    ShowPieceCounter(0x21, work->mRoundCount);
    i = 0;
    unused = 0;
    do {
        random = GetRandomState();
        slot = i + 0x11;
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        ((s32 *) &gPeelEggSprites)[slot] = (s32) CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggSp00Files, -1,
                                                               (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10), 0);
        PlacePicture((struct Picture *) ((s32 *) &gPeelEggSprites)[slot], -0x32, 0, 7);
        gPeelEggCrumbs[i].mFalling = FALSE;
        i++;
    } while (i < 0x10);
    NopPeelEggRound();
    PeelEggCreatePictures();
    SetDisplaysOn(TRUE);
}

void PeelEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *updateCallback = PeelEggStartRound;
    }
}

void PeelEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x22; i++) {
        gPeelEggSprites.mSprites[i] = NULL;
    }
    PeelEggRelease();
}

s32 PeelEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    power = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = power;
    return power;
}

void PeelEggLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG033_sp00.NCBR", "data/tonaki/obj/MG033_sp00.NCER", "data/tonaki/obj/MG033_sp00.NANR",
          "data/tonaki/obj/MG033_sp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&pictureNames[0], &gPeelEggSp00Files);
    LoadPictureFiles(&pictureNames[1], &gPeelEggMainFontFiles);
    LoadPictureFiles(&pictureNames[2], &gPeelEggFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}
