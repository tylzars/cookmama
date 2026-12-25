#include "main/code_02045f20.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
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
#include "main/code_02043afc.h"
#include "main/code_020447a8.h"
#include "main/code_02045404.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gArrangePlateSp10Files;
struct PourHotWaterPictures gPourHotWaterPictures;

s16 gPourHotWaterHeights[8] = {0xc, 0x1a, 0x29, 0x35, 0x3c, 0x43, 0x45, 0};
struct PictureFiles gArrangePlateKsp02Files;
struct PictureFiles gArrangePlateMainFontFiles;
struct PictureFiles gArrangePlateFontFiles;

void PourHotWaterPlay(void) {
    struct PourHotWaterWork *work;
    s32 level;
    s32 rise;
    s32 streamY;
    s32 frames;
    s32 scale;

    work = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        PourHotWaterSetResult();
        return;
    }
    if ((work->mFlags & POUR_HOT_WATER_FLAG_POURING) == 0) {
        if (IsNearPicturePressed(gPourHotWaterPictures.mPotPicture, 0x10, 0x10) == FALSE) {
            return;
        }
        if (work->mPourFrames < 0xd2) {
            PlaySoundEffect(0x40);
        } else {
            PlaySoundEffect(0x41);
        }
        SetPictureCell(gPourHotWaterPictures.mPotPicture, 0x10);
        level = work->mLevel;
        rise = level == 0 ? 0 : gPourHotWaterHeights[level - 1];
        streamY = 0xa0 - rise;
        PlacePicture(gPourHotWaterPictures.mStreamPicture, 0x70, (s16) streamY, 9);
        PlacePicture(gPourHotWaterPictures.mSurfacePicture, 0x70, (s16) streamY, 4);
        if (work->mPourFrames >= 0xd2) {
            PlacePicture(gPourHotWaterPictures.mOverflowPicture, 0x70, 0x54, 7);
        }
        gPourHotWaterPictures.mUnk_38->mX = -0x32;
        work->mFlags = work->mFlags | POUR_HOT_WATER_FLAG_POURING;
        return;
    }
    work->mPourFrames = work->mPourFrames + 1;
    frames = work->mPourFrames;
    if (frames % 0x1e == 0 && frames <= 0xd2) {
        gPourHotWaterPictures.mPictures[work->mLevel + 3]->mAlpha = 0x10;
        work->mLevel = work->mLevel + 1;
        scale = 0x65 - gPourHotWaterHeights[work->mLevel - 1] << 0xc;
        gPourHotWaterPictures.mStreamPicture->mScaleY = scale / 0x65;
        PlacePicture(gPourHotWaterPictures.mStreamPicture, 0x70, (s16) (0xa0 - gPourHotWaterHeights[work->mLevel - 1]),
                     4);
        PlacePicture(gPourHotWaterPictures.mSurfacePicture, 0x70, (s16) (0xa0 - gPourHotWaterHeights[work->mLevel - 1]),
                     4);
        if (work->mPourFrames >= 0xd2) {
            StopSound(0x40);
            PlaySoundEffect(0x41);
            PlacePicture(gPourHotWaterPictures.mOverflowPicture, 0x70, 0x54, 7);
        }
    }
    if (IsNearPicturePressed(gPourHotWaterPictures.mPotPicture, 0x10, 0x10) == FALSE) {
        return;
    }
    if (work->mPourFrames < 0xd2) {
        StopSound(0x40);
    } else {
        StopSound(0x41);
    }
    gPourHotWaterPictures.mStreamPicture->mX = -0x32;
    SetPictureCell(gPourHotWaterPictures.mPotPicture, 0xf);
    gPourHotWaterPictures.mSurfacePicture->mX = -0x64;
    gPourHotWaterPictures.mOverflowPicture->mX = -0x64;
    PlacePicture(gPourHotWaterPictures.mUnk_38, 0x62, 0x19, 6);
    work->mFlags = work->mFlags & (0xffff & ~POUR_HOT_WATER_FLAG_POURING);
}

void PourHotWaterSetResult(void) {
    struct PourHotWaterWork *work;
    s32 level;
    s32 result;
    s32 goal;

    work = GetCurrentTask();
    level = work->mLevel;
    if (level >= 7) {
        result = 2;
    } else {
        goal = work->mGoalLevel;
        result = level <= goal - 4 || goal + 4 <= level ? 2 : level <= goal - 1 || goal + 1 <= level;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PourHotWaterWaitEnd;
}

void PourHotWaterWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void ArrangePlateInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;
    s32 i;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    for (i = 0; i < 0x1d; i++) {
        gArrangePlatePictures.mFoodPictures[i] = NULL;
    }
    variant = cooking->mUnk_14;
    if (variant >= 9) {
        variant = 8;
    }
    gArrangePlateVariant = variant;
    ArrangePlateLoadScreen();
    ArrangePlateLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(ArrangePlateStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = ArrangePlateExit;
    SetDisplaysOn(1);
}

void ArrangePlateExit(void) {
    s32 fileIndex;
    struct PictureFiles *allFiles;
    s32 j;
    struct CookingState *cooking;
    struct PictureFiles *files;

    cooking = GetCooking();
    DeleteAllTexts();
    if (cooking->mCookMode == 1) {
        FreePicturesOfKind(PICTURE_KIND_SUB);
        FreePicturesWithoutFlags(0x2000);
        files = &gArrangePlateKsp02Files;
        fileIndex = 0;
        do {
            if (fileIndex != 1) {
                ReleasePictureFiles(files);
            }
            fileIndex++;
            files++;
        } while (fileIndex < 4);
        cooking->mExitCallback = ArrangePlateReleaseFood;
        return;
    }
    FreeAllPictures();
    allFiles = &gArrangePlateKsp02Files;
    j = 0;
    do {
        ReleasePictureFiles(allFiles);
        j++;
        allFiles++;
    } while (j < 4);
}

s32 ArrangePlateLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], 0);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void ArrangePlateLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG056_sp10*.NCBR", "data/tonaki/obj/MG056_sp10.NCER",
          "data/tonaki/obj/MG056_sp10.NANR", "data/tonaki/obj/MG056_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[1], 0x18, gArrangePlateVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gArrangePlateKsp02Files);
    LoadPictureFiles(&pictureNames[1], &gArrangePlateSp10Files);
    LoadPictureFiles(&pictureNames[2], &gArrangePlateMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gArrangePlateFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void ArrangePlateStart(void) {
    struct Unk0204654cY *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mToggleTimer = 0;
    work->mButtonTimer = 0;
    work->mFoodCount = 0;
    work->mStandingCount = 0;
    ArrangePlatePrintTitle();
    ArrangePlateCreatePictures();
    for (i = 0; i < 0x14; i++) {
        gArrangePlateFoodOrder[i] = -1;
        work->mFoodUsed[i] = FALSE;
    }
    *(void (**)()) work = ArrangePlateWaitStart;
}

void ArrangePlateWaitStart(void) {
    s32 i;
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        ShowKeptButton(i, &gArrangePlateSp10Files, 0xf0 - (i / 6 << 5), 0xb0 - (i % 6 << 5), i + 3);
    }
    ShowKeptButton(7, &gArrangePlateSp10Files, 0xd0, 0x10, 0);
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        ShowKeptButton(6, &gArrangePlateSp10Files, 0xd0, 0x30, 9);
    }
    ShowKeptButton(8, &gArrangePlateSp10Files, 0x10, 0x10, 0xa);
    *work = ArrangePlatePlay;
}

s32 ArrangePlatePrintTitle(void) {
    return PrintStepTitle(&gArrangePlateFontFiles);
}

void ArrangePlateCreatePictures(void) {
    struct Picture *backPicture;
    struct Picture *singlePiece;
    s32 i;
    struct Picture *finishPicture;
    void *removeModePicture;

    GetCurrentTask();
    backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateKsp02Files, 0, -1, 0x1000);
    gArrangePlatePictures.mUnk_68 = backPicture;
    PlacePicture(backPicture, 0x80, 0x60, 0x32);
    singlePiece = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateSp10Files, 0xb, -1, 0x2000);
    gArrangePlatePictures.mSinglePiecePicture = singlePiece;
    PlacePicture(singlePiece, -0x64, 0xb0, 0x30);
    for (i = 0; i < 0x14; i++) {
        gArrangePlatePictures.mFoodPictures[i] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateSp10Files, 0xe, -1, 0x2000);
        PlacePicture(gArrangePlatePictures.mFoodPictures[i], -0x64, 0xb0, 0x30);
    }
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < 5; i++) {
            gArrangePlatePictures.mFoodPictures[i + 0x15] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateSp10Files, 0x14, -1, 0x2000);
            PlacePicture(gArrangePlatePictures.mFoodPictures[i + 0x15], -0x64, 0xb0, 0x30);
        }
    }
    finishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateSp10Files, 0x15, -1, 0x1000);
    gArrangePlatePictures.mFinishPicture = finishPicture;
    PlacePicture(finishPicture, 0x1e, 0xa0, 0x30);
    removeModePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateSp10Files, 0x17, -1, 0);
    gArrangePlatePictures.mRemoveModePicture = removeModePicture;
    PlacePicture(removeModePicture, 0x80, 0x83, 2);
}

void ArrangePlatePlay(void) {
    struct ArrangePlateWork *work;
    s32 result;
    s32 toggleTimer;
    s32 buttonTimer;
    s32 button;
    s32 flags;
    s32 i;
    s32 j;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    if (IsPicturePressed(gArrangePlatePictures.mFinishPicture, FALSE) != FALSE) {
        PlaySoundEffect(1);
        SetPictureCell(gArrangePlatePictures.mFinishPicture, 0x16);
        result = (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) != 0 ? 0 : 2;
        RecordStepResultWrapper(result);
        work->mUpdateCallback = ArrangePlateWaitEnd;
        return;
    }
    toggleTimer = work->mToggleTimer;
    if (toggleTimer > 0) {
        work->mToggleTimer = toggleTimer - 1;
    }
    buttonTimer = work->mButtonTimer;
    if (buttonTimer > 0) {
        work->mButtonTimer = buttonTimer - 1;
    }
    if (work->mButtonTimer == 1) {
        if ((work->mFlags & ARRANGE_PLATE_FLAG_REMOVE_MODE) != 0) {
            ShowKeptButton(8, &gArrangePlateSp10Files, 0x10, 0x10, 0x18);
        } else {
            ShowKeptButton(8, &gArrangePlateSp10Files, 0x10, 0x10, 0xa);
        }
    }
    button = GetAndClosePressedButton();
    if (button == 8 && work->mButtonTimer == 0) {
        flags = work->mFlags;
        if ((flags & ARRANGE_PLATE_FLAG_REMOVE_MODE) == 0) {
            if (work->mStandingCount + work->mFoodCount <= 0 && (flags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                PlaySoundEffect(4);
            } else {
                CloseButton(8);
                work->mButtonTimer = 0x24;
                work->mToggleTimer = 0x23;
                PlaySoundEffect(0x15);
                gArrangePlatePictures.mRemoveModePicture->mY = 0x60;
                work->mFlags = work->mFlags | ARRANGE_PLATE_FLAG_REMOVE_MODE;
                if ((work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                    CloseButton(7);
                }
                if ((work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
                    for (j = 0; j < 6; j++) {
                        CloseButton(j);
                    }
                }
                if (work->mStandingCount < 5 && gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
                    CloseButton(6);
                }
            }
        } else if (work->mToggleTimer == 0) {
            CloseButton(8);
            gArrangePlatePictures.mRemoveModePicture->mY = 0x83;
            PlaySoundEffect(0x15);
            work->mButtonTimer = 0x24;
            work->mFlags = work->mFlags & (0xffff & ~ARRANGE_PLATE_FLAG_REMOVE_MODE);
            if ((work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
                for (i = 0; i < 6; i++) {
                    ShowKeptButton(i, &gArrangePlateSp10Files, 0xf0 - (i / 6 << 5), 0xb0 - (i % 6 << 5), i + 3);
                }
            }
            if ((work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                ShowKeptButton(7, &gArrangePlateSp10Files, 0xd0, 0x10, 0);
            }
            if (work->mStandingCount < 5 && gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
                ShowKeptButton(6, &gArrangePlateSp10Files, 0xd0, 0x30, 9);
            }
        }
    }
    if ((work->mFlags & ARRANGE_PLATE_FLAG_REMOVE_MODE) == 0) {
        ArrangePlatePlayAdd(button);
        return;
    }
    ArrangePlatePlayRemove();
}
