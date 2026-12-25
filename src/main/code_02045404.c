#include "main/code_02045404.h"
#include "fixed_arctangent.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

s32 gArrangePlateHasStandingFood[9] = {1, 0, 0, 0, 0, 0, 1, 0, 1};
s32 gArrangePlateVariant;
s16 gArrangePlateFoodOrder[0x14];
struct ArrangePlatePictures gArrangePlatePictures;

s16 gArrangePlateStandingOrder[6];

void ArrangePlatePlayAdd(s32 button) {
    struct ArrangePlateWork *work;
    struct TouchPoint *pressed;
    struct RandomState *random;
    s32 j;
    s32 i;
    s32 k;
    struct TouchState *touch;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (button == 7 && (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
        PlacePicture(gArrangePlatePictures.mSinglePiecePicture, 0x80, 0x60, 0x31);
        work->mFlags |= ARRANGE_PLATE_FLAG_SINGLE_PLACED;
        CloseButton(7);
        PlaySoundEffect(0xc);
    }
    if (work->mStandingCount < 5 && button == 6) {
        do {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mX =
                (u16) ((random->mValue >> 0x10) * 0xa0 >> 0x10) + 0x30;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mY =
                (u16) ((random->mValue >> 0x10) * 0x78 >> 0x10) + 0x24;
        } while (ArrangePlateIsOnPlate(gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mX,
                                       gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mY) == 0);
        gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mPriority = work->mStandingCount + 0xb;
        gArrangePlateStandingOrder[work->mStandingCount] = work->mStandingCount;
        work->mStandingCount++;
        ArrangePlateSortStandingFood();
        if (work->mStandingCount >= 5) {
            CloseButton(6);
        }
        PlaySoundEffect(0xc);
    }
    if (work->mFoodCount < 0x14) {
        for (i = 0; i < 6; i++) {
            if (button == i) {
                for (j = 0; j < 0x14; j++) {
                    if (work->mFoodUsed[j] == 0) {
                        k = j;
                        work->mFoodUsed[j] = TRUE;
                        break;
                    }
                }
                if (k == -1) {
                    break;
                }
                SetPictureCell(gArrangePlatePictures.mFoodPictures[k], i + 0xe);
                do {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    gArrangePlatePictures.mFoodPictures[k]->mX = (u16) ((random->mValue >> 0x10) * 0xa0 >> 0x10) + 0x30;
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    gArrangePlatePictures.mFoodPictures[k]->mY = (u16) ((random->mValue >> 0x10) * 0x78 >> 0x10) + 0x24;
                } while (ArrangePlateIsOnPlate(gArrangePlatePictures.mFoodPictures[k]->mX,
                                               gArrangePlatePictures.mFoodPictures[k]->mY) == 0);
                gArrangePlateFoodOrder[work->mFoodCount] = k;
                gArrangePlatePictures.mFoodPictures[k]->mPriority = 0x30 - work->mFoodCount;
                PlaySoundEffect(0xc);
                work->mFoodCount++;
            }
        }
    }
    if (work->mFoodCount == 0x14 && (work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
        for (i = 0; i < 6; i++) {
            CloseButton(i);
        }
        work->mFlags |= ARRANGE_PLATE_FLAG_FOOD_FULL;
    }
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < work->mStandingCount; i++) {
            if (gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mX - 0x18 <=
                    touch->mX &&
                touch->mX <=
                    gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mX + 0x18 &&
                gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mY - 0x20 <=
                    touch->mY &&
                touch->mY <=
                    gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mY - 8 &&
                pressed->mPressed == 1) {
                work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_STANDING;
                work->mDragIndex = gArrangePlateStandingOrder[i] + 0x15;
                gArrangePlatePictures.mFoodPictures[gArrangePlateStandingOrder[i] + 0x15]->mPriority = 0;
                PlaySoundEffect(0xb);
                work->mUpdateCallback = ArrangePlateDrag;
                return;
            }
        }
    }
    i = ArrangePlatePickFood();
    if (i != -1) {
        work->mPickedFood = i;
        work->mDragIndex = (u16) i;
        gArrangePlatePictures.mFoodPictures[i]->mPriority = 6;
        work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_FOOD;
        PlaySoundEffect(0xb);
        work->mUpdateCallback = ArrangePlateDrag;
        return;
    }
    if (IsPicturePressed(gArrangePlatePictures.mSinglePiecePicture, FALSE) != FALSE) {
        work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_SINGLE;
        work->mDragIndex = 0x14;
        PlaySoundEffect(0xb);
        work->mUpdateCallback = ArrangePlateDrag;
    }
}

void ArrangePlatePlayRemove(void) {
    struct ArrangePlateWork *work;
    struct TouchPoint *pressed;
    s32 i;
    struct TouchState *touch;
    s32 j;
    s32 k;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < work->mStandingCount; i++) {
            j = gArrangePlateStandingOrder[i];
            if (gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mX - 0x18 <= touch->mX &&
                touch->mX <= gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mX + 0x18 &&
                gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mY - 0x20 <= touch->mY &&
                touch->mY <= gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mY - 8 && pressed->mPressed == 1) {
                for (; j < work->mStandingCount - 1; j++) {
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mX =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mX;
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mY =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mY;
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mPriority =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mPriority;
                }
                gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x14]->mX = -0x64;
                work->mStandingCount--;
                for (k = 0; k < work->mStandingCount; k++) {
                    gArrangePlateStandingOrder[k] = k;
                }
                PlaySoundEffect(0x16);
                ArrangePlateSortStandingFood();
                return;
            }
        }
    }
    i = ArrangePlatePickFood();
    if (i != -1) {
        gArrangePlatePictures.mFoodPictures[i]->mX = -0x32;
        work->mFoodUsed[i] = FALSE;
        work->mFoodCount--;
        PlaySoundEffect(0x16);
        if (work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_FOOD_FULL);
        }
        return;
    }
    if (IsPicturePressed(gArrangePlatePictures.mSinglePiecePicture, FALSE) != FALSE) {
        gArrangePlatePictures.mSinglePiecePicture->mY = -0x50;
        if (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_SINGLE_PLACED);
        }
        PlaySoundEffect(0x16);
    }
}

void ArrangePlateDrag(void) {
    struct ArrangePlateWork *work;
    struct TouchState *touch;
    u16 touchY;
    s32 x;
    s32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    touchY = touch->mY;
    if (touch->mTouch != 1) {
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_FOOD) {
            gArrangePlateFoodOrder[work->mFoodCount - 1] = work->mPickedFood;
            gArrangePlatePictures.mFoodPictures[work->mPickedFood]->mPriority = 0x30 - (work->mFoodCount - 1);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_STANDING) {
            ArrangePlateSortStandingFood();
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_SINGLE) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_SINGLE);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_FOOD) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_FOOD);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_STANDING) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_STANDING);
        }
        work->mUpdateCallback = ArrangePlatePlay;
        return;
    }
    if (work->mDragIndex >= 0x15 && work->mDragIndex <= 0x1a) {
        touchY += 0x10;
    }
    if (ArrangePlateIsOnPlate(touch->mX, touchY) != 0) {
        gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mX = touch->mX;
        gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mY = touchY;
        return;
    }
    x = touch->mX - 0x80;
    y = touchY - 0x60;
    gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mX =
        data_0207c53c->mUnk_00[(FX_Atan2Idx(y, x) >> 4) * 2 + 1] * 0x50 / 0x1000 + 0x80;
    gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mY =
        data_0207c53c->mUnk_00[(FX_Atan2Idx(y, x) >> 4) * 2] * 0x3c / 0x1000 + 0x60;
}

void ArrangePlateWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

// Takes the topmost pressed food out of the draw order and returns it, or -1.
s32 ArrangePlatePickFood(void) {
    struct ArrangePlateWork *work;
    s32 orderIndex;
    s32 found;
    s32 food;

    work = GetCurrentTask();
    found = -1;
    for (orderIndex = work->mFoodCount - 1; orderIndex >= 0; orderIndex--) {
        if (IsPicturePressed(gArrangePlatePictures.mFoodPictures[gArrangePlateFoodOrder[orderIndex]], FALSE) != FALSE) {
            found = orderIndex;
            food = gArrangePlateFoodOrder[orderIndex];
            break;
        }
    }
    if (found == -1) {
        return -1;
    }
    for (; found < work->mFoodCount - 1; found++) {
        gArrangePlateFoodOrder[found] = gArrangePlateFoodOrder[found + 1];
        gArrangePlatePictures.mFoodPictures[gArrangePlateFoodOrder[found]]->mPriority = 0x30 - found;
    }
    gArrangePlateFoodOrder[work->mFoodCount - 1] = -1;
    return food;
}

void ArrangePlateSortStandingFood(void) {
    struct ArrangePlateWork *work;
    s32 i;
    s32 j;
    s16 first;
    s16 second;

    work = GetCurrentTask();
    for (i = 0; i < work->mStandingCount - 1; i++) {
        for (j = i + 1; j < work->mStandingCount; j++) {
            second = gArrangePlateStandingOrder[j];
            first = gArrangePlateStandingOrder[i];
            if (gArrangePlatePictures.mFoodPictures[first + 0x15]->mY <
                gArrangePlatePictures.mFoodPictures[second + 0x15]->mY) {
                gArrangePlateStandingOrder[i] = second;
                gArrangePlateStandingOrder[j] = first;
            }
        }
    }
    for (i = 0; i < work->mStandingCount; i++) {
        gArrangePlatePictures.mFoodPictures[gArrangePlateStandingOrder[i] + 0x15]->mPriority = i + 0xa;
    }
}

// TRUE when the point is nearer the screen centre than the 0x50 by 0x3c ellipse point at its angle.
BOOL ArrangePlateIsOnPlate(s32 pointX, s32 pointY) {
    s32 offsetX;
    s32 edgeX;
    s32 offsetY;
    s32 edgeY;

    offsetX = pointX - 0x80;
    edgeX = data_0207c53c->mUnk_00[(FX_Atan2Idx(pointY - 0x60, offsetX) >> 4) * 2 + 1] * 0x50 / 0x1000;
    offsetY = pointY - 0x60;
    edgeY = data_0207c53c->mUnk_00[(FX_Atan2Idx(offsetY, offsetX) >> 4) * 2] * 0x3c / 0x1000;
    return offsetX * offsetX + offsetY * offsetY < edgeX * edgeX + edgeY * edgeY;
}
