#include "main/code_0205bfd4.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0205b34c.h"
#include "main/code_0206e6a4.h"

void (*gCutSquidNextScene)();
struct PictureFiles gCutSquidSp10Files;

void (*gCutSquidStrokes[10])() = {AdvanceCutSquidPullRight,      AdvanceCutSquidStrokeRising,
                                  AdvanceCutSquidStrokeFalling,  AdvanceCutSquidStrokeAcross,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical};

void CutSquidCreatePictures(void) {
    struct CutSquidWork *work = GetCurrentTask();
    s16 i;
    s32 images[11] = {10, 4, 6, 7, 16, 17, 18, 19, 20, 21, 22};

    for (i = 0; i < 0xb; i++) {
        work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidSp10Files, images[i], -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i]->mX = 0x68;
        work->mPictures[i]->mY = 0x60;
        work->mPictures[i]->mPriority = i == 1 ? 0x1e : 0x14;
        if (i >= 4) {
            work->mPictures[i]->mAlpha = 0;
        }
    }
}

void CutSquidWaitStart(void) {
    struct CutSquidWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mGuideTask = (struct GuideWork *) AddTask(CutSquidGuideInit, 0x15);
    work->mUpdateCallback = CutSquidPlay;
}

void CutSquidPlay(void) {
    struct CutSquidWork *work;

    work = GetCurrentTask();
    gCutSquidStrokes[work->mStrokeIndex]();
    if ((work->mDragState == CUT_SQUID_DRAG_DONE || GetClockState() != CLOCK_TIME_UP) && work->mStrokeIndex != 0xa) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutSquidWaitEnd;
}

void CutSquidWaitEnd(void) {
    struct CutSquidWork *work;
    s32 count;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        count = work->mStrokeIndex;
        if (count == 0xa) {
            RecordStepResult(0);
        } else if (count >= 8) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gCutSquidNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceCutSquidPullRight(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (IsPicturePressed(work->mPictures[1], 0) == 0) {
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        work->mPictures[1]->mX = 0x6c;
        work->mGuideTask->mState = 1;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            if (touch->mX - work->mPrevTouchX <= 0x18) {
                return;
            }
            PlaySoundEffect(0x68);
            work->mDragState = CUT_SQUID_DRAG_DONE;
            return;
        }
        work->mPictures[1]->mX = 0x68;
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[1];
    picture->mX = picture->mX + 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[1]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = 4;
}

void AdvanceCutSquidStrokeRising(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    s32 angle;
    s32 dragAngle;
    s32 dragY;
    s32 dragX;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x900) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if ((u32) angle >= 0x6000 && (u32) angle <= 0x8000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if ((u32) angle >= 0xe000 && angle <= 0x10000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - (work->mPrevTouchX - 2));
            if ((u32) dragAngle >= 0xe000 && dragAngle <= 0x10000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(8);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 4;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 4;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX + 2));
            if (backAngle >= 0x6000 && backAngle <= 0x8000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(8);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 4;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 4;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[2];
    picture->mY = picture->mY - 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[2]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = 5;
}

void AdvanceCutSquidStrokeFalling(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u32 angle;
    s32 dragY;
    s32 dragX;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x900) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if (angle >= 0x8000 && angle <= 0xa000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle <= 0x2000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            if (FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX - 2)) <= 0x2000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(7);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 5;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 5;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - (work->mPrevTouchX + 2));
            if (backAngle >= 0x8000 && backAngle <= 0xa000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(7);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 5;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 5;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[3];
    picture->mY = picture->mY + 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[3]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = 6;
}

void AdvanceCutSquidStrokeAcross(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u16 angle;
    u16 dragAngle;
    s32 dragY;
    s32 dragX;
    u16 backAngle;
    s32 backY;
    s32 backX;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x400) {
            return;
        }
        if (distanceSquared > 0x1000) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX) + 0x4000;
        if (angle >= 0x3000 && angle <= 0x5000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle >= 0xb000 && angle <= 0xd000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - work->mPrevTouchY, touch->mX - (work->mPrevTouchX + 2)) + 0x4000;
            if (dragAngle >= 0xb000 && dragAngle <= 0xd000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x1000) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                SetPictureAnim(work->mPictures[0], 0);
                CutSquidShowStrokeMark(5);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 6;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 6;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - work->mPrevTouchY, touch->mX - (work->mPrevTouchX - 2)) + 0x4000;
            if (backAngle >= 0x3000 && backAngle <= 0x5000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x1000) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                SetPictureAnim(work->mPictures[0], 0);
                CutSquidShowStrokeMark(5);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = 6;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = 6;
        return;
    }
    if (IsPictureAnimFinished(work->mPictures[0]) == 0) {
        return;
    }
    work->mPictures[0]->mAlpha = 0;
    for (i = 4; i <= 0xa; i++) {
        work->mPictures[i]->mAlpha = 0x1f;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = 7;
}
