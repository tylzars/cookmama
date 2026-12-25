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
    struct Unk0210bc6c *turnPicture;
    s32 fadeFrames;
    struct Unk0210bc6c *fadeTurnPicture;
    s32 fadeStep;
    s32 waitFrames;
    struct Unk0210bc6c *waitTurnPicture;

    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPicture = CreatePicture(1, gRecipeSelectFiles, -1, 0xc, 2);
            PlacePicture(work->mPicture, work->mX, work->mY, 0x29);
            SetPictureAlpha(work->mPicture, 0x19);
            work->mTrailPicture = CreatePicture(1, gRecipeSelectFiles, 0x4a, -1, 2);
            PlacePicture(work->mTrailPicture, work->mX, work->mY, 0x2a);
            work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTrailPicture, 0);
            work->mTailPicture = CreatePicture(1, gRecipeSelectFiles, 0x49, -1, 2);
            PlacePicture(work->mTailPicture, work->mX, work->mY, 0x2b);
            work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTailPicture, 0);
            if (func_020197fc()->mUnk_16 == 1 && GetRecipeChangeStatus(gSelectedRecipe) == 2) {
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
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&work->mPicture));
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&work->mTrailPicture));
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&work->mTailPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 GetScoreRank(s32 useCurrent, s32 recipeId) {
    s32 rank;
    struct Unk020d3328 *cooking;
    struct Unk020227c4X *save;
    s32 cookMode;
    s32 mixBest;
    s32 best;
    s32 current;

    rank = 3;
    cooking = func_020197fc();
    save = (struct Unk020227c4X *) GetSaveData();
    if (useCurrent == 0) {
        cookMode = cooking->mUnk_16;
        if ((u16) (s16) (cookMode - 1) <= 1) {
            best = save->mUnk_0c[recipeId].mUnk_01;
            if (best == 0x64) {
                rank = 0;
            } else if (best >= 0x50) {
                rank = 1;
            } else if (best >= 0x3c) {
                rank = 2;
            } else if (best < 0 && save->mUnk_0c[recipeId].mUnk_00 > 0xf) {
                rank = 4;
            }
        } else if (cookMode == 3) {
            mixBest = save->mUnk_0c[recipeId].mUnk_01;
            if (mixBest == 0x64) {
                rank = 0;
            } else if (mixBest >= 0x50) {
                rank = 1;
            } else if (mixBest >= 0x3c) {
                rank = 2;
            }
        }
    } else {
        current = func_02019290();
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

void SetBgFileNumberOfRecipe(struct Unk0202274c *fileNames, s32 recipeId) {
    s32 chars;
    struct Unk020a7358 *recipe;
    s32 palette;
    s32 screenMap;

    recipe = func_02019758(recipeId);
    chars = fileNames->mUnk_00.mUnk_04;
    func_020537dc((void *) (chars + (func_020537a0((char *) chars) - 9)), recipe->mUnk_00, 3);
    palette = fileNames->mUnk_00.mUnk_08;
    func_020537dc((void *) (palette + (func_020537a0((char *) palette) - 9)), recipe->mUnk_00, 3);
    screenMap = fileNames->mUnk_00.mUnk_0c;
    func_020537dc((void *) (screenMap + (func_020537a0((char *) screenMap) - 9)), recipe->mUnk_00, 3);
}

BOOL SetPictureFileNumberOfRecipe(struct PictureFileNames *fileNames, s32 recipeId) {
    char *chars;
    struct Unk020a7358 *recipe;
    char *palette;
    char *cells;

    recipe = func_02019758(recipeId);
    chars = fileNames->mSource.mNcbrName;
    func_020537dc(chars + (func_020537a0(chars) - 9), recipe->mUnk_00, 3);
    palette = fileNames->mSource.mPaletteName;
    func_020537dc(palette + (func_020537a0(palette) - 9), recipe->mUnk_00, 3);
    cells = fileNames->mSource.mCellsName;
    func_020537dc(cells + (func_020537a0(cells) - 9), recipe->mUnk_00, 3);
    return TRUE;
}

s32 GetRecipeChangeStatus(s32 recipeId) {
    s32 i;
    s32 status;
    struct Unk020a7358 *recipe;
    struct Unk02019480Y *save;
    s32 stepId;
    struct RecipeChangeView *recipeChange;
    s32 j;
    s32 count;

    status = 0;
    recipe = func_02019758(recipeId);
    save = (struct Unk02019480Y *) GetSaveData();
    for (i = 0; recipe->mUnk_18[i] != 0; i++) {
        stepId = recipe->mUnk_18[i];
        if (stepId > 0x128) {
            status = 1;
            recipeChange = func_02019598(stepId - 0x129);
            count = recipeChange->mCount;
            for (j = 0; j < count; j++, recipeChange++) {
                if (save->mUnk_0c[recipeChange->mRecipeId].mUnk_00 == 0) {
                    return 2;
                }
            }
        }
    }
    return status;
}

void AdvancePauseWait(void) {
    struct PauseWaitWork *work;
    struct Unk020d3328 *cooking;

    work = GetCurrentTask();
    cooking = func_020197fc();
    if (func_0206e37c(1) != 8) {
        return;
    }
    if (cooking->mUnk_1a != 1) {
        return;
    }
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mSavedClockState = func_02038374();
    func_02038384(0);
    SetTasksPaused(1);
    work->mState = 0;
    work->mUpdateCallback = AdvancePause;
}

void AdvancePause(void) {
    struct PauseWork *work;

    func_0206e764();
    func_020197fc();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames == 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = -1;
            SetPictureAnimsPaused(4, 1);
            SetPictureAnimsPaused(1, 1);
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
            func_02019a14();
            work->mPausePicture = CreatePicture(4, func_020383b0(), 4, -1, 0x800);
            PlacePicture(work->mPausePicture, 0x80, 0x60, 1);
            SetMasterVolume(0);
            break;
        case 1:
            work->mState = work->mState + 1;
            break;
        case 2:
            if (func_0206e37c(1) != 8) {
                return;
            }
            work->mState = work->mState + 1;
            work->mStateFrames = 0;
            func_020199d0();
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
                func_02038384(1);
            }
            SetPictureAnimsPaused(4, 0);
            SetPictureAnimsPaused(1, 0);
            SetPicturesHiddenByFlags(0x8000, 0);
            SetMasterVolume(0x7f);
            work->mUpdateCallback = AdvancePauseWait;
            SetTasksPaused(0);
            break;
        case 0x63:
            break;
    }
}
