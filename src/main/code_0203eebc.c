#include "main/code_0203eebc.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203e208.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "main/code_0203f31c.h"

void TossPanServe(void) {
    struct TossPanWork *work;
    s32 slideX;

    work = GetCurrentTask();
    if ((work->mFlags & TOSS_PAN_SERVE_SLID) == 0) {
        gTossPanPictures.mFoodPicture->mAngle -= 0x222;
        gTossPanPictures.mPanPicture->mAngle -= 0x222;
        slideX = work->mSlideXPerFrame;
        if ((slideX < 0 && gTossPanPictures.mPanPicture->mX <= 0x58) ||
            (slideX > 0 && gTossPanPictures.mPanPicture->mX >= 0x58)) {
            gTossPanPictures.mPanPicture->mX = 0x58;
            gTossPanPictures.mFoodPicture->mX = gTossPanPictures.mPanPicture->mX;
        } else {
            gTossPanPictures.mFoodPicture->mX += slideX;
            gTossPanPictures.mPanPicture->mX = gTossPanPictures.mFoodPicture->mX;
        }
        work->mStateFrames += 1;
        if (work->mStateFrames < 0xa) {
            return;
        }
        if ((work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
            gTossPanPictures.mPanPicture->mX = 0x58;
            gTossPanPictures.mFoodPicture->mX = gTossPanPictures.mPanPicture->mX;
        }
        work->mStateFrames = 0;
        work->mFlags = work->mFlags | TOSS_PAN_SERVE_SLID;
        return;
    }
    if ((work->mFlags & TOSS_PAN_SERVE_TIPPED) == 0) {
        gTossPanPictures.mFoodPicture->mX -= 2;
        gTossPanPictures.mFoodPicture->mY += 1;
        gTossPanPictures.mPanPicture->mX += 4;
        work->mStateFrames += 1;
        if (work->mStateFrames == 0xa && (work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
            gTossPanPictures.mFoodPicture->mPriority = gTossPanPictures.mUnk_84->mPriority - 1;
        }
        if (work->mStateFrames >= 0xa && (work->mFlags & TOSS_PAN_MISSED) != 0) {
            gTossPanPictures.mFoodPicture->mAngle -= 0x1ff;
        }
        if (work->mStateFrames < 0x14) {
            return;
        }
        work->mStateFrames = 0;
        work->mFlags = work->mFlags | TOSS_PAN_SERVE_TIPPED;
        return;
    }
    if ((work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
        gTossPanPictures.mPanPicture->mX += 4;
        gTossPanPictures.mFoodPicture->mAngle += 0x222;
        gTossPanPictures.mFoodPicture->mY += 3;
        AddTask(TossPanUpdateEffects, 0x15);
        gTossPanPictures.mFoodPicture->mY = 0x5c;
        gTossPanPictures.mFoodPicture->mAngle = 0;
        RecordStepResultWrapper(0);
        work->mUpdateCallback = TossPanWaitEnd;
        return;
    }
    AddTask(TossPanDropFood, 0x15);
    RecordStepResultWrapper(2);
    work->mUpdateCallback = TossPanWaitEnd;
}

void TossPanDropFood(void) {
    struct Picture *food;
    s32 yPos;
    struct Picture *picture;

    food = gTossPanPictures.mFoodPicture;
    yPos = food->mY;
    if (yPos < 0xf2) {
        food->mY = yPos + 6;
        if (gTossPanPictures.mFoodPicture->mY >= 0xf2) {
            PlaySoundEffect(0x24);
        }
    }
    picture = gTossPanPictures.mFoodPicture;
    if (picture->mAngle > 0xbfff) {
        picture->mAngle -= 0x1ff;
    }
}

void TossPanWaitEnd(void) {
    struct TossPanWork *work;
    struct Picture *pan;
    s32 panX;
    struct Picture *fading;
    s32 i;
    struct RandomState *random;
    struct RandomState *randomX;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & TOSS_PAN_FRIED) != 0) {
        pan = gTossPanPictures.mPanPicture;
        panX = pan->mX;
        if (panX < 0x13c) {
            pan->mX = panX + 2;
        }
    }
    if ((work->mFlags & TOSS_PAN_BURNT) != 0) {
        fading = gTossPanPictures.mUnk_58;
        if (fading->mAlpha >= 2) {
            fading->mAlpha -= 1;
        } else {
            fading->mAlpha = 0;
        }
        for (i = 0; i < 0xa; i++) {
            if (IsPictureAnimFinished(gTossPanPictures.mPictures[i + 0xb]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) ((u32) ((random->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                                 (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                        (u16) ((u32) ((randomX->mValue >> 0x10) * 0x28) >> 0x10)),
                                 0x4c, 1);
                    SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 7);
                }
            }
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
