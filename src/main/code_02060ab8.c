#include "main/code_02060ab8.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205febc.h"
#include "main/code_02061654.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 gRemoveFoamBgPaletteName[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles gRemoveFoamSp10Files[1];
struct PictureFiles gRemoveFoamKsp01Files[1];
struct PictureFiles gRemoveFoamFontFiles[1];

void AdvanceWeighMeatPieceDrop(void) {
    struct WeighMeatPieceWork *work;
    s32 phase;
    s32 wave;
    struct WeighMeatWork *stepWork;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    phase = work->mStateFrames << 0xe;
    wave = data_0207c53c[phase / 0x18 + 0x4000 >> 4].mUnk_00[0] * 0x84;
    work->mPicture->mY = work->mOffsetY + 0x48 - wave / 0x1000;
    work->mShadowPicture->mY = work->mPicture->mY;
    if (work->mStateFrames != 0x18) {
        return;
    }
    work->mStateFrames = 0;
    stepWork = work->mWork;
    stepWork->mPictureCount = stepWork->mPictureCount + 1;
    work->mUpdateCallback = AdvanceWeighMeatPieceBounce;
}

void AdvanceWeighMeatPieceBounce(void) {
    struct WeighMeatPieceWork *work;
    s32 phase;
    s32 wave;

    work = GetCurrentTask();
    if (work->mWork->mFlags == 0) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    phase = work->mStateFrames << 0xf;
    wave = data_0207c53c[phase / 8 >> 4].mUnk_00[0] << 2;
    work->mPicture->mY = work->mOffsetY + 0x48 + wave / 0x1000;
    work->mShadowPicture->mY = work->mPicture->mY;
    if (work->mStateFrames == 8) {
        work->mStateFrames = 0;
        work->mUpdateCallback = AdvanceWeighMeatPieceCircle;
    }
}

void AdvanceWeighMeatPieceCircle(void) {
    struct WeighMeatPieceWork *work;
    struct TouchState *touch;
    struct Picture *picture;
    s32 deltaX;
    s32 deltaY;
    s32 touchAngle;
    s32 turn;
    s32 turned;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mWork->mStroking == FALSE) {
        work->mHasPrevAngle = FALSE;
        work->mAngleSum = 0;
        return;
    }
    picture = work->mPicture;
    deltaX = picture->mX - touch->mX;
    deltaY = picture->mY - touch->mY;
    if (deltaX * deltaX + deltaY * deltaY > 0x10) {
        touchAngle = FX_Atan2Idx(deltaY, deltaX);
        if (work->mHasPrevAngle == FALSE) {
            work->mHasPrevAngle = TRUE;
        } else {
            turn = touchAngle - work->mPrevAngle;
            if (turn > 0x8000) {
                work->mAngleSum = work->mAngleSum + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngleSum = work->mAngleSum + (turn + 0x10000);
            } else {
                work->mAngleSum = work->mAngleSum + turn;
            }
        }
        turned = work->mAngleSum;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_CIRCLED;
            work->mUpdateCallback = AdvanceWeighMeatPieceSubtract;
        }
        work->mPrevAngle = touchAngle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngleSum = 0;
}

void AdvanceWeighMeatPieceSubtract(void) {
    struct WeighMeatPieceWork *work;
    struct WeighMeatWork *stepWork;
    struct WeighMeatWork *weightWork;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mStroking != 0) {
        return;
    }
    if (stepWork->mRemoveState == WEIGH_MEAT_REMOVE_CIRCLED) {
        PlaySoundEffect(0x1b);
        work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_STARTED;
    }
    work->mPicture->mPriority = 0x14;
    work->mShadowPicture->mPriority = 0x15;
    weightWork = work->mWork;
    weightWork->mWeight = weightWork->mWeight - 0xa;
    work->mUpdateCallback = AdvanceWeighMeatPieceRemove;
}

void AdvanceWeighMeatPieceRemove(void) {
    struct WeighMeatPieceWork *work;
    struct Picture *picture;
    s32 faded;
    struct WeighMeatWork *stepWork;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPicture;
    picture->mY = picture->mY - 4;
    work->mShadowPicture->mY = work->mPicture->mY;
    faded = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - faded / 0x10;
    work->mShadowPicture->mAlpha = 0;
    if (work->mStateFrames != 0x10) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mRemoveState == WEIGH_MEAT_REMOVE_STARTED) {
        stepWork->mTriesRemaining = stepWork->mTriesRemaining - 1;
        work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_NONE;
    }
    work->mUpdateCallback = NopWeighMeatPiece;
}

void NopWeighMeatPiece(void) {
    GetCurrentTask();
}

void WeighMeatDigitInit(void) {
    struct WeighMeatDigitWork *work;
    s32 i;
    s32 pictureX;

    work = GetCurrentTask();
    for (i = 0, pictureX = 0x70; i < 3; i++) {
        work->mDigitPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatSp00Files, i != 2 ? 3 : 4, -1, 0);
        work->mDigitPictures[i]->mX = pictureX;
        work->mDigitPictures[i]->mY = 0xa0;
        work->mDigitPictures[i]->mPriority = 0x19;
        pictureX += 0x10;
    }
    work->mUpdateCallback = AdvanceWeighMeatDigits;
}

void AdvanceWeighMeatDigits(void) {
    struct WeighMeatDigitWork *work;
    s32 changed;
    s32 flags;
    s32 shown;
    s32 weight;
    struct WeighMeatWork *stepWork;
    s32 value;
    s32 target;
    s32 firstCell;
    s32 hundreds;
    s32 tensValue;
    s32 belowHundred;
    s32 tens;
    s32 onesValue;

    work = GetCurrentTask();
    changed = 0;
    flags = work->mWork->mFlags;
    if (flags == 0) {
        return;
    }
    if ((flags & WEIGH_MEAT_FLAG_WEIGHT_HIDDEN) != 0) {
        if (work->mHidden == FALSE) {
            work->mDigitPictures[2]->mAlpha = changed;
            work->mDigitPictures[1]->mAlpha = work->mDigitPictures[2]->mAlpha;
            work->mDigitPictures[0]->mAlpha = work->mDigitPictures[1]->mAlpha;
            work->mHidden = TRUE;
            SetPictureCell(work->mWork->mButtonPicture, 0x23);
        }
    } else if (work->mHidden == TRUE) {
        work->mDigitPictures[2]->mAlpha = 0x1f;
        work->mDigitPictures[1]->mAlpha = work->mDigitPictures[2]->mAlpha;
        work->mDigitPictures[0]->mAlpha = work->mDigitPictures[1]->mAlpha;
        work->mHidden = changed;
        SetPictureCell(work->mWork->mButtonPicture, 0x22);
    }
    shown = work->mShownWeight;
    weight = work->mWork->mWeight;
    if (weight > shown) {
        if (weight - shown >= 0x14) {
            work->mShownWeight = shown + 0xa;
        }
        changed = 1;
        work->mShownWeight = work->mShownWeight + 1;
    } else if (weight < shown) {
        if (weight - shown <= -0x14) {
            work->mShownWeight = shown - 0xa;
        }
        changed = 1;
        work->mShownWeight = work->mShownWeight - 1;
    }
    if (changed != 1) {
        return;
    }
    stepWork = work->mWork;
    value = work->mShownWeight;
    target = stepWork->mTargetWeight;
    firstCell = (value < target && stepWork->mWeight < target) ? 0xe : 4;
    hundreds = value / 0x64;
    if (hundreds == 0) {
        SetPictureCell(work->mDigitPictures[0], 3);
    } else {
        SetPictureCell(work->mDigitPictures[0], firstCell + hundreds);
    }
    tensValue = work->mShownWeight;
    belowHundred = tensValue % 0x64;
    tens = belowHundred / 0xa;
    if (tens == 0 && tensValue < 0xa) {
        SetPictureCell(work->mDigitPictures[1], 3);
    } else {
        SetPictureCell(work->mDigitPictures[1], firstCell + tens);
    }
    onesValue = work->mShownWeight;
    SetPictureCell(work->mDigitPictures[2], firstCell + onesValue % 0xa);
    PlaySoundEffect(0x70);
}

void WeighMeatAddTrailPicture(void) {
    struct WeighMeatWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatSp00Files, 0, -1, 0x1000);
    picture->mX = work->mTrailX;
    picture->mY = work->mTrailY;
    picture->mPriority = 0x16;
    work->mPictureCount = work->mPictureCount + 1;
}

void RemoveFoamInit(void) {
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    gRemoveFoamNextScene = NULL;
    RemoveFoamLoadScreen();
    RemoveFoamLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(RemoveFoamStart, 0x10);
    task->mUpdateCallback = RemoveFoamUpdate;
    task->mExitCallback = RemoveFoamExit;
    SetDisplaysOn(1);
}

void RemoveFoamUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRemoveFoamNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRemoveFoamNextScene = NULL;
    }
}

void RemoveFoamExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RemoveFoamRelease();
}

s32 RemoveFoamLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", NULL, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, gRemoveFoamBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void RemoveFoamLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG032_sp00.NCBR", "data/yama/sp/MG032_sp00.NCER", "data/yama/sp/MG032_sp00.NANR",
          "data/yama/sp/MG032_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG032_sp10.NCBR", "data/yama/sp/MG032_sp10.NCER", "data/yama/sp/MG032_sp10.NANR",
          "data/yama/sp/MG032_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", NULL, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gRemoveFoamSp00Files);
    LoadPictureFiles(&names[1], gRemoveFoamSp10Files);
    LoadPictureFiles(&names[2], gRemoveFoamKsp01Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, gRemoveFoamFontFiles);
}

void RemoveFoamRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRemoveFoamSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void RemoveFoamStart(void) {
    void (**updateCallback)();
    struct CookingState *cooking;

    updateCallback = GetCurrentTask();
    cooking = GetCooking();
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 5;
    }
    PrintStepTitle(gRemoveFoamFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    RemoveFoamCreatePictures();
    *updateCallback = RemoveFoamWaitStart;
}

void RemoveFoamCreatePictures(void) {
    struct Unk02060ab8Y *work;
    struct Picture *picture;
    s32 i;
    struct RandomState *animState;
    struct Picture *piece;
    struct RandomState *angleState;
    u16 angle;
    struct RandomState *radiusState;
    s32 radius;
    s32 scaledX;
    s32 scaledY;
    s32 pieceY;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, gRemoveFoamKsp01Files, 2, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x16;
    work->mFinishPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRemoveFoamSp10Files, 0, -1, PICTURE_ROTATED);
    work->mFinishPicture->mX = 0x80;
    work->mFinishPicture->mY = 0x60;
    work->mFinishPicture->mPriority = 0x15;
    work->mPanPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamSp00Files, 1, -1, 0);
    work->mPanPicture->mX = 0x80;
    work->mPanPicture->mY = 0x60;
    work->mPanPicture->mPriority = 0x14;
    for (i = 0; i < 0x10; i++) {
        animState = GetRandomState();
        animState->mValue = animState->mMultiplier * animState->mValue + animState->mIncrement;
        piece = CreatePicture(PICTURE_KIND_3D_CELL, gRemoveFoamSp10Files, 0, (u16) (((animState->mValue >> 0x10) * 3) >> 0x10), 0);
        angleState = GetRandomState();
        angleState->mValue = angleState->mMultiplier * angleState->mValue + angleState->mIncrement;
        angle = ((angleState->mValue >> 0x10) * 0xffff) >> 0x10;
        radiusState = GetRandomState();
        radiusState->mValue = radiusState->mMultiplier * radiusState->mValue + radiusState->mIncrement;
        radius = (u16) (((radiusState->mValue >> 0x10) * 0x28) >> 0x10) + 0x10;
        scaledX = radius * ((s16 *) data_0207c53c)[angle >> 4 << 1];
        piece->mX = scaledX / 0x1000 + 0x80;
        scaledY = radius * ((s16 *) data_0207c53c)[(angle >> 4 << 1) + 1];
        pieceY = scaledY / 0x1000 + 0x60;
        piece->mY = pieceY;
        piece->mPriority = 0xf;
    }
}
