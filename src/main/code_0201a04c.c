#include "main/code_0201a04c.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_020263d4.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

s32 gRecipeChangePick;
s32 gStepCheerRequest;
s32 gStepSelectState;
struct PictureFiles gStepSelectSubFontFiles;

struct PictureFiles gCheerBubbleFiles;

void AdvanceBackButton(void) {
    struct BackButtonWork *work;
    s32 state;
    struct Picture *newPicture;
    s32 delay;
    s32 frames;
    s32 popFrame;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    s32 leaveDelay;
    s32 leaveFrames;
    s32 shrinkFrame;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, -1, 4, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
            work->mPopDelay = 5;
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            if (gStepSelectState == STEP_SELECT_READY) {
                work->mStateFrames = 0;
                work->mState = 1;
            }
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            delay = work->mPopDelay;
            frames = work->mStateFrames;
            if (frames < delay) {
                return;
            }
            popFrame = frames - delay;
            if (popFrame <= 9) {
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                growingPictureCopy = work->mPicture;
                growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                return;
            }
            if (popFrame <= 0xb) {
                settlingPicture = work->mPicture;
                settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                settlingPictureCopy = work->mPicture;
                settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            restingPicture = work->mPicture;
            restingPicture->mScaleX = restingPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            if (work->mPicture->mScaleX == 0) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            leaveDelay = work->mPopDelay;
            leaveFrames = work->mStateFrames;
            if (leaveFrames < leaveDelay) {
                return;
            }
            shrinkFrame = leaveFrames - leaveDelay;
            if (shrinkFrame <= 2) {
                swellingPicture = work->mPicture;
                swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                swellingPictureCopy = work->mPicture;
                swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                return;
            }
            if (shrinkFrame <= 9) {
                shrinkingPicture = work->mPicture;
                shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                shrinkingPictureCopy = work->mPicture;
                shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = 2;
                return;
            }
            if (IsPicturePressed(work->mPicture, 0) == 0) {
                return;
            }
            PlaySoundEffect(3);
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 6);
            work->mNextSceneFunc = RecipeSelectInit;
            gStepSelectState = STEP_SELECT_PICKED;
            work->mState = 2;
            break;
        case 0x63:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gStepSelectNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}

void AdvanceCheerBubble(void) {
    struct CheerBubbleWork *work;
    s32 state;
    struct Picture *newPicture;
    s32 popFrame;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    s32 shrinkFrame;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;
    s32 request;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gCheerBubbleFiles, 9, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 1);
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            if (gStepCheerRequest == 0) {
                return;
            }
            if (gStepSelectState > STEP_SELECT_READY) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x1e) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = 1;
            work->mShownCheerRequest = gStepCheerRequest;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            popFrame = work->mStateFrames;
            if (popFrame <= 9) {
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                growingPictureCopy = work->mPicture;
                growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintStepCheer(work);
                return;
            }
            if (popFrame <= 0xb) {
                settlingPicture = work->mPicture;
                settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                settlingPictureCopy = work->mPicture;
                settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            restingPicture = work->mPicture;
            restingPicture->mScaleX = restingPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            shrinkFrame = work->mStateFrames;
            if (shrinkFrame <= 2) {
                swellingPicture = work->mPicture;
                swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                swellingPictureCopy = work->mPicture;
                swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                return;
            }
            if (shrinkFrame <= 9) {
                shrinkingPicture = work->mPicture;
                shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                shrinkingPictureCopy = work->mPicture;
                shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteText(PICTURE_KIND_SUB, work->mTextSlot);
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = -1;
            break;
        case 3:
            request = gStepCheerRequest;
            if (work->mShownCheerRequest != request) {
                work->mShownCheerRequest = request;
                work->mState = 2;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PrintStepCheer(struct CheerBubbleWork *work) {
    struct CookingState *cooking;
    s32 mode;
    struct RandomState *random;
    s32 textId;
    s32 request;
    s32 stepIndex;

    cooking = GetCooking();
    DeleteText(PICTURE_KIND_SUB, work->mTextSlot);
    mode = cooking->mCookMode;
    if (mode == 2) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        textId = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) != 0 ? 0x39 : 0x40;
    } else {
        request = gStepCheerRequest;
        if ((u32) (request - 2) <= 1) {
            textId = request == 2 ? 0x39 : 0x3f;
            if (cooking->mStepIndex == cooking->mStepCount - 1) {
                textId = 0x3a;
            }
        } else if (gRecipeChangePick != 0) {
            textId = 0x3e;
        } else {
            stepIndex = cooking->mStepIndex;
            if (stepIndex == 0) {
                textId = 0x39;
                if (mode == 3 && cooking->mRecipeId == cooking->mBaseRecipeId) {
                    textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
                }
            } else if (stepIndex == cooking->mStepCount - 1) {
                textId = 0x3a;
                if (mode == 3 && cooking->mRecipeId == cooking->mMixRecipeId) {
                    textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
                }
            } else {
                textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
            }
        }
    }
    SetupTextParams(textId);
    work->mTextSlot = CreateTextFromTable(textId, &gStepSelectSubFontFiles);
}

void AdvanceStepPickEffect(void) {
    struct StepPickEffectWork *work;
    s32 state;
    s32 turnFrames;
    struct Picture *turnPicture;
    s32 fadeFrames;
    struct Picture *fadePicture;
    s32 alphaFrames;
    s32 spinFrames;
    struct Picture *spinPicture;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 0x4b, -1, PICTURE_ROTATED);
            PlacePicture(work->mFrontPicture, 0x80, 0x98, 0x25);
            SetPictureAlpha(work->mFrontPicture, 0x1b);
            work->mMiddlePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 0x4a, -1, PICTURE_ROTATED);
            PlacePicture(work->mMiddlePicture, 0x80, 0x98, 0x26);
            work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mMiddlePicture, 0);
            work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 0x49, -1, PICTURE_ROTATED);
            PlacePicture(work->mBackPicture, 0x80, 0x98, 0x27);
            work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mBackPicture, 0);
            work->mState = (u32) work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            turnFrames = work->mStateFrames;
            if (turnFrames % 3 == 0) {
                turnPicture = work->mFrontPicture;
                turnPicture->mAngle = turnPicture->mAngle + 0x1ffe;
                work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
                work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            }
            SetPictureAlpha(work->mMiddlePicture, 0x17);
            SetPictureAlpha(work->mBackPicture, 0x13);
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 3 == 0) {
                fadePicture = work->mFrontPicture;
                fadePicture->mAngle = fadePicture->mAngle + 0x1ffe;
                work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
                work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            }
            alphaFrames = work->mStateFrames;
            if (0x1f - (alphaFrames << 1) <= 0) {
                work->mStateFrames = 0;
                work->mState = 0x63;
                return;
            }
            SetPictureAlpha(work->mFrontPicture, 0x1f - alphaFrames);
            SetPictureAlpha(work->mMiddlePicture, 0x1f - work->mStateFrames);
            SetPictureAlpha(work->mBackPicture, 0x1f - work->mStateFrames);
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            spinFrames = work->mStateFrames;
            if (spinFrames % 3 != 0) {
                return;
            }
            spinPicture = work->mFrontPicture;
            spinPicture->mAngle = spinPicture->mAngle + 0x1ffe;
            work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
            work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mFrontPicture));
            FreePictureAndClearPointer((&work->mMiddlePicture));
            FreePictureAndClearPointer((&work->mBackPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
