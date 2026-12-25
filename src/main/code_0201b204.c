#include "main/code_0201b204.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201b118.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void (*gStepSelectNextScene)();
s32 gRebuildStepCards;
struct PictureFiles gStepSelectFiles;

s32 gStepArrowBusy;
s32 gStepArrowMovedBits;
struct PictureFiles gStepCardFiles;

void CreateStepArrows(void) {
    s32 arrowIndex;

    GetCooking();
    for (arrowIndex = 0; arrowIndex < 2; arrowIndex++) {
        AddTask(AdvanceStepArrow, 0x10)->mUnk_24 = arrowIndex;
    }
}

void AdvanceStepArrow(void) {
    struct CookingState *cooking;
    struct StepArrowWork *work;
    s32 movedBits;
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
    s32 downIndex;
    s32 upIndex;

    cooking = GetCooking();
    work = GetCurrentTask();
    movedBits = gStepArrowMovedBits;
    if (movedBits != 0 && (movedBits & (1 << work->mArrowIndex)) != 0) {
        gStepArrowMovedBits = 0;
    }
    state = work->mState;
    switch (state) {
        case 0:
            gStepArrowBusy = FALSE;
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, -1, work->mArrowIndex + 0xa, PICTURE_SCALED);
            if (work->mArrowIndex == 0) {
                PlacePicture(work->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(work->mPicture, 0xf2, 0x7e, 9);
            }
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            if (CanStepArrowMove(work, cooking) == FALSE) {
                work->mState = 3;
            } else {
                work->mState = work->mState + 1;
            }
            break;
        case 1:
            gStepArrowBusy = TRUE;
            work->mStateFrames = work->mStateFrames + 1;
            popFrame = work->mStateFrames;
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
            gStepArrowBusy = FALSE;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            gStepArrowBusy = TRUE;
            if (work->mPicture->mScaleX == 0) {
                work->mState = 0x63;
                return;
            }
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
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = 0x63;
            } else {
                work->mState = 3;
            }
            gStepArrowBusy = FALSE;
            break;
        case 3:
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = 2;
                return;
            }
            if (IsPicturePressed(work->mPicture, gStepArrowBusy) == 0 && gStepArrowMovedBits == 0) {
                return;
            }
            if (gStepArrowMovedBits == 0) {
                if (work->mArrowIndex == 0) {
                    downIndex = cooking->mStepIndex;
                    if (downIndex == 0) {
                        return;
                    }
                    cooking->mStepIndex = downIndex - 1;
                } else {
                    upIndex = cooking->mStepIndex;
                    if (upIndex == cooking->mStepCount - 1) {
                        return;
                    }
                    cooking->mStepIndex = upIndex + 1;
                }
                gStepArrowMovedBits = 1 << work->mArrowIndex;
                RefreshCurrentStep();
                PrintStepInfo();
                PlaySoundEffect(7);
            }
            if (CanStepArrowMove(work, cooking) == FALSE) {
                if (work->mPicture->mScaleX == 0) {
                    return;
                }
                gStepArrowBusy = TRUE;
                PlaySoundEffect(0x16);
                work->mState = 2;
                return;
            }
            if (work->mPicture->mScaleX != 0) {
                return;
            }
            gStepArrowBusy = TRUE;
            PlaySoundEffect(0x15);
            work->mState = 1;
            break;
    }
}

BOOL CanStepArrowMove(struct StepArrowWork *work, struct CookingState *cooking) {
    if (work->mArrowIndex == 0) {
        if (cooking->mStepIndex == 0) {
            return FALSE;
        }
    } else if (cooking->mStepIndex == cooking->mStepCount - 1) {
        return FALSE;
    }
    return TRUE;
}

void CreateStepCards(s32 first) {
    s32 i;
    struct CookingState *cooking;

    i = first;
    cooking = GetCooking();
    if (cooking->mSteps[i].mStepId == 0) {
        return;
    }
    do {
        AddTask(AdvanceStepCard, 0x10)->mUnk_24 = i;
        i++;
    } while (cooking->mSteps[i].mStepId != 0);
}

void AdvanceStepCard(void) {
    s16 posX;
    s16 posY;
    struct CookingState *cooking;
    struct StepCardWork *work;
    s32 selectState;
    struct Picture *picture;
    s32 axis;
    s32 scaleX;
    s32 scaleY;
    u16 newScaleX;
    u16 newScaleY;
    s32 shrinking;
    struct Picture *smallPicture;
    s32 flippedToGrow;
    struct Picture *largePicture;
    s32 flippedToShrink;
    struct Picture *restScalePicture;
    struct RandomState *random;
    s32 moveFrames;
    s32 movingBack;
    struct Picture *lowPicture;
    s32 flippedForward;
    struct Picture *highPicture;
    s32 flippedBack;
    struct Picture *restPicture;
    struct RandomState *moveRandom;

    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gStepCardFiles,
                              GetStepInfo(cooking->mSteps[work->mStepIndex].mStepId)->mGameKind, -1, PICTURE_SCALED);
            PlaceStepCard(work);
            work->mState = work->mState + 1;
            break;
        case 1:
            selectState = gStepSelectState;
            if (selectState <= STEP_SELECT_READY) {
                if (gStepArrowMovedBits != 0) {
                    PlaceStepCard(work);
                    work->mWaitFrames = work->mWaitFrames + 1;
                }
                if (gRebuildStepCards != FALSE && cooking->mStepIndex <= work->mStepIndex) {
                    work->mState = 0x63;
                }
                if (work->mStepIndex - cooking->mStepIndex == 0 &&
                    IsPicturePressed(work->mPicture, gRecipeChangePick | gStepSelectState) != 0) {
                    PlaySoundEffect(2);
                    AddTask(AdvanceStepPickEffect, 0x10);
                    work->mNextSceneFunc = cooking->mStepInfo->mSceneFunc;
                    gStepSelectState = STEP_SELECT_PICKED;
                }
            } else if (selectState == STEP_SELECT_LEAVING && work->mNextSceneFunc != NULL) {
                work->mState = 0xc7;
            }
            picture = work->mPicture;
            axis = work->mStretchAxis;
            scaleX = picture->mScaleX;
            scaleY = picture->mScaleY;
            posX = picture->mX;
            posY = picture->mY;
            if (axis != -1) {
                if (work->mShrinking != FALSE) {
                    newScaleX = scaleX - 0x100;
                    newScaleY = scaleY - 0x100;
                } else {
                    newScaleX = scaleX + 0x100;
                    newScaleY = scaleY + 0x100;
                }
                if (axis == 0) {
                    picture->mScaleX = newScaleX;
                    work->mPicture->mScaleY = newScaleY;
                } else if (axis == 1) {
                    picture->mScaleX = newScaleX;
                } else if (axis == 2) {
                    picture->mScaleY = newScaleY;
                }
                shrinking = work->mShrinking;
                if (shrinking != FALSE) {
                    smallPicture = work->mPicture;
                    if (smallPicture->mScaleX < 0xc00 || smallPicture->mScaleY < 0xc00) {
                        flippedToGrow = shrinking == FALSE;
                        work->mShrinking = flippedToGrow;
                        work->mStretchTurnCount = work->mStretchTurnCount + 1;
                    }
                } else {
                    largePicture = work->mPicture;
                    if (largePicture->mScaleX > 0x1400 || largePicture->mScaleY > 0x1400) {
                        flippedToShrink = shrinking == FALSE;
                        work->mShrinking = flippedToShrink;
                        work->mStretchTurnCount = work->mStretchTurnCount + 1;
                    }
                }
                if (work->mStretchTurnCount >= 2) {
                    restScalePicture = work->mPicture;
                    if (restScalePicture->mScaleX == 0x1000 && restScalePicture->mScaleY == 0x1000) {
                        work->mStretchTurnCount = 0;
                        random = GetRandomState();
                        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                        work->mStretchAxis = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10);
                    }
                }
            }
            if (work->mMoveAxis == -1) {
                return;
            }
            work->mMoveFrames = work->mMoveFrames + 1;
            moveFrames = work->mMoveFrames;
            if (moveFrames % 3 != 0) {
                return;
            }
            if (work->mMoveBack != FALSE) {
                posX--;
                posY--;
            } else {
                posX++;
                posY++;
            }
            if (work->mMoveAxis == 0) {
                work->mPicture->mX = posX;
            } else {
                work->mPicture->mY = posY;
            }
            movingBack = work->mMoveBack;
            if (movingBack != FALSE) {
                lowPicture = work->mPicture;
                if (lowPicture->mX < work->mBaseX - 1 || lowPicture->mY < work->mBaseY - 1) {
                    flippedForward = movingBack == FALSE;
                    work->mMoveBack = flippedForward;
                    work->mMoveTurnCount = work->mMoveTurnCount + 1;
                }
            } else {
                highPicture = work->mPicture;
                if (highPicture->mX > work->mBaseX + 1 || highPicture->mY > work->mBaseY + 1) {
                    flippedBack = movingBack == FALSE;
                    work->mMoveBack = flippedBack;
                    work->mMoveTurnCount = work->mMoveTurnCount + 1;
                }
            }
            if (work->mMoveTurnCount < 2) {
                return;
            }
            restPicture = work->mPicture;
            if (restPicture->mX != work->mBaseX) {
                return;
            }
            if (restPicture->mY != work->mBaseY) {
                return;
            }
            work->mMoveTurnCount = 0;
            moveRandom = GetRandomState();
            moveRandom->mValue = moveRandom->mMultiplier * moveRandom->mValue + moveRandom->mIncrement;
            work->mMoveAxis = (u16) ((u32) ((moveRandom->mValue >> 0x10) * 2) >> 0x10);
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
        case 0xc7:
            work->mWaitFrames = work->mWaitFrames + 1;
            if (work->mWaitFrames <= 0x14) {
                return;
            }
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            cooking->mSteps[cooking->mStepIndex].mResult = 2;
            gStepSelectNextScene = work->mNextSceneFunc;
            cooking->mStepStatus = 1;
            StopMusic();
            break;
    }
}

// Places the card of one step from its distance to the current step.
void PlaceStepCard(struct StepCardWork *work) {
    s32 offset;
    s32 distance;
    struct RandomState *stretchRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    s16 posX;
    struct Picture *clampedPicture;
    struct Picture *scaledPicture;
    struct Picture *placedPicture;
    s32 centerDistance;

    offset = work->mStepIndex - GetCooking()->mStepIndex;
    distance = offset < 0 ? -offset : offset;
    if (offset == 0) {
        stretchRandom = GetRandomState();
        stretchRandom->mValue = stretchRandom->mMultiplier * stretchRandom->mValue + stretchRandom->mIncrement;
        work->mStretchAxis = (u16) ((u32) ((stretchRandom->mValue >> 0x10) * 3) >> 0x10);
        shrinkRandom = GetRandomState();
        shrinkRandom->mValue = shrinkRandom->mMultiplier * shrinkRandom->mValue + shrinkRandom->mIncrement;
        work->mShrinking = (u16) ((u32) ((shrinkRandom->mValue >> 0x10) * 2) >> 0x10);
        work->mMoveAxis = -1;
        work->mPicture->mScaleX = 0x1000;
        work->mPicture->mScaleY = 0x1000;
        PlacePicture(work->mPicture, (s16) (offset * 0x30 + 0x80), 0x96, 0x28);
    } else {
        work->mStretchAxis = -1;
        axisRandom = GetRandomState();
        axisRandom->mValue = axisRandom->mMultiplier * axisRandom->mValue + axisRandom->mIncrement;
        work->mMoveAxis = (u16) ((u32) ((axisRandom->mValue >> 0x10) * 2) >> 0x10);
        backRandom = GetRandomState();
        backRandom->mValue = backRandom->mMultiplier * backRandom->mValue + backRandom->mIncrement;
        work->mMoveBack = (u16) ((u32) ((backRandom->mValue >> 0x10) * 2) >> 0x10);
        posX = distance > 4 ? (s16) 0x12c : (s16) (offset * (0x30 - (distance << 2)) + 0x80);
        PlacePicture(work->mPicture, posX, 0x90, 0x28);
        work->mPicture->mScaleX = 0x1000 - distance * 0x300;
        clampedPicture = work->mPicture;
        if (clampedPicture->mScaleX > 0x1000) {
            clampedPicture->mScaleX = 0x1000;
        }
        scaledPicture = work->mPicture;
        scaledPicture->mScaleY = scaledPicture->mScaleX;
    }
    work->mUnk_34 = 0;
    work->mStretchTurnCount = work->mUnk_34;
    work->mMoveFrames = 0;
    work->mMoveTurnCount = work->mMoveFrames;
    placedPicture = work->mPicture;
    centerDistance = 0x80 - placedPicture->mX;
    if (centerDistance < 0) {
        centerDistance = -centerDistance;
    }
    SetPictureAlpha(placedPicture, 0x1f - centerDistance / 7);
    work->mBaseX = work->mPicture->mX;
    work->mBaseY = work->mPicture->mY;
}
