#include "main/code_02023e84.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_02023ab0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gRecipeBubbleFiles;

void PlaceRecipeIcon(struct RecipeIconWork *work) {
    s32 slot;
    s16 x;
    s16 y;

    slot = work->mSlot;
    if (slot < 5) {
        x = (slot - 2) * 0x2c + 0x80;
        y = 0x60;
    } else {
        x = (slot - 7) * 0x28 + 0x80;
        y = 0x98;
    }
    PlacePicture(work->mPicture, x, y, 0x28);
    work->mHomeX = work->mPicture->mX;
    work->mHomeY = work->mPicture->mY;
    SetupRecipeIconWobble(work);
}

void SetupRecipeIconWobble(struct RecipeIconWork *work) {
    struct RandomState *scaleRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    struct RandomState *pickRandom;

    scaleRandom = GetRandomState();
    scaleRandom->mValue = scaleRandom->mMultiplier * scaleRandom->mValue + scaleRandom->mIncrement;
    work->mScaleAxis = (u16) ((u32) ((scaleRandom->mValue >> 0x10) * 3) >> 0x10);
    shrinkRandom = GetRandomState();
    shrinkRandom->mValue = shrinkRandom->mMultiplier * shrinkRandom->mValue + shrinkRandom->mIncrement;
    work->mShrinking = (u16) ((u32) ((shrinkRandom->mValue >> 0x10) * 2) >> 0x10);
    axisRandom = GetRandomState();
    axisRandom->mValue = axisRandom->mMultiplier * axisRandom->mValue + axisRandom->mIncrement;
    work->mSwayAxis = (u16) ((u32) ((axisRandom->mValue >> 0x10) * 2) >> 0x10);
    backRandom = GetRandomState();
    backRandom->mValue = backRandom->mMultiplier * backRandom->mValue + backRandom->mIncrement;
    work->mSwayBackward = (u16) ((u32) ((backRandom->mValue >> 0x10) * 2) >> 0x10);
    pickRandom = GetRandomState();
    pickRandom->mValue = pickRandom->mMultiplier * pickRandom->mValue + pickRandom->mIncrement;
    if ((u16) ((u32) ((pickRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
        work->mSwayAxis = -1;
    } else {
        work->mScaleAxis = -1;
    }
    work->mUnk_38 = 0;
    work->mScaleTurnCount = work->mUnk_38;
    work->mSwayFrames = 0;
    work->mSwayTurnCount = work->mSwayFrames;
    work->mPicture->mScaleX = 0x1000;
    work->mPicture->mScaleY = 0x1000;
}

void AdvanceRecipePrompt(void) {
    struct PromptWork *work;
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
    s32 selectState;

    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeBubbleFiles, 1, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 2);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            if (gRecipeSelectState != 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = 1;
            work->mPrevScreenState = gRecipeSelectState;
            work->mPrevSelected = gSelectedRecipe;
            work->mPrevFirstMix = gFirstMixRecipe;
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
                PrintRecipePrompt();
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
                DeleteTextsOfKind(PICTURE_KIND_SUB);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            if (work->mPrevScreenState == 3) {
                work->mState = -1;
            } else {
                work->mState = 1;
            }
            break;
        case 3:
            selectState = gRecipeSelectState;
            if (work->mPrevScreenState == selectState && work->mPrevSelected == gSelectedRecipe &&
                work->mPrevFirstMix == gFirstMixRecipe) {
                return;
            }
            if (selectState == 0) {
                work->mPrevScreenState = selectState;
                work->mPrevSelected = 0;
                work->mPrevFirstMix = gFirstMixRecipe;
                work->mState = 2;
                return;
            }
            if (selectState == 2) {
                if (work->mPrevSelected == gSelectedRecipe) {
                    return;
                }
                work->mPrevScreenState = selectState;
                work->mPrevSelected = gSelectedRecipe;
                work->mPrevFirstMix = gFirstMixRecipe;
                work->mState = 2;
                return;
            }
            if (selectState != 3) {
                return;
            }
            work->mPrevScreenState = selectState;
            work->mPrevSelected = 0;
            work->mPrevFirstMix = gFirstMixRecipe;
            work->mState = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
