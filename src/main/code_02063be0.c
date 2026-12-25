#include "main/code_02063be0.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020552c0.h"
#include "main/code_0205b34c.h"
#include "main/code_0205d8ec.h"
#include "main/code_02062f34.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void (*gFoldDumplingNextScene)();
struct PictureFiles gFoldDumplingKsp01Files;

void (*gFoldDumplingStateFuncs[8])() = {AdvanceFoldDumplingPlaceWrap, AdvanceFoldDumplingAddFilling,
                                        AdvanceFoldDumplingFoldRound, AdvanceFoldDumplingFoldTriangle,
                                        AdvanceFoldDumplingDragUp,    AdvanceFoldDumplingPressArc,
                                        AdvanceFoldDumplingSlideOut,  NopFoldDumplingState};

void FoldDumplingCreatePictures(void) {
    struct FoldDumplingWork *work;
    struct Picture *leftPicture;
    struct Picture *rightPicture;
    s32 i;

    work = GetCurrentTask();
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 0, -1, 0);
    work->mWrapPicture->mX = 0x80;
    work->mWrapPicture->mY = 0x80;
    work->mWrapPicture->mPriority = 0x16;
    work->mWrapPicture->mAlpha = 0;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 1, -1, 0);
    work->mFillingPicture->mX = 0x80;
    work->mFillingPicture->mY = 0x80;
    work->mFillingPicture->mPriority = 0x14;
    work->mFillingPicture->mAlpha = 0;
    work->mMeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 9, -1, 0);
    work->mMeatPicture->mX = 0x40;
    work->mMeatPicture->mY = 0x30;
    work->mMeatPicture->mPriority = 0x1e;
    leftPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingKsp01Files, 0, -1, 0);
    leftPicture->mX = 0x40;
    leftPicture->mY = 0x30;
    leftPicture->mPriority = 0x28;
    rightPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingKsp01Files, 4, -1, 0);
    rightPicture->mX = 0xc0;
    rightPicture->mY = 0x30;
    rightPicture->mPriority = 0x28;
    for (i = 0; i < 5; i++) {
        work->mWrapTasks[i] = (struct FoldDumplingWrapWork *) AddTask(FoldDumplingWrapInit, 0x10);
        work->mWrapTasks[i]->mIndex = i;
    }
}

void FoldDumplingWrapInit(void) {
    struct FoldDumplingWrapWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 4, -1, 0);
    work->mPicture->mX = (work->mIndex << 2) + 0xb8;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x1e;
    work->mExitCallback = FoldDumplingWrapExit;
    work->mUpdateCallback = AdvanceFoldDumplingWrap;
}

void AdvanceFoldDumplingWrap(void) {
    struct FoldDumplingWrapWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void FoldDumplingWrapExit(struct FoldDumplingWrapWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void FoldDumplingWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = FoldDumplingPlay;
}

void FoldDumplingPlay(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    gFoldDumplingStateFuncs[work->mState]();
    if (work->mState == 6 || GetClockState() != CLOCK_TIME_UP) {
        if (GetCooking()->mCookMode == 4) {
            return;
        }
        if (work->mDoneCount != 5) {
            return;
        }
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = FoldDumplingWaitEnd;
}

void FoldDumplingWaitEnd(void) {
    struct FoldDumplingWork *work;
    struct CookingState *cooking;
    s32 doneCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mDoneCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            doneCount = work->mDoneCount;
            if (doneCount == 5) {
                RecordStepResult(0);
            } else if (doneCount >= 4) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gFoldDumplingNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceFoldDumplingPlaceWrap(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0xc0, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mWrapTasks[0]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    if (GetCooking()->mCookMode != 4) {
        work->mWrapTasks[work->mDoneCount]->mHideRequested = TRUE;
    }
    work->mWrapPicture->mAlpha = 0x1f;
    work->mState = 1;
}

void AdvanceFoldDumplingAddFilling(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0x40, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mMeatPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    SetYajiState(YAJI_STATE_HIDE4);
    work->mFillingPicture->mAlpha = 0x1f;
    work->mGuideTask = (struct GuideWork *) AddTask(FoldDumplingGuideInit, 0x10);
    if (gFoldDumplingVariant != 2) {
        work->mState = 2;
    } else {
        work->mState = 3;
    }
}

void FoldDumplingGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 8, -1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x80;
    work->mPicture->mAlpha = 0;
    work->mExitCallback = FoldDumplingGuideExit;
    work->mUpdateCallback = AdvanceFoldDumplingGuide;
}

void AdvanceFoldDumplingGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 angle;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state > 0) {
        if (state == 1) {
            work->mPicture->mAlpha = 0;
            work->mState = work->mState + 1;
            return;
        }
        if (state == 3) {
            work->mBlinkFrames = 0;
            work->mState = 0;
            return;
        }
        if (state != 4) {
            return;
        }
        SetPictureCell(work->mPicture, 6);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = 0x80;
        work->mBlinkFrames = 0;
        work->mState = 0;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    angle = work->mBlinkFrames << 0xf;
    alpha = data_0207c53c[angle / 0x20 >> 4].mUnk_00[0] * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void FoldDumplingGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void AdvanceFoldDumplingFoldRound(void) {
    struct FoldDumplingWork *work;
    s32 step;
    struct TouchState *touch;
    s32 startDy;
    s32 startDx;
    s32 startDistanceSquared;
    u16 startAngle;
    struct Task *startTrail;
    s32 middleDy;
    s32 middleDx;
    s32 distanceSquared;
    u16 angle;
    s32 moveX;
    s32 moveY;
    s32 moveSquared;
    s32 moveAngle;
    s32 covered;
    s32 cosine;
    s32 sine;
    s32 stepX;
    s32 stepY;
    s32 offsetX;
    s32 offsetY;
    s32 priority;
    u16 trailX;
    u16 trailY;
    struct Task *trail;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == 0) {
        if (GetPressedTouch()->mPressed != 1) {
            return;
        }
        startDx = touch->mX - 0x80;
        startDy = touch->mY - 0x80;
        startDistanceSquared = startDx * startDx + startDy * startDy;
        if (startDistanceSquared > 0xe10) {
            return;
        }
        if (startDistanceSquared < 0x400) {
            return;
        }
        startAngle = FX_Atan2Idx(startDy, startDx) + 0x8000;
        if (startAngle > 0x1000) {
            return;
        }
        PlaySoundEffect(0x1c);
        startTrail = AddTask(FoldDumplingTrailInit, 0x10);
        startTrail->mUnk_28 = touch->mX;
        startTrail->mUnk_2c = (s32 *) touch->mY;
        work->mStep = 1;
        work->mPrevStrokeAngle = startAngle;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            work->mGuideTask->mState = 3;
        } else {
            middleDx = touch->mX - 0x80;
            middleDy = touch->mY - 0x80;
            distanceSquared = middleDx * middleDx + middleDy * middleDy;
            if (distanceSquared <= 0xe10 && distanceSquared >= 0x400) {
                angle = FX_Atan2Idx(middleDy, middleDx) + 0x8000;
                if (angle < work->mPrevStrokeAngle - 0x400 || angle - work->mPrevStrokeAngle > 0x8000) {
                    work->mStep = 0;
                    work->mGuideTask->mState = 3;
                } else {
                    if (angle >= 0x7800 && angle <= 0x9000) {
                        work->mStep = 2;
                    }
                    work->mPrevStrokeAngle = angle;
                    moveX = touch->mX - work->mPrevTouchX;
                    moveY = touch->mY - work->mPrevTouchY;
                    moveSquared = moveX * moveX + moveY * moveY;
                    moveAngle = FX_Atan2Idx(moveY, moveX);
                    covered = 0;
                    if (moveSquared > 0) {
                        cosine = ((s16 *) data_0207c53c)[(moveAngle >> 4 << 1) + 1];
                        sine = ((s16 *) data_0207c53c)[moveAngle >> 4 << 1];
                        if (moveSquared > 0) {
                            stepX = cosine << 2;
                            stepY = sine << 2;
                            offsetX = 0;
                            offsetY = 0;
                            priority = 0x10;
                            do {
                                trailX = work->mPrevTouchX + offsetX / 0x1000;
                                trailY = work->mPrevTouchY + offsetY / 0x1000;
                                trail = AddTask(FoldDumplingTrailInit, priority);
                                covered += 4;
                                trail->mUnk_28 = trailX;
                                trail->mUnk_2c = (s32 *) trailY;
                                offsetX += stepX;
                                offsetY += stepY;
                            } while (moveSquared > covered * covered);
                        }
                    }
                    work->mPrevTouchX = touch->mX;
                    work->mPrevTouchY = touch->mY;
                }
            } else {
                work->mStep = 0;
                work->mGuideTask->mState = 3;
            }
        }
        if (work->mStep == 1) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mGuideTask->mState = 4;
    work->mState = 4;
}

void AdvanceFoldDumplingFoldTriangle(void) {
    struct FoldDumplingWork *work;
    s32 step;
    struct TouchState *touch;
    s32 startDx;
    s32 startDy;
    s32 startAbsDx;
    s32 startEdge;
    u16 startAngle;
    struct Task *startTrail;
    s32 middleDx;
    s32 middleAbsDx;
    s32 middleDy;
    s32 edge;
    u16 angle;
    s32 minX;
    s32 touchX;
    s32 moveY;
    s32 moveX;
    s32 moveSquared;
    s32 moveAngle;
    s32 covered;
    s32 cosine;
    s32 sine;
    s32 stepX;
    s32 stepY;
    s32 offsetX;
    s32 offsetY;
    s32 priority;
    u16 trailX;
    u16 trailY;
    struct Task *trail;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == 0) {
        if (GetPressedTouch()->mPressed != 1) {
            return;
        }
        startDx = touch->mX - 0x80;
        startDy = touch->mY - 0x80;
        startAbsDx = startDx < 0 ? -startDx : startDx;
        startEdge = startAbsDx - 0x40;
        if (startDy > 0) {
            return;
        }
        if (startDy <= startEdge) {
            return;
        }
        if (startDx * startDx + startDy * startDy < 0x240) {
            return;
        }
        startAngle = FX_Atan2Idx(startDy, startDx) + 0x8000;
        if (startAngle > 0x1000) {
            return;
        }
        PlaySoundEffect(0x1c);
        startTrail = AddTask(FoldDumplingTrailInit, 0x10);
        startTrail->mUnk_28 = touch->mX;
        startTrail->mUnk_2c = (s32 *) touch->mY;
        work->mStep = 1;
        work->mPrevStrokeAngle = startAngle;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            work->mGuideTask->mState = 3;
        } else {
            middleDx = touch->mX - 0x80;
            middleDy = touch->mY - 0x80;
            middleAbsDx = middleDx < 0 ? -middleDx : middleDx;
            edge = middleAbsDx - 0x40;
            if (middleDy <= 0 && middleDy > edge && middleDx * middleDx + middleDy * middleDy >= 0x240) {
                angle = FX_Atan2Idx(middleDy, middleDx) + 0x8000;
                minX = work->mPrevTouchX - 2;
                touchX = touch->mX;
                if (touchX < minX) {
                    work->mStep = 0;
                    work->mGuideTask->mState = 3;
                } else {
                    if (middleDx >= 0x28) {
                        work->mStep = 2;
                    }
                    work->mPrevStrokeAngle = angle;
                    moveX = touch->mX - work->mPrevTouchX;
                    moveY = touch->mY - work->mPrevTouchY;
                    moveSquared = moveX * moveX + moveY * moveY;
                    moveAngle = FX_Atan2Idx(moveY, moveX);
                    covered = 0;
                    if (moveSquared > 0) {
                        cosine = ((s16 *) data_0207c53c)[(moveAngle >> 4 << 1) + 1];
                        sine = ((s16 *) data_0207c53c)[moveAngle >> 4 << 1];
                        if (moveSquared > 0) {
                            stepX = cosine << 2;
                            stepY = sine << 2;
                            offsetX = 0;
                            offsetY = 0;
                            priority = 0x10;
                            do {
                                trailX = work->mPrevTouchX + offsetX / 0x1000;
                                trailY = work->mPrevTouchY + offsetY / 0x1000;
                                trail = AddTask(FoldDumplingTrailInit, priority);
                                covered += 4;
                                trail->mUnk_28 = trailX;
                                trail->mUnk_2c = (s32 *) trailY;
                                offsetX += stepX;
                                offsetY += stepY;
                            } while (moveSquared > covered * covered);
                        }
                    }
                    work->mPrevTouchX = touch->mX;
                    work->mPrevTouchY = touch->mY;
                }
            } else {
                work->mStep = 0;
                work->mGuideTask->mState = 3;
            }
        }
        if (work->mStep == 1) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mGuideTask->mState = 4;
    work->mState = 4;
}

void FoldDumplingTrailInit(void) {
    struct FoldDumplingTrailWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 7, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xb;
    work->mUpdateCallback = AdvanceFoldDumplingTrail;
}
