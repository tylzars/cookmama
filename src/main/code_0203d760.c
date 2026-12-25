#include "main/code_0203d760.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203c170.h"
#include "main/code_0203cd94.h"
#include "main/code_0203cf70.h"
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
#include "main/code_0203e208.h"

struct CookingState *gPlaceOnStickCooking;
s16 gPlaceOnStickTraySpotTaken[18];
struct PlaceOnStickPictures gPlaceOnStickPictures;
struct PictureFiles gPlaceOnStickSp00Files;
struct PictureFiles gPlaceOnStickSp10Files;
s32 gCoatVariant;

u8 gPlaceOnStickBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
s16 gPlaceOnStickVariant;
struct PictureFiles gPlaceOnStickMainFontFiles;
struct PictureFiles gPlaceOnStickFontFiles;

void CoatNextIngredient(void) {
    struct CoatTurnWork *work;
    s32 ingredient;

    work = GetCurrentTask();
    ingredient = work->mIngredientIndex;
    gCoatIngredients[ingredient].mPicture->mY -= 5;
    if (gCoatIngredients[ingredient].mPicture->mY >= -0x1e) {
        return;
    }
    FreePictureAndClearPointer(&gCoatIngredients[ingredient].mPicture);
    if (ingredient == 0) {
        gCoatIngredients[ingredient].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 4, -1, 0);
        if (gCoatVariants[gCoatVariant].mIngredientCount == 2) {
            PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x42, 2);
        } else {
            PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x60, 2);
        }
    } else {
        gCoatIngredients[ingredient].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 0x24, -1, 0);
        PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x7e, 2);
    }
    if ((gCoatVariants[gCoatVariant].mIngredientCount == 2 && work->mDoneCount >= work->mDoneLimit - 1) ||
        (gCoatVariants[gCoatVariant].mIngredientCount == 1 && work->mDoneCount >= work->mDoneLimit)) {
        gCoatIngredients[ingredient].mPicture->mX = -0x32;
    }
    gCoatIngredients[ingredient].mTurnCount = 0;
    gCoatIngredients[ingredient].mTurning = 0;
    work->mRemoveRequested = TRUE;
}

void CoatWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void PlaceOnStickInit(void) {
    struct Unk02008cf8B *task;
    struct PlaceOnStickWork *work;
    s16 i;

    task = GetCurrentTask();
    gPlaceOnStickCooking = GetCooking();
    if (gPlaceOnStickCooking->mCookMode != 4) {
        gPlaceOnStickVariant = gPlaceOnStickCooking->mUnk_14 >= 2 ? 1 : gPlaceOnStickCooking->mUnk_14;
    } else {
        gPlaceOnStickVariant = 0;
    }
    gPlaceOnStickCooking->mStage.mStageCount = 3;
    PlaceOnStickLoadScreen();
    PlaceOnStickLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    PlaceOnStickPrintTitle();
    for (i = 0; i < 0x12; i++) {
        gPlaceOnStickTraySpotTaken[i] = 0;
    }
    for (i = 0; i < 0x24; i++) {
        gPlaceOnStickPieces[i].mKind = i % 3;
        gPlaceOnStickPieces[i].mStickIndex = -1;
        gPlaceOnStickPieces[i].mStackPos = -1;
        gPlaceOnStickPictures.mPictures[i + 0xc] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp10Files, gPlaceOnStickPieces[i].mKind << 1, -1, 0);
        if (i < 0xc) {
            gPlaceOnStickTraySpotTaken[i] = 1;
            gPlaceOnStickPieces[i].mTraySpot = i;
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc),
                         (s16) (i % 6 * 0x14 + 0x28), 2);
        } else {
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), -0x32, 2);
        }
    }
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    ShowPieceCounter(0x1d, 3);
    RequestNextScene(NULL);
    work = (struct PlaceOnStickWork *) AddTask(PlaceOnStickStart, 0x10);
    work->mCorrectCount = 0;
    work->mRoundCount = 0;
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PlaceOnStickExit;
    SetDisplaysOn(TRUE);
}

void PlaceOnStickExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x44; i++) {
        gPlaceOnStickPictures.mPictures[i] = NULL;
    }
    PlaceOnStickRelease();
}

s32 PlaceOnStickLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) gPlaceOnStickBgPaletteName));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PlaceOnStickLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/tonaki/obj/MG029_sp00*.NCBR", "data/tonaki/obj/MG029_sp00.NCER", 0,
          "data/tonaki/obj/MG029_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG029_sp10.NCBR", "data/tonaki/obj/MG029_sp10.NCER", 0,
          "data/tonaki/obj/MG029_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    if (gPlaceOnStickVariant == 0) {
        SetPictureFileNumber(&names[1], 0x18, 0xb);
    } else {
        SetPictureFileNumber(&names[1], 0x18, 0xa);
    }
    LoadPictureFiles(&names[0], &gPlaceOnStickSp00Files);
    LoadPictureFiles(&names[1], &gPlaceOnStickSp10Files);
    LoadPictureFiles(&names[2], &gPlaceOnStickMainFontFiles);
    LoadPictureFiles(&names[3], &gPlaceOnStickFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PlaceOnStickRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPlaceOnStickSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void PlaceOnStickStart(void) {
    struct PlaceOnStickWork *work;
    s32 i;
    s32 stick;
    s32 level;
    struct RandomState *random;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mStackedCount = 0;
    work->mHeldPieceIndex = 0;
    work->mSpareUsedCount = 0;
    if (gPlaceOnStickCooking->mCookMode == 4) {
        work->mStickCount = gPlaceOnStickCooking->mStage.mStageIndex + 1;
        if (gPlaceOnStickCooking->mStage.mStageIndex == 0) {
            work->mCorrectLimit = 7;
        } else if (gPlaceOnStickCooking->mStage.mStageIndex == 0) {
            work->mCorrectLimit = 8;
        } else {
            work->mCorrectLimit = 9;
        }
    } else {
        work->mStickCount = 1;
        work->mCorrectLimit = 3;
    }
    if (work->mStickCount > 3) {
        work->mStickCount = 3;
    }
    if (work->mStickCount > 3) {
        work->mStickCount = 3;
    }
    for (i = 0; i < 0x24; i++) {
        gPlaceOnStickPieces[i].mStickIndex = -1;
        gPlaceOnStickPieces[i].mStackPos = -1;
        gPlaceOnStickPieces[i].mSpareAdded = 0;
        gPlaceOnStickPieces[i].mSnapLatch = 0;
        gPlaceOnStickPieces[i].mTakenFromTray = 0;
        gPlaceOnStickPieces[i].mStacked = 0;
    }
    SetClockFrameCount((s16) (work->mStickCount * 0x4b0));
    SetClockState(CLOCK_RUNNING);
    for (stick = 0; stick < work->mStickCount; stick++) {
        for (level = 0; level < 4; level++) {
            work->mPlacedKinds[stick][level] = -1;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            work->mWantedKinds[stick][level] = ((random->mValue >> 0x10) * 3) >> 0x10;
        }
        work->mStackCounts[stick] = 0;
    }
    PlaceOnStickCreatePictures();
    work->mUpdateCallback = PlaceOnStickWaitStart;
}

void PlaceOnStickWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    gPlaceOnStickPictures.mPromptPicture->mY = 0xb0;
    *updateCallback = PlaceOnStickWaitTouch;
}

void PlaceOnStickPrintTitle(void) {
    PrintStepTitle(&gPlaceOnStickFontFiles);
}

void PlaceOnStickCreatePictures(void) {
    struct PlaceOnStickWork *work;
    s32 i;
    s32 stick;

    work = GetCurrentTask();
    for (i = 0; i < work->mStickCount; i++) {
        gPlaceOnStickPictures.mPictures[i + 0x3c] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp00Files, 0, -1, 0);
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x3c],
                     (s16) ((i == 0   ? 0
                             : i == 1 ? -0x3c
                                      : 0x3c) +
                            0x78),
                     0x64, 4);
    }
    for (stick = 0; stick < work->mStickCount; stick++) {
        for (i = 0; i < 4; i++) {
            gPlaceOnStickPictures.mPictures[i + 0x30 + stick * 4] = CreatePicture(
                PICTURE_KIND_3D_CELL, &gPlaceOnStickSp10Files, work->mWantedKinds[stick][i] << 1, -1, 0x8008);
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x30 + stick * 4],
                         gPlaceOnStickPictures.mPictures[stick + 0x3c]->mX, (s16) (0x78 - i * 0x14), 1);
        }
    }
    gPlaceOnStickPictures.mUnk_108 = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp00Files, 1, -1, 0);
    PlacePicture(gPlaceOnStickPictures.mUnk_108, 0xf2, 0x60, 0x14);
    gPlaceOnStickPictures.mPromptPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp00Files, 4, -1, 0);
    PlacePicture(gPlaceOnStickPictures.mPromptPicture, 0x80, 0xc8, 0xa);
}

void PlaceOnStickWaitTouch(void) {
    struct PlaceOnStickWork *work;
    struct TouchPoint *press;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if (press->mPressed != 1) {
        return;
    }
    for (i = 0; i < work->mStickCount << 2; i++) {
        FreePictureAndClearPointer(&gPlaceOnStickPictures.mPictures[i + 0x30]);
    }
    gPlaceOnStickPictures.mPromptPicture->mY = 0xc8;
    SetClockState(CLOCK_STOPPED);
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    work->mUpdateCallback = PlaceOnStickPlay;
}
