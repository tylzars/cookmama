#include "main/code_020232a0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

void (*gRecipeSelectNextScene)();
s32 gFirstMixRecipe;
s32 gNewRecipeShowing;

void AdvanceRecipeButton(void) {
    struct CookingState *cooking;
    struct MenuButtonWork *work;
    s32 kind;
    struct Picture *flatPicture;
    s32 show;
    s32 selectState;
    s32 confirmKind;
    s32 pickedKind;
    s32 delay;
    s32 frames;
    s32 elapsed;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outDelay;
    s32 outFrames;
    s32 outElapsed;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 goneKind;
    struct Picture *backButton;
    struct Picture *rightButton;
    s32 pressedKind;

    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            kind = work->mKind;
            switch (kind) {
                case 2:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 9, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0xd0, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0xa;
                    break;
                case 1:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 8, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x80, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0;
                    break;
                case 3:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 4, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
                case 0:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 7, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
            }
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            show = 0;
            selectState = gRecipeSelectState;
            switch (selectState) {
                case 0:
                    if (gConfirmingMix == FALSE) {
                        if (work->mKind == 3) {
                            show = 1;
                        }
                    } else {
                        confirmKind = work->mKind;
                        if (confirmKind == 0 || confirmKind == 2) {
                            show = 1;
                        }
                    }
                    break;
                case 2:
                    pickedKind = work->mKind;
                    if (pickedKind == 0 || pickedKind == 2) {
                        show = 1;
                    } else if (pickedKind == 1 && cooking->mCookMode != 3) {
                        show = 1;
                    }
                    break;
            }
            if (show == 0) {
                return;
            }
            if (work->mKind == 0) {
                PlaySoundEffect(0x15);
            }
            work->mStateFrames = 0;
            work->mState = 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            delay = work->mDelayFrameCount;
            frames = work->mStateFrames;
            if (frames < delay) {
                return;
            }
            elapsed = frames - delay;
            if (elapsed <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (elapsed <= 0xb) {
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
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outDelay = work->mDelayFrameCount;
            outFrames = work->mStateFrames;
            if (outFrames < outDelay) {
                return;
            }
            outElapsed = outFrames - outDelay;
            if (outElapsed <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outElapsed <= 9) {
                if (outElapsed == 4 && work->mKind == 0 && gRecipeSelectState == 0) {
                    PlaySoundEffect(0x16);
                }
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
            goneKind = work->mKind;
            if (goneKind == 0) {
                SetPictureAnim(work->mPicture, 7);
            } else if (goneKind == 2) {
                rightButton = work->mPicture;
                if (rightButton->mCellAnim == 0) {
                    SetPictureAnim(rightButton, 9);
                }
            } else if (goneKind == 3) {
                backButton = work->mPicture;
                if (backButton->mCellAnim == 0) {
                    SetPictureAnim(backButton, 4);
                }
            }
            work->mState = -1;
            if (work->mNextSceneFunc != NULL) {
                work->mState = 0x63;
            }
            break;
        case 3:
            pressedKind = work->mKind;
            switch (pressedKind) {
                case 0:
                case 1:
                case 2:
                    if (gConfirmingMix == FALSE) {
                        if (gRecipeSelectState != 2) {
                            work->mState = 2;
                            return;
                        }
                    } else if (gRecipeCloseRequested != FALSE) {
                        work->mState = 2;
                        return;
                    }
                    work->mPicture->mHeight = 0x10;
                    if (IsPicturePressed(work->mPicture, gRecipePageTurning | gNewRecipeShowing) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, work->mKind + 9);
                    if (work->mKind == 0) {
                        gRecipeSelectState = 0;
                        PlaySoundEffect(3);
                        if (gConfirmingMix == FALSE) {
                            return;
                        }
                        gSelectedRecipe = 0;
                        gRecipeCloseRequested = TRUE;
                        gConfirmingMix = FALSE;
                        return;
                    }
                    if (cooking->mCookMode != 3) {
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = 1;
                        cooking->mRecipeId = gSelectedRecipe;
                        cooking->mCookMode = 1;
                        if (work->mKind == 1) {
                            cooking->mCookMode = 2;
                        }
                        work->mNextSceneFunc = AdvanceCooking;
                        gRecipeCloseRequested = TRUE;
                        work->mState = 2;
                    } else if (gFirstMixRecipe != 0) {
                        if (gConfirmingMix != FALSE) {
                            MemsetWrapper(cooking, 0, 0x180);
                            cooking->mCookMode = 3;
                            cooking->mRecipeId = gSelectedRecipe;
                            cooking->mMixRecipeId = gFirstMixRecipe;
                            work->mNextSceneFunc = AdvanceCooking;
                            gRecipeCloseRequested = TRUE;
                            work->mState = 2;
                        } else {
                            gConfirmingMix = TRUE;
                            gRecipeCloseRequested = TRUE;
                            work->mState = 2;
                        }
                    } else {
                        gFirstMixRecipe = gSelectedRecipe;
                        gRecipeCloseRequested = TRUE;
                    }
                    PlaySoundEffect(2);
                    break;
                case 3:
                    if (gRecipeSelectState != 0) {
                        work->mState = 2;
                        return;
                    }
                    work->mPicture->mHeight = 0x10;
                    if (IsPicturePressed(work->mPicture, gNewRecipeShowing) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, 6);
                    if (GetCooking()->mCookMode == 3 && gFirstMixRecipe != 0) {
                        if (gFirstMixRecipe == 0) {
                            return;
                        }
                        gFirstMixRecipe = 0;
                        gSelectedRecipe = 0;
                        gRecipeCloseRequested = TRUE;
                        PlaySoundEffect(3);
                        work->mState = 2;
                        return;
                    }
                    gFirstMixRecipe = 0;
                    gSelectedRecipe = 0;
                    gRecipeCloseRequested = FALSE;
                    gRecipePageCount = 0;
                    gRecipeCount = 0;
                    gRecipePage = 0;
                    gRecipeSelectState = 0;
                    work->mNextSceneFunc = TitleMenuInit;
                    PlaySoundEffect(3);
                    gRecipeCloseRequested = TRUE;
                    work->mState = 2;
                    return;
            }
            break;
        case 0x63:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            gRecipeSelectState = 6;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gRecipeSelectNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}
