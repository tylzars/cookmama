#include "main/code_020418e0.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#define COAT_FOODS_DRAGGING 2
#include "main/code_02040d64.h"
#include "main/code_020422b4.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

void CoatFoodsMovePiece(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;
    s32 i;
    struct RandomState *random;
    u16 xOffset;
    struct RandomState *random2;
    u16 yOffset;

    work = GetCurrentTask();
    touch = GetTouch();
    gCoatFoodsPictures[work->mPieceIndex + 6]->mX += work->mXPerFrame;
    gCoatFoodsPictures[work->mPieceIndex + 6]->mY += work->mYPerFrame;
    gCoatFoodsPictures[work->mPieceIndex + 6]->mAngle += work->mAnglePerFrame;
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames >= 0xf) {
        gCoatFoodsPictures[work->mPieceIndex + 6]->mX = work->mTargetX;
        gCoatFoodsPictures[work->mPieceIndex + 6]->mY = work->mTargetY;
        if ((u16) (s16) (work->mState - COAT_FOODS_STATE_SHOW_SWIPE) <=
            COAT_FOODS_STATE_PICK_SWIPED - COAT_FOODS_STATE_SHOW_SWIPE) {
            for (i = 0; i < 3; i++) {
                SetPictureAnim(gCoatFoodsPictures[i + 0xf], 0);
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                xOffset = ((random->mValue >> 0x10) * 0x14) >> 0x10;
                random2 = GetRandomState();
                random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
                yOffset = ((random2->mValue >> 0x10) * 0x14) >> 0x10;
                PlacePicture(gCoatFoodsPictures[i + 0xf], gCoatFoodsPictures[work->mPieceIndex + 6]->mX - 0xa + xOffset,
                             gCoatFoodsPictures[work->mPieceIndex + 6]->mY - 0xa + yOffset, 1);
            }
            if (work->mState == COAT_FOODS_STATE_PICK_SWIPED) {
                FreePictureAndClearPointer((&gCoatFoodsPictures[work->mPieceIndex + 6]));
                gCoatFoodsPictures[work->mPieceIndex + 6] = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsSp10Files, 5, -1, 0x82);
                PlacePicture(gCoatFoodsPictures[work->mPieceIndex + 6], 0x3c, 0x37, 1);
            } else if (touch->mTouch != 1) {
                SetYajiState(YAJI_STATE_START_BLINK);
            }
        }
        if (work->mState == COAT_FOODS_STATE_SHOW_CIRCLE) {
            PlaySoundEffect(0x32);
        }
        if (work->mState == COAT_FOODS_STATE_PICK) {
            gCoatFoodsPictures[work->mPieceIndex + 0xb] = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsSp00Files, 3, -1, PICTURE_SCALED);
            PlacePicture(gCoatFoodsPictures[work->mPieceIndex + 0xb],
                         gCoatFoodsPictures[work->mPieceIndex + 6]->mX - 0xa,
                         gCoatFoodsPictures[work->mPieceIndex + 6]->mY, 0xc);
            gCoatFoodsPictures[work->mPieceIndex + 0xb]->mScaleX = 0x190;
            gCoatFoodsPictures[work->mPieceIndex + 0xb]->mScaleY = 0x190;
            ((struct Unk02041fbcY *) AddTask(CoatFoodsGrowPicture, 0x15))->mPieceIndex = work->mPieceIndex;
        }
        work->mUpdateCallback = CoatFoodsPlay;
    }
    CoatFoodsUpdateSpin();
}

void CoatFoodsPlaySwipe(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;

    work = GetCurrentTask();
    touch = GetTouch();
    if (gCoatFoodsPictures[work->mPieceIndex + 6]->mY != 0x37) {
        return;
    }
    if (IsPictureDown(gCoatFoodsPictures[work->mPieceIndex + 6], 0) != 0 && (work->mFlags & COAT_FOODS_DRAGGING) == 0) {
        work->mStateFrames = 0;
        work->mTargetX = touch->mX;
        work->mFlags |= COAT_FOODS_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if ((work->mFlags & COAT_FOODS_DRAGGING) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags &= 0xfffd;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if ((touch->mX > work->mTargetX - 5 || work->mRollDirection != 1) &&
        (work->mTargetX + 5 > touch->mX || work->mRollDirection != 0)) {
        return;
    }
    work->mStateFrames = 0;
    work->mFlags &= 0xfffd;
    PlaySoundEffect(0x34);
    if (work->mRollDirection == 1) {
        SetPictureAnim(gCoatFoodsPictures[work->mPieceIndex + 6], (work->mFlags << 1) + 1);
    } else {
        SetPictureAnim(gCoatFoodsPictures[work->mPieceIndex + 6], work->mFlags << 1);
    }
    SetYajiState(YAJI_STATE_HIDE2);
    work->mXPerFrame = work->mRollDirection == 1 ? -2 : 2;
    work->mYPerFrame = 0;
    work->mTargetX = gCoatFoodsPictures[work->mPieceIndex + 6]->mX + work->mXPerFrame * 0xf;
    work->mTargetY = gCoatFoodsPictures[work->mPieceIndex + 6]->mY;
    work->mRollDirection = work->mRollDirection == 1 ? 0 : 1;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount >= 4) {
        work->mRollCount = 0;
        work->mState = COAT_FOODS_STATE_PICK_SWIPED;
        SetYajiState(YAJI_STATE_HIDE2);
        SetPictureCell(gCoatFoodsPictures[0x12], 7);
        PlacePicture(gCoatFoodsPictures[0x12], 0x64, 0x5f, 1);
    }
    work->mFlags = 1;
    work->mUpdateCallback = CoatFoodsMovePiece;
}

void CoatFoodsPlayCircle(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;
    s32 angle;
    s16 k;
    s32 flags;
    s32 dragging;
    s32 yDiff;
    s16 yShort;
    s32 xDiff;
    s16 xShort;
    s32 dragAngle;
    s16 sector;
    s32 index;
    s32 direction;
    s32 temp;
    s32 raised;
    s16 raisedSpeed;
    s32 count;
    s32 lowered;
    s16 loweredSpeed;
    s32 turns;

    work = GetCurrentTask();
    touch = GetTouch();
    if (IsPicturePressed(gCoatFoodsPictures[0xa], 0) != 0) {
        angle = FX_Atan2Idx(touch->mX - 0xbe, touch->mY - 0xbe);
        for (k = 0; k < 0x20; k++) {
            if (k * 0xffff / 0x20 <= angle && angle <= (k + 1) * 0xffff / 0x20) {
                work->mPrevSector = k;
                work->mHalfTurnSector = 0x10;
                break;
            }
        }
        work->mTargetX = touch->mX;
        work->mTargetY = touch->mY;
        work->mFlags = work->mFlags | COAT_FOODS_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
        return;
    }
    flags = work->mFlags;
    dragging = flags & COAT_FOODS_DRAGGING;
    if (dragging == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags = flags & 0xfffd;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    yDiff = touch->mY - 0x87;
    yShort = yDiff;
    xDiff = touch->mX - 0xbe;
    xShort = xDiff;
    if (xShort * xShort + yShort * yShort >= 0x510) {
        return;
    }
    dragAngle = FX_Atan2Idx(xDiff, yDiff);
    for (sector = 0; sector < 0x20; sector++) {
        if (sector * 0xffff / 0x20 <= dragAngle && dragAngle <= (sector + 1) * 0xffff / 0x20) {
            index = sector;
            break;
        }
    }
    direction = work->mRollDirection;
    if (direction == -1) {
        if ((index < 8 && work->mPrevSector > 0x18) || (temp = work->mPrevSector) < index) {
            temp = 0;
            work->mRollDirection = temp;
        } else if ((index > 0x18 && temp < 8) || temp > index) {
            temp = 1;
            work->mRollDirection = temp;
        }
    } else if (direction == 0) {
        if ((index < 8 && work->mPrevSector > 0x18) || (temp = work->mPrevSector) < index) {
            if (work->mSpinSpeed == 0) {
                work->mSpinSpeed = 1;
            }
            if (index < 8 && work->mPrevSector > 0x18) {
                work->mWrapped = 1;
            }
            temp = work->mWrapped;
            if (temp == 1 && (temp = work->mHalfTurnSector) < index) {
                PlaySoundEffect(0x3c);
                work->mSpinSpeed = work->mSpinSpeed + 1;
                work->mRollCount = work->mRollCount + 1;
                turns = work->mRollCount;
                if (turns % 2 == 0) {
                    SetPictureCell(gCoatFoodsPictures[work->mPieceIndex + 6], turns / 2 + 1);
                }
                if (work->mRollCount >= 6) {
                    work->mRollCount = 0;
                    work->mState = COAT_FOODS_STATE_PICK_CIRCLED;
                    SetYajiState(YAJI_STATE_HIDE2);
                    SetPictureCell(gCoatFoodsPictures[0x12], 8);
                    PlacePicture(gCoatFoodsPictures[0x12], 0xbe, 0x50, 1);
                }
                temp = 0;
                work->mWrapped = temp;
            }
        } else if ((index > 0x18 && temp < 8) || temp > index) {
            lowered = work->mSpinSpeed - 2;
            if (lowered >= 0) {
                loweredSpeed = lowered;
            } else {
                loweredSpeed = 0;
            }
            work->mSpinSpeed = loweredSpeed;
            work->mRollDirection = -1;
            temp = 0;
            work->mWrapped = temp;
        }
    } else if ((index > 0x18 && work->mPrevSector < 8) || (temp = work->mPrevSector) > index) {
        if (work->mSpinSpeed == 0) {
            work->mSpinSpeed = -1;
        }
        if (index > 0x18 && work->mPrevSector < 8) {
            work->mWrapped = 1;
        }
        temp = work->mWrapped;
        if (temp == 1 && (temp = work->mHalfTurnSector) > index) {
            PlaySoundEffect(0x3c);
            work->mSpinSpeed = work->mSpinSpeed - 1;
            work->mRollCount = work->mRollCount + 1;
            count = work->mRollCount;
            if (count % 2 == 0) {
                SetPictureCell(gCoatFoodsPictures[work->mPieceIndex + 6], count / 2 + 1);
            }
            if (work->mRollCount >= 6) {
                work->mRollCount = 0;
                work->mState = COAT_FOODS_STATE_PICK_CIRCLED;
                SetYajiState(YAJI_STATE_HIDE2);
                SetPictureCell(gCoatFoodsPictures[0x12], 8);
                PlacePicture(gCoatFoodsPictures[0x12], 0xbe, 0x50, 1);
            }
            temp = 0;
            work->mWrapped = temp;
        }
    } else if ((index < 8 && temp > 0x18) || temp < index) {
        raised = work->mSpinSpeed + 2;
        if (raised <= 0) {
            raisedSpeed = raised;
        } else {
            raisedSpeed = 0;
        }
        work->mSpinSpeed = raisedSpeed;
        work->mRollDirection = -1;
        temp = 0;
        work->mWrapped = temp;
    }
    work->mPrevSector = index;
}
