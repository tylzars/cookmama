#include "main/code_0206aa8c.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_02055e74.h"
#include "main/code_020590d4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void (*gSushiRiceNextScene)();
struct PictureFiles gSushiRiceSp00Files;
struct PictureFiles gSushiRiceSp01Files[1];
struct PictureFiles gSushiRiceSp10Files[1];

void (*gSushiRicePlayFuncs[6])() = {AdvanceSushiRiceCircle, AdvanceSushiRiceFanIn,  AdvanceSushiRiceWaitBlow,
                                    AdvanceSushiRiceStroke, AdvanceSushiRiceFanOut, NopSushiRiceDone};

void SushiRiceCreatePictures(void) {
    struct SushiRiceWork *work;
    struct Picture *backPicture;

    work = GetCurrentTask();
    backPicture = CreatePicture(1, &gSushiRiceSp00Files, 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 0x3c;
    work->mFanPicture = CreatePicture(1, gSushiRiceSp01Files, 6, -1, 0x10);
    work->mFanPicture->mX = -0x18;
    work->mFanPicture->mY = 0x80;
    work->mFanPicture->mPriority = 0xf;
    work->mFanPicture->mAlpha = 0;
    work->mBlowPromptPicture = CreatePicture(1, gSushiRiceSp10Files, 0x11, -1, 0);
    work->mBlowPromptPicture->mX = 0x80;
    work->mBlowPromptPicture->mY = 0x60;
    work->mBlowPromptPicture->mPriority = 0xa;
    work->mBlowPromptPicture->mAlpha = 0;
}

void SushiRiceWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *updateCallback = SushiRicePlay;
}

void SushiRicePlay(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    gSushiRicePlayFuncs[work->mState]();
    if (work->mState == 4) {
        return;
    }
    if (GetClockState() != 2 && work->mState != 5) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(0);
    work->mUpdateCallback = SushiRiceWaitEnd;
}

void SushiRiceWaitEnd(void) {
    struct SushiRiceWork *work;
    struct CookingState *cooking;
    s32 roundCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mRoundCount == 4) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            roundCount = work->mRoundCount;
            if (roundCount == 4) {
                RecordStepResult(0);
            } else if (roundCount >= 3) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gSushiRiceNextScene = AdvanceCooking;
        work->mRemoveRequested = 1;
    }
}

void AdvanceSushiRiceCircle(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        AddTask(AdvanceSushiRiceButtonShow, 0x11)->mUnk_20 = (struct Unk0206c5e8W *) work;
        work->mStateFrames = 1;
    }
    if (work->mStrokeCount != 0) {
        work->mStrokeCount = 0;
        work->mStateFrames = 0;
        work->mState = 1;
    }
}

void AdvanceSushiRiceFanIn(void) {
    struct SushiRiceWork *work;
    s32 frames;
    s32 offset;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mFanPicture->mAlpha = 0x10;
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    offset = data_0207c53c[(frames << 0xe) / 0x1e >> 4].mUnk_00[0] * 0x58;
    work->mFanPicture->mX = offset / 0x1000 - 0x18;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    work->mStateFrames = 0;
    work->mState = 2;
    work->mBlowPromptPicture->mAlpha = 0x1f;
}

void AdvanceSushiRiceWaitBlow(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    if (GetMicSample() < 0xa) {
        return;
    }
    work->mCircleAngle = 0;
    work->mBlowPromptPicture->mAlpha = 0;
    SetPictureAnim(work->mFanPicture, 1);
    PlaySoundEffect(0x3e);
    work->mFanPicture->mAlpha = 0x1f;
    work->mState = 3;
}

void AdvanceSushiRiceStroke(void) {
    struct SushiRiceWork *work;
    struct TouchState *touch;
    s32 strokeState;
    s32 startX;
    s32 columnX;
    u32 startY;
    s32 dragY;
    s32 dragColumnX;
    s32 dragX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        work->mGuideTask->mState = work->mStrokeCount + 4;
    }
    work->mStateFrames = work->mStateFrames + 1;
    strokeState = work->mStrokeState;
    if (strokeState == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        columnX = (work->mStrokeCount << 4) + 0x60;
        startX = touch->mX;
        if (startX < columnX - 0x18) {
            return;
        }
        if (startX > columnX + 0x18) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x30) {
            return;
        }
        if (startY < 0x20) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mStrokeState = 1;
        work->mLastTouchY = touch->mY;
        return;
    }
    if (strokeState == 1) {
        if (touch->mTouch != 1) {
            work->mStrokeState = 0;
            work->mGuideTask->mState = 3;
            return;
        }
        dragColumnX = (work->mStrokeCount << 4) + 0x60;
        dragY = touch->mY;
        if (dragY < work->mLastTouchY) {
            work->mStrokeState = 0;
            work->mGuideTask->mState = 3;
            return;
        }
        dragX = touch->mX;
        if (dragX >= dragColumnX - 0x18 && dragX <= dragColumnX + 0x18) {
            if ((u32) dragY >= 0x98) {
                PlaySoundEffect(0x7d);
                work->mStrokeState = 2;
                work->mCircleAngle = 1;
            }
            work->mLastTouchY = touch->mY;
            return;
        }
        work->mStrokeState = 0;
        work->mGuideTask->mState = 3;
        return;
    }
    work->mStateFrames = 0;
    work->mStrokeState = 0;
    work->mCircleAngle = 0;
    FreePictureAnim(work->mFanPicture);
    StopSound(0x3e);
    SetPictureCell(work->mFanPicture, 6);
    work->mFanPicture->mAlpha = 0x10;
    work->mState = 2;
    work->mStrokeCount = work->mStrokeCount + 1;
    if (work->mStrokeCount == 5) {
        work->mStrokeCount = 0;
        work->mRoundCount = work->mRoundCount + 1;
        if (work->mRoundCount == 4) {
            work->mState = 4;
        } else {
            work->mBlowPromptPicture->mAlpha = 0x1f;
        }
        return;
    }
    work->mBlowPromptPicture->mAlpha = 0x1f;
}

void AdvanceSushiRiceFanOut(void) {
    struct SushiRiceWork *work;
    s32 frames;
    s32 offset;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mFanPicture->mAlpha = 0x10;
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    offset = data_0207c53c[(frames << 0xe) / 0x1e >> 4].mUnk_00[0] * 0x58;
    work->mFanPicture->mX = 0x40 - offset / 0x1000;
    if (work->mStateFrames == 0x1e) {
        work->mStateFrames = 0;
        work->mState = 5;
    }
}

void NopSushiRiceDone(void) {
    GetCurrentTask();
}

void SushiRicePieceInit(void) {
    struct SushiRicePieceWork *work;
    s32 index;
    s32 ringCount;
    s32 radius;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(1, gSushiRiceSp10Files, 0, -1, 0);
    work->mBackPicture = CreatePicture(1, gSushiRiceSp10Files, 1, -1, 0);
    index = work->mIndex;
    if (index >= 4) {
        index -= 4;
        ringCount = 8;
        radius = 0x20;
    } else {
        ringCount = 4;
        radius = 0x10;
    }
    work->mPicture->mX =
        radius * ((s16 *) data_0207c53c)[(u16) ((index << 0x10) / ringCount) >> 4 << 1] / 0x1000 + 0x80;
    work->mPicture->mY =
        radius * ((s16 *) data_0207c53c)[((u16) ((index << 0x10) / ringCount) >> 4 << 1) + 1] / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x28;
    work->mBackPicture->mX = work->mPicture->mX;
    work->mBackPicture->mY = work->mPicture->mY;
    work->mBackPicture->mPriority = 0x32;
    work->mUpdateCallback = AdvanceSushiRicePieceWaitCircle;
}

void AdvanceSushiRicePieceWaitCircle(void) {
    struct SushiRicePieceWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = work->mPicture;
    if (0x10000 - FX_Atan2Idx(picture->mY - 0x60, picture->mX - 0x80) > work->mRiceWork->mCircleAngle) {
        return;
    }
    SetPictureCell(work->mPicture, 3);
    SetPictureCell(work->mBackPicture, 4);
    work->mUpdateCallback = AdvanceSushiRicePieceWaitStroke;
}

void AdvanceSushiRicePieceWaitStroke(void) {
    struct SushiRicePieceWork *work;
    BOOL reached;
    struct SushiRiceWork *riceWork;
    s32 column;
    s32 secondIndex;
    s32 thirdIndex;
    s32 fourthIndex;

    work = GetCurrentTask();
    riceWork = work->mRiceWork;
    reached = FALSE;
    if (riceWork->mState < 3) {
        return;
    }
    if (riceWork->mCircleAngle == 0) {
        return;
    }
    column = riceWork->mStrokeCount;
    switch (column) {
        case 0:
            if (work->mIndex == 0xa) {
                reached = TRUE;
            }
            break;
        case 1:
            secondIndex = work->mIndex;
            if (secondIndex == 9 || secondIndex == 3 || secondIndex == 0xb) {
                reached = TRUE;
            }
            break;
        case 2:
            thirdIndex = work->mIndex;
            if (thirdIndex == 8 || thirdIndex == 2 || thirdIndex == 0 || thirdIndex == 4) {
                reached = TRUE;
            }
            break;
        case 3:
            fourthIndex = work->mIndex;
            if (fourthIndex == 7 || fourthIndex == 1 || fourthIndex == 5) {
                reached = TRUE;
            }
            break;
        case 4:
            if (work->mIndex == 6) {
                reached = TRUE;
            }
            break;
    }
    if (reached == FALSE) {
        return;
    }
    SetPictureCell(work->mPicture, riceWork->mRoundCount * 3 + 6);
    SetPictureCell(work->mBackPicture, work->mRiceWork->mRoundCount * 3 + 7);
    work->mUpdateCallback = AdvanceSushiRicePieceWaitStroke;
}

void SushiRiceGuideInit(void) {
    struct SushiRiceGuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(1, &gSushiRiceSp00Files, 7, -1, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x60;
    work->mPicture->mAlpha = 0;
    work->mState = 2;
    work->mUpdateCallback = AdvanceSushiRiceGuide;
}

void AdvanceSushiRiceGuide(void) {
    struct SushiRiceGuideWork *work;
    s32 state;
    s32 phase;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state != 0) {
        if (state == 1) {
            work->mPicture->mAlpha = 0;
            work->mState = 2;
            return;
        }
        if (state == 3) {
            work->mBlinkFrames = 0;
            work->mState = 0;
            return;
        }
        if (state < 4) {
            return;
        }
        work->mPicture->mX = (state - 4 << 4) + 0x60;
        work->mBlinkFrames = 0;
        work->mState = 0;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    phase = work->mBlinkFrames << 0xf;
    alpha = data_0207c53c[phase / 32 >> 4].mUnk_00[0] * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void AdvanceSushiRiceButtonShow(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    ShowButton(0, &gSushiRiceSp00Files, 0xe0, 0x20, 4);
    *updateCallback = AdvanceSushiRiceButtonWait;
}

void AdvanceSushiRiceButtonWait(void) {
    struct SushiRiceButtonWork *work;

    work = GetCurrentTask();
    if (GetClockState() == 0) {
        return;
    }
    if (GetAndClosePressedButton() != 0) {
        return;
    }
    PlaySoundEffect(0x40);
    AddTask(SushiRiceCirclerInit, 0x11)->mUnk_20 = work->mRiceWork;
    work->mRemoveRequested = 1;
}

void SushiRiceCirclerInit(void) {
    struct SushiRiceCirclerWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(1, gSushiRiceSp01Files, 0, 0, 0);
    work->mPicture->mX = 0xd0;
    work->mPicture->mY = 0x60;
    work->mUpdateCallback = AdvanceSushiRiceCircler;
}

// Moves a picture once round a circle in 120 frames; the pieces watch its angle.
void AdvanceSushiRiceCircler(void) {
    struct SushiRiceCirclerWork *work;
    s32 frames;
    const struct Unk0207c53c *sineTable;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    work->mTurnFrames = work->mTurnFrames + 1;
    frames = work->mTurnFrames;
    work->mRiceWork->mCircleAngle = (frames << 0x10) / 0x78;
    sineTable = data_0207c53c;
    offsetX = sineTable->mUnk_00[((u16) work->mRiceWork->mCircleAngle >> 4 << 1) + 1] * 0x30;
    work->mPicture->mX = offsetX / 0x1000 + 0xa0;
    offsetY = sineTable->mUnk_00[(u16) work->mRiceWork->mCircleAngle >> 4 << 1] * 0x30;
    work->mPicture->mY = 0x60 - offsetY / 0x1000;
    if (work->mTurnFrames != 0x78) {
        return;
    }
    StopSound(0x40);
    work->mRiceWork->mStrokeCount = 1;
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = 1;
}
