#include "fixed_arctangent.h"
#include "main/code_0205f254.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_020552c0.h"
#include "main/code_0205febc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

struct Task *CharcoalGrillCreatePictures(void) {
    void *work;
    struct Picture *picture;
    s32 foodSlotCount;
    s32 i;
    struct Task *fanTask;
    struct Task *foodTask;
    struct Task *fireTask;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp00Files, 0, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x14;
    foodSlotCount = gCharcoalGrillVariant == 1 ? 2 : 4;
    for (i = 0; i < 4; i++) {
        if (i < foodSlotCount) {
            fanTask = AddTask(CharcoalGrillFanInit, 0x10);
            fanTask->mUnk_1c = work;
            fanTask->mUnk_28 = i;
            foodTask = AddTask(CharcoalGrillFoodInit, 0x10);
            foodTask->mUnk_1c = work;
            foodTask->mUnk_28 = i;
        }
        fireTask = AddTask(CharcoalGrillFireInit, 0x10);
        fireTask->mUnk_1c = work;
        fireTask->mUnk_28 = i;
    }
    return fireTask;
}

s32 gCharcoalGrillVariant;
struct PictureFiles gCharcoalGrillSp00Files;
struct PictureFiles gCharcoalGrillSp01Files;
struct PictureFiles gCharcoalGrillSp10Files;

s32 gCharcoalGrillBackCells[4] = {2, 0, 0, 1};
s32 gCharcoalGrillFoodKinds[4] = {3, 0, 1, 2};

void CharcoalGrillFanInit(void) {
    struct CharcoalGrillFanWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp01Files, 6, -1, 0);
    if (gCharcoalGrillVariant == 1) {
        work->mPicture->mX = (work->mSlotIndex << 7) + 0x48;
    } else {
        work->mPicture->mX = (work->mSlotIndex << 6) + 0x28;
    }
    work->mPicture->mY = 0x90;
    work->mPicture->mPriority = 5;
    work->mPicture->mAlpha = 0x10;
    work->mUpdateCallback = AdvanceCharcoalGrillFan;
}

void AdvanceCharcoalGrillFan(void) {
    struct CharcoalGrillFanWork *work;
    struct TouchPoint *touch;
    s32 slot;
    struct CharcoalGrillWork *grill;
    s32 *levels;
    struct CharcoalGrillWork *grillAgain;
    struct Picture *picture;
    s32 pictureX;
    s32 touchX;
    s32 pictureY;
    s32 touchY;
    s32 fanSlot;
    s32 *fireLevels;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    slot = work->mSlotIndex;
    grill = work->mWork;
    if (grill->mFireLevels[slot] > 0) {
        levels = grill->mFireLevels;
        levels[slot] = levels[slot] - 1;
    }
    grillAgain = work->mWork;
    if (grillAgain->mFanHandle != 0) {
        return;
    }
    if (touch->mPressed != 1) {
        return;
    }
    picture = work->mPicture;
    pictureX = picture->mX;
    touchX = touch->mX;
    if (touchX < pictureX - 0x20) {
        return;
    }
    if (touchX > pictureX + 0x20) {
        return;
    }
    pictureY = picture->mY;
    touchY = touch->mY;
    if (touchY < pictureY - 0x30) {
        return;
    }
    if (touchY > pictureY + 0x30) {
        return;
    }
    fanSlot = work->mSlotIndex;
    fireLevels = grillAgain->mFireLevels;
    fireLevels[fanSlot] = fireLevels[fanSlot] + 0x96;
    if (work->mWork->mFireLevels[work->mSlotIndex] >= 0x384) {
        work->mWork->mFireLevels[work->mSlotIndex] = 0x383;
    }
    work->mWork->mFanHandle = work->mSlotIndex + 1;
    SetPictureAnim(work->mPicture, 0);
    PlaySoundEffect(0x3d);
    work->mPicture->mAlpha = 0x1f;
    work->mUpdateCallback = AdvanceCharcoalGrillFanAnim;
}

void AdvanceCharcoalGrillFanAnim(void) {
    struct CharcoalGrillFanWork *work;

    work = GetCurrentTask();
    if (work->mWork->mFanHandle != work->mSlotIndex + 1) {
        return;
    }
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    work->mWork->mFanHandle = 0;
    work->mPicture->mAlpha = 0x10;
    work->mUpdateCallback = AdvanceCharcoalGrillFan;
}

void CharcoalGrillFoodInit(void) {
    struct CharcoalGrillFoodWork *work;
    struct CharcoalGrillWork *grill;

    work = GetCurrentTask();
    if (gCharcoalGrillVariant == 1) {
        work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp10Files, work->mSlotIndex * 6, -1, 0);
        work->mFoodPicture->mX = work->mSlotIndex * 0x66 + 0x4c;
        work->mFoodPicture->mY = 0x30;
        work->mFoodPicture->mPriority = 0xa;
    } else {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp10Files,
                                           gCharcoalGrillBackCells[work->mSlotIndex], -1, 0);
        work->mBackPicture->mX = (work->mSlotIndex + 1) * 0x33;
        work->mBackPicture->mY = 0x30;
        work->mBackPicture->mPriority = 0xb;
        work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp10Files,
                                           gCharcoalGrillFoodKinds[work->mSlotIndex] * 6 + 4, -1, 0);
        work->mFoodPicture->mX = (work->mSlotIndex + 1) * 0x33;
        work->mFoodPicture->mY = 0x30;
        work->mFoodPicture->mPriority = 0xa;
    }
    grill = work->mWork;
    grill->mPlacedCount = grill->mPlacedCount + 1;
    work->mUpdateCallback = AdvanceCharcoalGrillFood;
}

void AdvanceCharcoalGrillFood(void) {
    struct CharcoalGrillFoodWork *work;
    s32 fireLevel;
    s32 level;
    s32 stage;
    s32 cell;
    s32 otherLevel;
    struct Picture *picture;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    fireLevel = work->mWork->mFireLevels[work->mSlotIndex];
    if (fireLevel == 0) {
        work->mCookLevel = work->mCookLevel + 1;
    } else if (fireLevel < 0x12c) {
        work->mCookLevel = work->mCookLevel + 8;
    } else if (fireLevel < 0x258) {
        work->mCookLevel = work->mCookLevel + 0x20;
    } else {
        work->mCookLevel = work->mCookLevel + 0x40;
    }
    if (gCharcoalGrillVariant == 1) {
        if (work->mCookLevel >= 0x9600) {
            work->mCookLevel = 0x95ff;
        }
        level = work->mCookLevel;
        stage = level / 0x1e00;
        cell = stage + work->mSlotIndex * 6;
    } else {
        if (work->mCookLevel >= 0x4b00) {
            work->mCookLevel = 0x4aff;
        }
        otherLevel = work->mCookLevel;
        stage = otherLevel / 0xf00;
        cell = stage + (gCharcoalGrillFoodKinds[work->mSlotIndex] * 6 + 4);
    }
    picture = work->mFoodPicture;
    if (cell != picture->mImageIndex) {
        SetPictureCell(picture, cell);
    }
    CharcoalGrillAddSmoke(stage);
    if (IsPicturePressed(work->mFoodPicture, 0) != 0) {
        work->mUpdateCallback = AdvanceCharcoalGrillLift;
    }
}

void CharcoalGrillAddSmoke(s32 stage) {
    struct CharcoalGrillFoodWork *work;
    struct RandomState *state;
    s32 multiplierOrAnim;
    struct Picture *picture;
    s32 width;
    struct RandomState *xState;
    u16 randomX;
    struct Picture *foodPicture;
    s32 height;
    struct RandomState *yState;
    u16 randomY;
    struct Picture *yPicture;
    s32 left;
    s32 top;

    work = GetCurrentTask();
    if (stage < 2) {
        return;
    }
    state = GetRandomState();
    multiplierOrAnim = state->mMultiplier;
    state->mValue = multiplierOrAnim * state->mValue + state->mIncrement;
    if ((u16) (((state->mValue >> 0x10) * 0x14) >> 0x10) != 0) {
        return;
    }
    if (stage == 4) {
        multiplierOrAnim = 2;
    } else {
        multiplierOrAnim = 1;
    }
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp01Files, 0, multiplierOrAnim, PICTURE_FREE_AT_END);
    width = work->mFoodPicture->mWidth;
    xState = GetRandomState();
    xState->mValue = xState->mMultiplier * xState->mValue + xState->mIncrement;
    if (width == 0) {
        randomX = xState->mValue >> 0x10;
    } else {
        randomX = ((xState->mValue >> 0x10) * width) >> 0x10;
    }
    foodPicture = work->mFoodPicture;
    left = foodPicture->mX - foodPicture->mWidth / 2;
    picture->mX = left + randomX;
    height = work->mFoodPicture->mHeight;
    yState = GetRandomState();
    yState->mValue = yState->mMultiplier * yState->mValue + yState->mIncrement;
    if (height == 0) {
        randomY = yState->mValue >> 0x10;
    } else {
        randomY = ((yState->mValue >> 0x10) * height) >> 0x10;
    }
    yPicture = work->mFoodPicture;
    top = yPicture->mY - yPicture->mHeight / 2;
    picture->mY = top + randomY;
    picture->mPriority = 0;
}

void AdvanceCharcoalGrillLift(void) {
    struct CharcoalGrillFoodWork *work;
    s32 frames;
    s32 wave;
    s32 elapsed;
    s32 level;
    s32 stage;
    s32 otherLevel;
    struct CharcoalGrillWork *grill;
    struct CharcoalGrillWork *doneGrill;
    struct CharcoalGrillWork *nextGrill;
    s32 placed;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    wave = FX_SinIdx((frames << 0xf) / 0x3c) * 0x70;
    work->mFoodPicture->mY = 0x30 - wave / 0x1000;
    if (gCharcoalGrillVariant != 1) {
        work->mBackPicture->mY = work->mFoodPicture->mY;
    }
    elapsed = work->mStateFrames;
    if (elapsed == 1) {
        if (gCharcoalGrillVariant == 1) {
            level = work->mCookLevel;
            stage = level / 0x1e00;
        } else {
            otherLevel = work->mCookLevel;
            stage = otherLevel / 0xf00;
        }
        if ((u32) (stage - 2) <= 1) {
            CharcoalGrillShowJudge(0);
            IncrementPieceCounter();
            grill = work->mWork;
            grill->mGrilledCount = grill->mGrilledCount + 1;
            return;
        }
        CharcoalGrillShowJudge(1);
        return;
    }
    if (elapsed == 0x1e) {
        if (gCharcoalGrillVariant == 1) {
            SetPictureCell(work->mFoodPicture, work->mSlotIndex * 6);
        } else {
            SetPictureCell(work->mFoodPicture, gCharcoalGrillFoodKinds[work->mSlotIndex] * 6 + 4);
        }
        doneGrill = work->mWork;
        doneGrill->mFinishedCount = doneGrill->mFinishedCount + 1;
        if (GetCooking()->mCookMode == 4) {
            return;
        }
        nextGrill = work->mWork;
        placed = nextGrill->mPlacedCount;
        if (placed < nextGrill->mFoodCount) {
            nextGrill->mPlacedCount = placed + 1;
        } else {
            work->mRemoveRequested = TRUE;
        }
        return;
    }
    if (elapsed == 0x3c) {
        work->mStateFrames = 0;
        work->mCookLevel = 0;
        work->mUpdateCallback = AdvanceCharcoalGrillFood;
    }
}

struct Picture *CharcoalGrillShowJudge(s32 isMiss) {
    struct Unk02038e60Z *work;
    s32 anim;
    struct Picture *picture;

    work = GetCurrentTask();
    if (isMiss == 0) {
        anim = 0;
        PlaySoundEffect(8);
    } else {
        anim = 1;
        PlaySoundEffect(0xa);
    }
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp00Files, 0, anim, PICTURE_FREE_AT_END);
    if (gCharcoalGrillVariant == 1) {
        picture->mX = work->mCutCount * 0x66 + 0x4c;
    } else {
        picture->mX = (work->mCutCount + 1) * 0x33;
    }
    picture->mY = 0x30;
    picture->mPriority = 0;
    return picture;
}

void CharcoalGrillFireInit(void) {
    struct CharcoalGrillFireWork *work;
    s32 spot;

    work = GetCurrentTask();
    spot = work->mSpotIndex;
    work->mCellPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp00Files, spot % 3 * 5 + 4, -1, 0);
    work->mCellPicture->mX = work->mSpotIndex * 0x38 + 0x2c;
    work->mCellPicture->mY = 0x60;
    work->mCellPicture->mPriority = 0xf;
    work->mAnimPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillSp01Files, 0, 3, 0);
    work->mAnimPicture->mX = (work->mSpotIndex + 1) * 0x33;
    work->mAnimPicture->mY = 0x30;
    work->mAnimPicture->mPriority = 0xe;
    work->mUpdateCallback = AdvanceCharcoalGrillFire;
}

void AdvanceCharcoalGrillFire(void) {
    struct CharcoalGrillFireWork *work = GetCurrentTask();
    s32 anim;
    s32 soundIndex;
    s32 slot;
    s32 level;
    s32 levelStep;
    struct CharcoalGrillWork *grill;
    s32 fireSounds[4] = {106, 106, 107, 108};

    anim = 3;
    if (gCharcoalGrillVariant == 1) {
        slot = work->mSpotIndex / 2;
    } else {
        slot = work->mSpotIndex;
    }
    level = work->mWork->mFireLevels[slot];
    soundIndex = 0;
    if (level != 0) {
        levelStep = level / 0x12c;
        anim = levelStep + 4;
        soundIndex = levelStep + 1;
    }
    if (anim == work->mAnimPicture->mImageIndex) {
        return;
    }
    if ((gCharcoalGrillVariant != 1 || (work->mSpotIndex & 1) != 1) && GetClockState() != CLOCK_STOPPED &&
        IsIntroPlaying() == 0) {
        grill = work->mWork;
        if (grill->mHighestFireIndex == slot) {
            StopSound(0x6a);
            StopSound(0x6b);
            StopSound(0x6c);
            PlaySoundEffect(fireSounds[soundIndex]);
        } else if (grill->mFireLevels[grill->mHighestFireIndex] < grill->mFireLevels[slot]) {
            grill->mHighestFireIndex = slot;
            StopSound(0x6a);
            StopSound(0x6b);
            StopSound(0x6c);
            PlaySoundEffect(fireSounds[soundIndex]);
        }
    }
    SetPictureAnim(work->mAnimPicture, anim);
    SetPictureCell(work->mCellPicture, (work->mSpotIndex % 3 + 1) * 5 + work->mWork->mFireLevels[slot] / 0x12c);
}
