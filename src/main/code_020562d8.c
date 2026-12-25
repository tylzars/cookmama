#include "main/code_020562d8.h"
#include "code_020775bc.h"
#include "fixed_arctangent.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void (*gMakeShapeNextScene)();

void MakeShapeWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0xc0, 0x60, 2, -1);
    *update = MakeShapePlay;
}

// Tosses the food from one hand to the other; thirteen tosses make one shape.
void MakeShapePlay(void) {
    struct MakeShapeWork *work;
    struct TouchState *touch;
    s32 state;
    BOOL done;
    s32 shown;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mState;
    done = FALSE;
    if (state == MAKE_SHAPE_WAIT_GRAB) {
        if ((work->mTossCount & 1) == 1) {
            if (IsPictureDown(work->mLeftHandPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        } else {
            if (IsPictureDown(work->mRightHandPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        }
    } else if (state == MAKE_SHAPE_SWIPE) {
        if (touch->mTouch == 0) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
            work->mState = MAKE_SHAPE_WAIT_GRAB;
        } else if ((work->mTossCount & 1) == 1) {
            if (touch->mX > work->mTouchStartX) {
                work->mState = state + 1;
            }
        } else {
            if (touch->mX < work->mTouchStartX) {
                work->mState = state + 1;
            }
        }
    } else if (state == MAKE_SHAPE_THROW) {
        if ((work->mTossCount & 1) == 1) {
            SetPictureAnim(work->mLeftHandPicture, 0);
            SetPictureAnim(work->mRightHandPicture, 3);
        } else {
            SetPictureAnim(work->mLeftHandPicture, 1);
            SetPictureAnim(work->mRightHandPicture, 2);
        }
        work->mState++;
    } else if (state == MAKE_SHAPE_IN_AIR) {
        work->mStateFrames++;
        if (work->mStateFrames == 5) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            if ((work->mTossCount & 1) == 1) {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 1);
            } else {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 2);
            }
            work->mFoodPicture->mX = 0x80;
            work->mStateFrames = 0;
            work->mState++;
        }
    } else if (state == MAKE_SHAPE_CATCH) {
        work->mStateFrames++;
        if (work->mStateFrames == 2) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            SetPictureCell(work->mFoodPicture, shown / 3 * 3);
            work->mFoodPicture->mX = (work->mTossCount & 1) == 1 ? 0xe0 : 0x20;
            work->mStateFrames = 0;
            PlaySoundEffect(0x4f);
            work->mTossCount++;
            if (work->mTossCount == 0xd) {
                work->mTossCount = 0;
                work->mState++;
            } else {
                if ((work->mTossCount & 1) == 1) {
                    ShowYaji(0x40, 0x60, -3, -1);
                } else {
                    ShowYaji(0xc0, 0x60, -2, -1);
                }
                work->mState = MAKE_SHAPE_WAIT_GRAB;
            }
        }
    } else if (state == MAKE_SHAPE_FINISH) {
        if (work->mStateFrames == 0) {
            if (GetCooking()->mCookMode == 4) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            } else if (work->mShapeCount < 4) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            }
        }
        work->mStateFrames++;
        if (work->mStateFrames <= 0x18 && work->mTossCount != 0) {
            work->mRightHandPicture->mX = 0xc8 - FX_SinIdx((work->mStateFrames << 0xf) / 0x18) * 0x30 / 0x1000;
        }
        work->mLeftHandPicture->mX = 0x38 - FX_SinIdx((work->mStateFrames << 0xf) / 0x1e) * 0x40 / 0x1000;
        if (work->mStateFrames <= 0x10) {
            if (work->mStateFrames == 0x10) {
                SetPictureAnim(work->mLeftHandPicture, 0);
                work->mShapeCount++;
                IncrementPieceCounter();
            }
            work->mFoodPicture->mX = 0x20 - FX_SinIdx((work->mStateFrames << 0xf) / 0x1e) * 0x40 / 0x1000;
        } else if (work->mStateFrames == 0x19) {
            SetPictureCell(work->mFoodPicture, 0);
            work->mFoodPicture->mX = 0xe0;
        } else if (work->mStateFrames == 0x1e) {
            work->mTossCount = 0;
            work->mStateFrames = 0;
            work->mState = MAKE_SHAPE_WAIT_GRAB;
            ShowYaji(0xc0, 0x60, -2, -1);
        }
    }
    if (GetCooking()->mCookMode == 4) {
        if (GetClockState() == CLOCK_TIME_UP && work->mState < MAKE_SHAPE_THROW) {
            done = TRUE;
        }
    } else if ((GetClockState() == CLOCK_TIME_UP && work->mState < MAKE_SHAPE_THROW) || work->mShapeCount == 5) {
        done = TRUE;
    }
    if (done != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    if (IsPictureAnimFinished(work->mLeftHandPicture) == 0) {
        work->mLeftHandPicture->mCellAnim->mActive = 0;
    }
    if (IsPictureAnimFinished(work->mRightHandPicture) == 0) {
        work->mRightHandPicture->mCellAnim->mActive = 0;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MakeShapeWaitEnd;
}

void MakeShapeWaitEnd(void) {
    struct MakeShapeWork *work;
    struct CookingState *cooking;
    s32 shapes;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mShapeCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            shapes = work->mShapeCount;
            if (shapes == 5) {
                RecordStepResult(0);
            } else if (shapes >= 4) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gMakeShapeNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

static inline u16 MakeShapeRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void MakeShapePieceInit(void) {
    struct MakeShapePieceWork *work;
    s32 angle;
    s32 radius;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeSp10Files, 0xd, -1, 0);
    work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeSp10Files, 0xe, -1, 0);
    angle = (u16) ((work->mIndex << 0x10) / 5);
    radius = MakeShapeRandom(8) + 0x10;
    work->mPicture->mX = radius * FX_SinIdx(angle) / 0x1000 + 0x80;
    radius = MakeShapeRandom(8) + 8;
    work->mPicture->mY = radius * FX_CosIdx(angle) / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x1e;
    work->mBackPicture->mX = work->mPicture->mX;
    work->mBackPicture->mY = work->mPicture->mY;
    work->mBackPicture->mPriority = 0x28;
    work->mUpdateCallback = AdvanceMakeShapePiece;
}

void AdvanceMakeShapePiece(void) {
    struct MakeShapePieceWork *work;

    work = GetCurrentTask();
    if (GetCooking()->mCookMode == 4) {
        return;
    }
    if (work->mWork->mShapeCount != work->mIndex) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAndClearPointer(&work->mPicture);
    FreePictureAndClearPointer(&work->mBackPicture);
    work->mRemoveRequested = TRUE;
}
