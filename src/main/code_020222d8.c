#include "main/code_020222d8.h"
#include "code_020015b0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gRecipeSelectFiles[6];

void AdvanceRecipeMarker(void) {
    struct RecipeMarkerWork *work;
    s32 frames;
    struct Picture *turnPicture;
    s32 fadeFrames;
    struct Picture *fadeTurnPicture;
    s32 fadeStep;
    s32 waitFrames;
    struct Picture *waitTurnPicture;

    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 0xc, PICTURE_ROTATED);
            PlacePicture(work->mPicture, work->mX, work->mY, 0x29);
            SetPictureAlpha(work->mPicture, 0x19);
            work->mTrailPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x4a, -1, PICTURE_ROTATED);
            PlacePicture(work->mTrailPicture, work->mX, work->mY, 0x2a);
            work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTrailPicture, 0);
            work->mTailPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x49, -1, PICTURE_ROTATED);
            PlacePicture(work->mTailPicture, work->mX, work->mY, 0x2b);
            work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTailPicture, 0);
            if (GetCooking()->mCookMode == 1 && GetRecipeChangeStatus(gSelectedRecipe) == 2) {
                SetPictureColor(work->mPicture, 0x1a, 0x1b, 0x1e);
                SetPictureColor(work->mTrailPicture, 0x18, 0x19, 0x1c);
                SetPictureColor(work->mTailPicture, 0x18, 0x19, 0x1c);
            }
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames % 6 == 0) {
                turnPicture = work->mPicture;
                turnPicture->mAngle = turnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            if (IsPictureAnimFinished(work->mPicture) != 1) {
                return;
            }
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 0x4b);
            SetPictureAlpha(work->mTrailPicture, 0x13);
            SetPictureAlpha(work->mTailPicture, 0xd);
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 6 == 0) {
                fadeTurnPicture = work->mPicture;
                fadeTurnPicture->mAngle = fadeTurnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            fadeStep = work->mStateFrames;
            if (0x1f - (fadeStep << 1) <= 0) {
                work->mStateFrames = 0;
                work->mState = 0x63;
                return;
            }
            SetPictureAlpha(work->mPicture, 0x1f - fadeStep);
            SetPictureAlpha(work->mTrailPicture, 0x1f - work->mStateFrames);
            SetPictureAlpha(work->mTailPicture, 0x1f - work->mStateFrames);
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            waitFrames = work->mStateFrames;
            if (waitFrames % 6 == 0) {
                waitTurnPicture = work->mPicture;
                waitTurnPicture->mAngle = waitTurnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            if (work->mRecipeId == gSelectedRecipe && gRecipeSelectState != 3) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((struct Picture **) (&work->mPicture));
            FreePictureAndClearPointer((struct Picture **) (&work->mTrailPicture));
            FreePictureAndClearPointer((struct Picture **) (&work->mTailPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 GetScoreRank(s32 useCurrent, s32 recipeId) {
    s32 rank;
    struct CookingState *cooking;
    struct Unk020227c4X *save;
    s32 cookMode;
    s32 mixBest;
    s32 best;
    s32 current;

    rank = 3;
    cooking = GetCooking();
    save = (struct Unk020227c4X *) GetSaveData();
    if (useCurrent == 0) {
        cookMode = cooking->mCookMode;
        if ((u16) (s16) (cookMode - 1) <= 1) {
            best = save->mUnk_0c[recipeId].mBestScore;
            if (best == 0x64) {
                rank = 0;
            } else if (best >= 0x50) {
                rank = 1;
            } else if (best >= 0x3c) {
                rank = 2;
            } else if (best < 0 && save->mUnk_0c[recipeId].mUnlockOrder > 0xf) {
                rank = 4;
            }
        } else if (cookMode == 3) {
            mixBest = save->mUnk_0c[recipeId].mBestScore;
            if (mixBest == 0x64) {
                rank = 0;
            } else if (mixBest >= 0x50) {
                rank = 1;
            } else if (mixBest >= 0x3c) {
                rank = 2;
            }
        }
    } else {
        current = ComputeRecipeScore();
        if (current == 0x64) {
            rank = 0;
        } else if (current >= 0x50) {
            rank = 1;
        } else if (current >= 0x3c) {
            rank = 2;
        }
    }
    return rank;
}

void SetBgFileNumberOfRecipe(struct BackgroundFileNames *fileNames, s32 recipeId) {
    char *chars;
    struct Recipe *recipe;
    char *palette;
    char *screenMap;

    recipe = GetRecipe(recipeId);
    chars = fileNames->mSource.mCharsName;
    MemcpyWrapper(chars + (StrlenWrapper(chars) - 9), recipe->mNumber, 3);
    palette = fileNames->mSource.mPaletteName;
    MemcpyWrapper(palette + (StrlenWrapper(palette) - 9), recipe->mNumber, 3);
    screenMap = fileNames->mSource.mScreenMapName;
    MemcpyWrapper(screenMap + (StrlenWrapper(screenMap) - 9), recipe->mNumber, 3);
}

BOOL SetPictureFileNumberOfRecipe(struct PictureFileNames *fileNames, s32 recipeId) {
    char *chars;
    struct Recipe *recipe;
    char *palette;
    char *cells;

    recipe = GetRecipe(recipeId);
    chars = fileNames->mSource.mNcbrName;
    MemcpyWrapper(chars + (StrlenWrapper(chars) - 9), recipe->mNumber, 3);
    palette = fileNames->mSource.mPaletteName;
    MemcpyWrapper(palette + (StrlenWrapper(palette) - 9), recipe->mNumber, 3);
    cells = fileNames->mSource.mCellsName;
    MemcpyWrapper(cells + (StrlenWrapper(cells) - 9), recipe->mNumber, 3);
    return TRUE;
}

s32 GetRecipeChangeStatus(s32 recipeId) {
    s32 i;
    s32 status;
    struct Recipe *recipe;
    struct SaveData *save;
    s32 stepId;
    struct RecipeChangeView *recipeChange;
    s32 j;
    s32 count;

    status = 0;
    recipe = GetRecipe(recipeId);
    save = (struct SaveData *) GetSaveData();
    for (i = 0; recipe->mStepIds[i] != 0; i++) {
        stepId = recipe->mStepIds[i];
        if (stepId > 0x128) {
            status = 1;
            recipeChange = GetRecipeChange(stepId - 0x129);
            count = recipeChange->mCount;
            for (j = 0; j < count; j++, recipeChange++) {
                if (save->mRecipes[recipeChange->mRecipeId].mUnlockOrder == 0) {
                    return 2;
                }
            }
        }
    }
    return status;
}

void AdvancePauseWait(void) {
    struct PauseWaitWork *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (GetKeys(1) != 8) {
        return;
    }
    if (cooking->mStepStatus != 1) {
        return;
    }
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mSavedClockState = GetClockState();
    SetClockState(CLOCK_STOPPED);
    SetTasksPaused(1);
    work->mState = 0;
    work->mUpdateCallback = AdvancePause;
}

void AdvancePause(void) {
    struct PauseWork *work;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames == 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = -1;
            SetPictureAnimsPaused(PICTURE_KIND_SUB, 1);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, 1);
            SetPicturesHiddenByFlags(0x8000, 1);
            break;
        case -1:
            work->mFirstWeight = 0xf - work->mStateFrames;
            ClampS32(&work->mFirstWeight, 1, 0xf);
            work->mSecondWeight = work->mStateFrames;
            ClampS32(&work->mSecondWeight, 0, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, work->mFirstWeight, work->mSecondWeight);
            work->mStateFrames = work->mStateFrames + 2;
            if (work->mFirstWeight != 1) {
                return;
            }
            if (work->mSecondWeight != 0xf) {
                return;
            }
            SetSubPicturesHidden(1);
            work->mStateFrames = 0;
            work->mState = 1;
            ShowPauseTexts();
            work->mPausePicture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 4, -1, PICTURE_KEEP_LOOK);
            PlacePicture(work->mPausePicture, 0x80, 0x60, 1);
            SetMasterVolume(0);
            break;
        case 1:
            work->mState = work->mState + 1;
            break;
        case 2:
            if (GetKeys(1) != 8) {
                return;
            }
            work->mState = work->mState + 1;
            work->mStateFrames = 0;
            HidePauseTexts();
            SetSubPicturesHidden(0);
            FreePictureAndClearPointer((&work->mPausePicture));
            break;
        case 3:
            work->mFirstWeight = work->mStateFrames;
            ClampS32(&work->mFirstWeight, 0, 0xf);
            work->mSecondWeight = 0xf - work->mStateFrames;
            ClampS32(&work->mSecondWeight, 1, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, work->mFirstWeight, work->mSecondWeight);
            work->mStateFrames = work->mStateFrames + 2;
            if (work->mFirstWeight != 0xf) {
                return;
            }
            if (work->mSecondWeight != 1) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 4:
            if (work->mSavedClockState != 0) {
                SetClockState(CLOCK_RUNNING);
            }
            SetPictureAnimsPaused(PICTURE_KIND_SUB, 0);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, 0);
            SetPicturesHiddenByFlags(0x8000, 0);
            SetMasterVolume(0x7f);
            work->mUpdateCallback = AdvancePauseWait;
            SetTasksPaused(0);
            break;
        case 0x63:
            break;
    }
}
