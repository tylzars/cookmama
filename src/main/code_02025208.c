#include "main/code_02025208.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02023ab0.h"
#include "main/code_02023e84.h"
#include "main/code_02024c68.h"
#include "main/code_02025e9c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

s32 gRecipePage;

struct PictureFiles gRecipeSelectCookObjFiles;

void AdvanceRecipeSelect(void) {
    struct RecipeSelectWork *work;
    struct CookingState *cooking;
    s32 confirming;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case 0:
            cooking->mStepStatus = 0;
            gRecipeSelectState = 1;
            CreateRecipeSelectPictures(work);
            AddRecipeIcons(gRecipePage);
            AddTask(AdvanceRecipePrompt, 0x10);
            AddTask(AdvanceRecipeButton, 0x10)->mUnk_24 = 3;
            AddTask(AdvanceRecipeButton, 0x10)->mUnk_24 = 2;
            AddTask(AdvanceRecipeButton, 0x10)->mUnk_24 = 1;
            AddTask(AdvanceRecipeButton, 0x10)->mUnk_24 = 0;
            work->mState = work->mState + 1;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(work->mUnk_44, 0x1000);
            SetPictureAnimSpeed(work->mUnk_4c, 0x1000);
            if (GetNewRecipeId() != 0) {
                gNewRecipeShowing = TRUE;
                work->mState = 0x58;
                return;
            }
            SetPictureAnimSpeed(work->mUnk_28, 0x2000);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            PlaySoundEffect(5);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mUnk_28) != 1) {
                return;
            }
            PlaySoundEffect(0x15);
            gRecipeSelectState = 0;
            AddRecipePageArrows();
            work->mState = 0xa;
            break;
        case 0xa:
            if (gRecipeCloseRequested != TRUE) {
                return;
            }
            gRecipeSelectState = 3;
            RestartPictureAnim(3, work->mUnk_28);
            RestartPictureAnim(3, work->mUnk_2c);
            SetPictureAnimSpeed(work->mUnk_28, 0x2000);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            work->mStateFrames = 0;
            work->mState = 0x4d;
            PlaySoundEffect(0x16);
            break;
        case 0x4d:
            if (GetPictureAnimFrame(work->mUnk_28) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (gRecipeSelectState == 6) {
                return;
            }
            if (IsPictureAnimFinished(work->mUnk_28) != 1) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 8) {
                PlaySoundEffect(5);
                RestartPictureAnim(1, work->mUnk_28);
                RestartPictureAnim(1, work->mUnk_2c);
                confirming = gConfirmingMix;
                gRecipeCloseRequested = FALSE;
                gRecipeSelectState = 5;
                if (confirming == 0) {
                    if (cooking->mCookMode == 3) {
                        if (gFirstMixRecipe != 0) {
                            BuildRecipeTable(RECIPE_TABLE_MIX_WITH);
                        } else {
                            BuildRecipeTable(RECIPE_TABLE_MIX_BASE);
                        }
                    }
                    AddRecipeIcons(gRecipePage);
                } else {
                    AddTask(AdvanceMixBanner, 0x10);
                    AddTask(AdvanceMixPicture, 0x10);
                }
                RefreshRecipeListPictures((struct Unk020257d8Z *) work);
                work->mState = 2;
            } else {
                gRecipeSelectState = 4;
            }
            if (work->mStateFrames != 3) {
                return;
            }
            if (gConfirmingMix == FALSE) {
                RecipeSelectLoadBg(1);
                return;
            }
            RecipeSelectLoadBg(2);
            break;
        case 0x58:
            gRecipeSelectState = 0;
            AddTask(AdvanceNewRecipePopup, 0x10);
            work->mState = work->mState + 1;
            break;
        case 0x59:
            if (gRecipeSelectState != 3) {
                return;
            }
            SetNewRecipeId(0);
            work->mStateFrames = 0;
            work->mState = 1;
            gNewRecipeShowing = FALSE;
            break;
    }
}

void CreateRecipeSelectPictures(struct RecipeSelectWork *work) {
    work->mUnk_24 = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 4, -1, 0);
    PlacePicture(work->mUnk_24, 0x80, 0x60, 0x1d);
    work->mUnk_28 = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 0, 0);
    PlacePicture(work->mUnk_28, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mUnk_28, 0);
    work->mUnk_2c = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 1, 0);
    PlacePicture(work->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mUnk_2c, 0);
    work->mUnk_30 = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0xd, -1, 0);
    PlacePicture(work->mUnk_30, 0x80, 0x60, 0x28);
    work->mUnk_34 = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0xe, -1, 0);
    PlacePicture(work->mUnk_34, 0x80, 0x60, 0x3c);
    if (GetCooking()->mCookMode == 3) {
        work->mUnk_44 = CreatePicture(PICTURE_KIND_SUB, &gRecipeBubbleFiles, -1, 2, 0);
    } else {
        work->mUnk_44 = CreatePicture(PICTURE_KIND_SUB, &gRecipeBubbleFiles, -1, 1, 0);
    }
    PlacePicture(work->mUnk_44, 0x80, 0x60, 2);
    work->mUnk_48 = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectCookObjFiles, -1, 3, PICTURE_KEEP_LOOK);
    PlacePicture(work->mUnk_48, 0x80, 0x60, 0);
    work->mUnk_4c = CreatePicture(PICTURE_KIND_SUB, &gRecipeBubbleFiles, -1, 0, 0);
    PlacePicture(work->mUnk_4c, 0x80, 0x60, 3);
    SetPictureAnimSpeed(work->mUnk_44, 0);
    SetPictureAnimSpeed(work->mUnk_4c, 0);
}

void RefreshRecipeListPictures(struct Unk020257d8Z *work) {
    s32 i;
    s32 alpha;

    GetCooking();
    i = 3;
    alpha = gConfirmingMix != FALSE ? 0 : 0x1f;
    do {
        SetPictureAlpha(work->mUnk_24[i], alpha);
        i++;
    } while (i < 5);
}

void AddRecipePageArrows(void) {
    s32 i;

    if (gConfirmingMix != FALSE) {
        return;
    }
    if (gRecipePageCount == 1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        AddTask(AdvanceRecipePageArrow, 0x20)->mUnk_24 = i;
    }
}

void AdvanceRecipePageArrow(void) {
    struct IntroWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    struct Picture *arrow;
    s32 prevPage;
    s32 nextPage;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, work->mImageIndex + 0xa, PICTURE_SCALED);
            if (work->mImageIndex == 0) {
                PlacePicture(work->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(work->mPicture, 0xf2, 0x7e, 9);
            }
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = work->mState + 1;
            break;
        case 1:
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
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            if (gRecipeCloseRequested == FALSE) {
                gRecipeCloseRequested = TRUE;
            }
            work->mStateFrames = 0;
            work->mState = 0x63;
            gRecipePageTurning = FALSE;
            break;
        case 3:
            arrow = work->mPicture;
            if (IsPicturePressed(arrow, (arrow->mScaleX == 0) | gNewRecipeShowing) == 0 &&
                gRecipeCloseRequested != TRUE && gConfirmingMix == FALSE) {
                return;
            }
            if (IsPicturePressed(work->mPicture, gNewRecipeShowing) != 0) {
                if (work->mImageIndex == 0) {
                    prevPage = gRecipePage - 1;
                    gRecipePage = prevPage;
                    if (prevPage < 0) {
                        gRecipePage = gRecipePageCount - 1;
                    }
                } else {
                    nextPage = gRecipePage + 1;
                    gRecipePage = nextPage;
                    if (nextPage > gRecipePageCount - 1) {
                        gRecipePage = 0;
                    }
                }
                PlaySoundEffect(7);
                gRecipePageTurning = TRUE;
            }
            work->mState = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceMixBanner(void) {
    struct MixBannerWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x10, -1, PICTURE_SCALED);
            SetPictureAlpha(work->mPicture, 0x1a);
            PlacePicture(work->mPicture, 0x80, 0x28, 0xa);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintMixName();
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
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (gRecipeCloseRequested == TRUE) {
                work->mState = 2;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
