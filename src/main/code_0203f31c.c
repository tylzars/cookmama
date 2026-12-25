#include "main/code_0203f31c.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_0203e208.h"
#include "main/code_0203eebc.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct TossPanPictures gTossPanPictures;

s16 gTossPanPieceOffsetY[10];

void TossPanPlay(void) {
    struct TossPanWork *work;
    s32 flags;
    struct TouchState *touch;
    struct Picture *growing;
    struct Picture *growingSecond;
    struct Picture *growingThird;
    struct Picture *switchPicture;
    s32 switchY;
    s32 dragFlags;
    struct Picture *food;
    s32 foodY;
    s32 i;
    s32 frames;
    struct RandomState *random;
    struct RandomState *unused;
    struct RandomState *random2;
    struct RandomState *random3;
    s16 xPos;
    struct RandomState *random4;
    s16 yPos;
    s32 piece;
    struct Picture *fading;
    s32 alpha;
    s32 panX;
    s32 offset;
    s32 slideX;

    work = GetCurrentTask();
    touch = GetTouch();
    flags = work->mFlags;
    if ((flags & TOSS_PAN_SWITCHED_ON) == 0) {
        if (IsPicturePressed(gTossPanPictures.mSwitchPicture, 0) == 0) {
            return;
        }
        work->mStateFrames = 0;
        SetPictureAnim(gTossPanPictures.mUnk_5c, 0);
        SetPictureAnim(gTossPanPictures.mSwitchPicture, 1);
        work->mFlags = work->mFlags | TOSS_PAN_SWITCHED_ON;
        SetYajiState(YAJI_STATE_HIDE2);
        return;
    }
    if ((flags & TOSS_PAN_GROW_DONE) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames == 0x10) {
            PlaySoundEffect(0x29);
        }
        if (work->mStateFrames < 0x10) {
            return;
        }
        growing = gTossPanPictures.mUnk_58;
        growing->mScaleX = growing->mScaleX + 0x20;
        growingSecond = gTossPanPictures.mUnk_58;
        growingSecond->mScaleY = growingSecond->mScaleY + 0x20;
        growingThird = gTossPanPictures.mUnk_58;
        if (growingThird->mScaleX < 0x1000) {
            return;
        }
        growingThird->mScaleX = 0x1000;
        gTossPanPictures.mUnk_58->mScaleY = 0x1000;
        work->mStateFrames = 0;
        SetPictureCell(gTossPanPictures.mFoodPicture, 2);
        ShowYaji(0xf3, 0x4c, 7, -1);
        work->mFlags = work->mFlags | TOSS_PAN_GROW_DONE;
        return;
    }
    if ((flags & TOSS_PAN_FRIED) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        switchPicture = gTossPanPictures.mSwitchPicture;
        switchY = switchPicture->mY;
        if (switchY >= -0x32) {
            switchPicture->mY = switchY - 5;
        }
        if (IsPicturePressed(gTossPanPictures.mPanPicture, 0) != 0) {
            SetYajiState(YAJI_STATE_HIDE2);
            work->mFlags = work->mFlags | TOSS_PAN_DRAGGING;
        }
        dragFlags = work->mFlags;
        if ((dragFlags & TOSS_PAN_DRAGGING) != 0) {
            if (touch->mTouch != 1) {
                work->mFlags = dragFlags & 0xdfff;
                SetYajiState(YAJI_STATE_START_BLINK);
            } else {
                gTossPanPictures.mFoodPicture->mY = touch->mY;
                gTossPanPictures.mPanPicture->mY = touch->mY;
                gTossPanPictures.mUnk_58->mY = touch->mY;
                food = gTossPanPictures.mFoodPicture;
                foodY = food->mY;
                if (foodY <= 0x47) {
                    food->mY = 0x47;
                    gTossPanPictures.mPanPicture->mY = 0x47;
                    gTossPanPictures.mUnk_58->mY = 0x47;
                    work->mFlags = work->mFlags | TOSS_PAN_RAISED;
                } else if (foodY >= 0x4c) {
                    food->mY = 0x4c;
                    gTossPanPictures.mPanPicture->mY = 0x4c;
                    gTossPanPictures.mUnk_58->mY = 0x4c;
                    if ((work->mFlags & TOSS_PAN_RAISED) != 0) {
                        PlaySoundEffect(0x2b);
                        work->mShakeCount = work->mShakeCount + 1;
                        work->mFlags = work->mFlags & 0xefff;
                    }
                }
                for (i = 0; i < work->mPieceCount; i++) {
                    gTossPanPictures.mPictures[i]->mY = gTossPanPictures.mPanPicture->mY + gTossPanPieceOffsetY[i];
                }
            }
        }
        frames = work->mStateFrames;
        if (frames % 0x19 != 0) {
            return;
        }
        if (work->mShakeCount == 0) {
            work->mNoShakeCount = work->mNoShakeCount + 1;
            for (i = 0; i < work->mNoShakeCount; i++) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                             (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                    (u16) ((u32) ((random->mValue >> 0x10) * 0x28) >> 0x10)),
                             0x4c, 1);
                SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 7);
            }
        } else {
            unused = GetRandomState();
            unused->mValue = unused->mMultiplier * unused->mValue + unused->mIncrement;
            for (i = 0; i < 0xa; i++) {
                random2 = GetRandomState();
                random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
                PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                             (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                    (u16) ((u32) ((random2->mValue >> 0x10) * 0x28) >> 0x10)),
                             0x4c, 1);
                SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 6);
            }
        }
        PlaySoundEffect(0x1f);
        if (work->mPieceCount < 0xa) {
            do {
                random3 = GetRandomState();
                random3->mValue = random3->mMultiplier * random3->mValue + random3->mIncrement;
                xPos =
                    gTossPanPictures.mPanPicture->mX - 0x30 + (u16) ((u32) ((random3->mValue >> 0x10) * 0x60) >> 0x10);
                random4 = GetRandomState();
                random4->mValue = random4->mMultiplier * random4->mValue + random4->mIncrement;
                yPos =
                    gTossPanPictures.mPanPicture->mY - 0x18 + (u16) ((u32) ((random4->mValue >> 0x10) * 0x30) >> 0x10);
            } while (TossPanIsInPan(xPos, yPos) == 0);
            gTossPanPictures.mPictures[work->mPieceCount] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, -1, 2, 0);
            PlacePicture(gTossPanPictures.mPictures[work->mPieceCount], xPos, yPos, 2);
            piece = work->mPieceCount;
            gTossPanPieceOffsetY[piece] = gTossPanPictures.mPanPicture->mY - gTossPanPictures.mPictures[piece]->mY;
            work->mPieceCount = work->mPieceCount + 1;
        }
        work->mShakeCount = 0;
        if (work->mNoShakeCount >= 9) {
            RecordStepResultWrapper(2);
            SetPictureCell(gTossPanPictures.mFoodPicture, 3);
            work->mFlags = work->mFlags | TOSS_PAN_BURNT;
            work->mUpdateCallback = TossPanWaitEnd;
            return;
        }
        fading = gTossPanPictures.mUnk_58;
        alpha = fading->mAlpha;
        if (alpha != 0) {
            fading->mAlpha = alpha - 1;
            return;
        }
        work->mFlags = work->mFlags | TOSS_PAN_FRIED;
        if ((work->mFlags & TOSS_PAN_DRAGGING) != 0) {
            work->mFlags = work->mFlags & 0xdfff;
        }
        for (i = 0; i < work->mPieceCount; i++) {
            FreePictureAndClearPointer((&gTossPanPictures.mPictures[i]));
        }
        for (i = 0; i < 8; i++) {
            FreePictureAndClearPointer((&gTossPanPictures.mPictures[i + 0x19]));
        }
        StopSound(0x2c);
        ShowYaji(0xc1, 0x4c, 0, 4);
        return;
    }
    if ((flags & 8) != 0) {
        return;
    }
    if (IsPicturePressed(gTossPanPictures.mPanPicture, 0) != 0) {
        SetYajiState(YAJI_STATE_HIDE2);
        work->mFlags = work->mFlags | TOSS_PAN_DRAGGING;
    }
    if ((work->mFlags & TOSS_PAN_DRAGGING) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        PlaySoundEffect(0x19);
        work->mFlags = work->mFlags & 0xdfff;
        panX = gTossPanPictures.mPanPicture->mX;
        offset = panX - 0x38;
        if (offset >= -8 && offset <= 0x68) {
            if (panX != 0x58) {
                slideX = panX < 0x58 ? 5 : -5;
                work->mSlideXPerFrame = slideX;
            } else {
                work->mSlideXPerFrame = 0;
            }
            work->mFlags = work->mFlags | TOSS_PAN_ON_TARGET;
        } else {
            work->mSlideXPerFrame = 0;
            work->mFlags = work->mFlags | TOSS_PAN_MISSED;
        }
        work->mStateFrames = 0;
        work->mUpdateCallback = TossPanServe;
        return;
    }
    gTossPanPictures.mFoodPicture->mX = touch->mX;
    gTossPanPictures.mPanPicture->mX = touch->mX;
}
