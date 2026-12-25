#include "main/code_0201d884.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d068.h"
#include "main/code_020222d8.h"
#include "main/code_020263d4.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 gInfoU01Oj000NclrName[40] = "data/is/menu/obj/info_U01_oj000.NCLR";
void (*gResultNextScene)();
struct PictureFiles gResultInfoD02Files;
struct PictureFiles gResultSteamFiles[2];
s32 gIntroPlaying;

void AdvanceIntroWait(void) {
    struct CookingState *cooking;
    void (**task)();

    cooking = GetCooking();
    task = GetCurrentTask();
    if (cooking->mUnk_1c != 0) {
        return;
    }
    SetIntroPlaying(TRUE);
    *task = AdvanceIntro;
}

void AdvanceIntro(void) {
    struct CookingState *cooking;
    struct IntroWork *work;
    struct Picture *flat;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 hideFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 image;
    struct RandomState *random;

    GetPressedTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            StopMusic();
            SetPictureAnimsPaused(PICTURE_KIND_SUB, 1);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, 1);
            SetTasksPaused(1);
            work->mState = work->mState + 1;
            work->mImageIndex = 0;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, GetMess02Files(), work->mImageIndex, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 0);
            work->mPicture->mScaleY = 0;
            flat = work->mPicture;
            flat->mScaleX = flat->mScaleY;
            work->mState = work->mState + 1;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            PlaySoundEffect(0xd);
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames < 9) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 4:
            work->mStateFrames = work->mStateFrames + 1;
            hideFrames = work->mStateFrames;
            if (hideFrames <= 4) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (hideFrames <= 0xb) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mImageIndex = work->mImageIndex + 1;
            image = work->mImageIndex;
            if (image > 2) {
                work->mState = work->mState + 1;
            } else {
                work->mPicture->mImageIndex = image;
                work->mState = 2;
            }
            break;
        case 5:
            FreePictureAndClearPointer((&work->mPicture));
            SetPictureAnimsPaused(PICTURE_KIND_SUB, 0);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, 0);
            SetTasksPaused(0);
            if (cooking->mCookMode == 4) {
                PlayMusic(2);
            } else {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                PlayMusic((u16) ((u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10) + 3));
            }
            work->mRemoveRequested = TRUE;
            work->mState = 0x63;
            SetIntroPlaying(FALSE);
            break;
        case 0x63:
            break;
    }
}

BOOL IsIntroPlaying(void) {
    return gIntroPlaying;
}

void SetIntroPlaying(s32 playing) {
    gIntroPlaying = playing;
}

void ResultInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gResultNextScene = NULL;
    ResultInitDisplay();
    ResultLoadBg();
    ResultLoad();
    if (GetCooking()->mCookMode == 3) {
        ResultLoadFood();
    }
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceResult, 0x10);
    task->mUnk_00 = ResultUpdate;
    task->mUnk_14 = ResultExit;
    SetDisplaysOn(1);
    PlayMusic(7);
}

void ResultUpdate(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    if (gResultNextScene == NULL) {
        return;
    }
    StopMusic();
    task->mUnk_1c = gResultNextScene;
    task->mUnk_00 = FadeOutToNextScene;
}

void ResultExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;
    void (*exitCallback)();
    struct CookingState *cooking;

    cooking = GetCooking();
    exitCallback = cooking->mExitCallback;
    if (exitCallback != NULL) {
        exitCallback();
        cooking->mExitCallback = NULL;
    }
    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = &gResultFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 7);
    ReleasePictureFiles(&gResultFoodFiles);
}

s32 ResultInitDisplay(void) {
    s32 power;

    if (GetCooking()->mExitCallback == NULL) {
        ResetDisplayAndVramPools();
        InitDisplayAndVramPools();
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1800;
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 7, 0xc);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void ResultLoadBg(void) {
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/is/food/bg/menu_000a.NCGR", "data/is/food/bg/menu_000a.NCLR", "data/is/food/bg/menu_000a.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/food/bg/menu_000b.NCGR", "data/is/food/bg/menu_000b.NCLR", "data/is/food/bg/menu_000b.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/menu/bg/info_U02_bg00*.NCGR", "data/is/menu/bg/info_U02_bg000.NCLR",
          "data/is/menu/bg/info_U02_bg000.NSCR"},
         0,
         0,
         1},
    };

    if (GetCooking()->mCookMode == 1) {
        SetRecipeBgFileNumber(&backgrounds[0]);
        LoadBackground(&backgrounds[0], NULL);
    } else {
        SetBgFileNumberOfRecipe(&backgrounds[1], GetCooking()->mMixRecipeId);
        LoadBackground(&backgrounds[1], NULL);
    }
    *(vu16 *) HW_BG_PLTT = 0x7fdc;
    LoadBackground(&backgrounds[2], NULL);
}

void ResultLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D02_oj00*.NCBR", "data/is/menu/obj/info_D02_oj000.NCER",
          "data/is/menu/obj/info_D02_oj000.NANR", "data/is/menu/obj/info_D02_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/MG_steam.NCBR", "data/is/menu/obj/MG_steam.NCER", "data/is/menu/obj/MG_steam.NANR",
          "data/is/menu/obj/MG_steam.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR", "data/is/menu/obj/info_U02_oj00.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj000.NCER",
          "data/is/menu/obj/info_U01_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (fileIndex = 0; fileIndex < 7; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &(&gResultFiles)[fileIndex]);
    }
    LoadPaletteRange(1, 2, 0, 3, gInfoU01Oj000NclrName);
    LoadFontPalette(3);
}

void ResultLoadFood(void) {
    struct PictureFileNames fileNames[2] = {
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
    };

    if (SetPictureFileNumberOfRecipe(&fileNames[0], GetCooking()->mRecipeId) != 0) {
        LoadPictureFiles(&fileNames[0], &gResultFoodFiles);
        return;
    }
    LoadPictureFiles(&fileNames[1], &gResultFoodFiles);
}

void AdvanceResult(void) {
    struct TouchPoint *touch;
    struct CookingState *cooking;
    s32 pictureIndex;
    struct ResultWork *work;
    s32 restartIndex;
    s32 score;
    s32 tens;

    touch = GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case 0:
            if (cooking->mExitCallback != NULL && (GetStepInfo(cooking->mStepId)->mGameKind == 0x38 ||
                                                   GetStepInfo(cooking->mStepId)->mGameKind == 0x43)) {
                ShiftPictures(0x2000, 0, 0x10);
            }
            CreateResultPictures(work);
            if (cooking->mRecipe->mUnk_14 != 5) {
                StartSteam(gResultSteamFiles);
            }
            PrintResultRecipeName();
            work->mScore = ComputeRecipeScore();
            work->mState = work->mState - 1;
            break;
        case -1:
            if (IsFadingIn() != 0) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x1e) {
                return;
            }
            work->mStateFrames = 0;
            for (pictureIndex = 0; pictureIndex < 6; pictureIndex++) {
                work->mPictures[pictureIndex + 5] =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gResultInfoD02Files, -1, pictureIndex, 0);
                PlacePicture(work->mPictures[pictureIndex + 5], 0x80, 0x60, 0);
            }
            work->mState = work->mState - 1;
            break;
        case -2:
            if (IsPictureAnimFinished(work->mUnk_50) != 1) {
                return;
            }
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            SetPictureAnimSpeed(work->mUnk_34, 0x2000);
            PlaySoundEffect(5);
            work->mState = 1;
            break;
        case 1:
            if (IsPictureAnimFinished(work->mUnk_30) != 1) {
                return;
            }
            if (work->mStateFrames == 0) {
                PlaySoundEffect(8);
                for (restartIndex = 0; restartIndex < 6; restartIndex++) {
                    RestartPictureAnim(3, work->mPictures[restartIndex + 5]);
                }
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0xc) {
                return;
            }
            StartResultEffects(work->mScore);
            if (work->mScore > 0x63) {
                work->mUnk_54 = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU02Files, -1, 1, 0);
                PlacePicture(work->mUnk_54, 0x80, 0x78, 0x1e);
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mUnk_54) != 1) {
                return;
            }
            score = work->mScore;
            if (score > 9) {
                tens = 0;
                if (score < 0x64) {
                    tens = score / 0xa;
                }
                work->mUnk_58 = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU02Files, -1, tens, 0);
                PlacePicture(work->mUnk_58, 0x9c, 0x78, 0x1e);
            }
            work->mState = work->mState + 1;
            break;
        case 3:
            if (IsPictureAnimFinished(work->mUnk_58) != 1) {
                return;
            }
            work->mOnesDigitPicture = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU02Files, -1, work->mScore % 0xa, 0);
            PlacePicture(work->mOnesDigitPicture, 0xb8, 0x78, 0x1e);
            work->mState = work->mState + 1;
            break;
        case 4:
            if (IsPictureAnimFinished(work->mOnesDigitPicture) != 1) {
                return;
            }
            AddTask(AdvanceResultRank, 0x10);
            work->mState = work->mState + 1;
            break;
        case 5:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x474) {
                PlaySoundEffect(2);
                work->mNextSceneFunc = RecipeSelectInit;
                work->mState = 0x63;
            }
            if (touch->mPressed != 1) {
                return;
            }
            PlaySoundEffect(2);
            work->mNextSceneFunc = RecipeSelectInit;
            work->mState = 0x63;
            break;
        case 0x63:
            RestartPictureAnim(3, work->mUnk_30);
            RestartPictureAnim(3, work->mUnk_34);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            SetPictureAnimSpeed(work->mUnk_34, 0x2000);
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 0x64:
            if (GetPictureAnimFrame(work->mUnk_30) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (IsPictureAnimFinished(work->mUnk_30) != 1) {
                return;
            }
            gResultNextScene = work->mNextSceneFunc;
            work->mState = work->mState + 1;
            break;
    }
}
