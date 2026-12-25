#include "main/code_02034b08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct PanFryPictureSet gPanFryPictures;

struct StageProgress *gPanFryStage;
s32 gPanFryRecipeIndex;

s32 gPanFryTossTopY;
s32 gPanFryTossGrabY;

void PanFryCheckToss(void) {
    struct PanFryWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 onHandle;
    s32 handleX;
    s32 touchX;
    s32 inColumn;
    s32 leftX;
    u32 touchY;
    s32 grabbed;
    s32 grabFlags;
    s32 y;
    s32 raisedFlags;
    s32 turnY;
    s32 newY;
    s32 *flagsPtr;
    s32 tossFlags;
    struct Unk02035084W *toss;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    onHandle = 0;
    handleX = gPanFryPictures.mPanPicture->mX;
    touchX = touch->mX;
    inColumn = 0;
    leftX = handleX - 0x18;
    if (leftX <= touchX && touchX <= handleX + 0x18 && (u32) (touchY = touch->mY) >= 0x6f && touchY <= 0xa7) {
        onHandle = 1;
    }
    if (leftX <= touchX && touchX <= handleX + 0x18) {
        inColumn = 1;
    }
    grabbed = work->mFlags & PANFRY_FLAG_GRABBED;
    if (grabbed == 0 && touch->mTouch == 1 && onHandle == 1) {
        gPanFryTossGrabY = gPanFryTossTopY = pressed->mY;
        grabFlags = work->mFlags;
        if ((grabFlags & PANFRY_FLAG_RAISED) != 0) {
            work->mFlags = grabFlags & 0xfff7;
        }
        work->mFlags = work->mFlags | PANFRY_FLAG_GRABBED;
        return;
    }
    if (grabbed != 0 && (touch->mTouch == 0 || inColumn == 0) && grabbed != 0) {
        work->mFlags = work->mFlags & 0xffef;
    }
    y = touch->mY;
    if (y <= gPanFryTossGrabY - 0x96 && (work->mFlags & PANFRY_FLAG_GRABBED) != 0) {
        gPanFryStage->mOutcome = 1;
        RecordStepResultWrapper(2);
        FreePictureAndClearPointer(&gPanFryPictures.mUnk_0c);
        work->mUpdateCallback = PanFryThrowPan;
        work->mFlags = work->mFlags | PANFRY_FLAG_THROWN;
        return;
    }
    if (y < gPanFryTossTopY) {
        if ((work->mFlags & PANFRY_FLAG_GRABBED) != 0 && inColumn == 1) {
            work->mFlags = work->mFlags | PANFRY_FLAG_RAISED;
            gPanFryTossTopY = touch->mY;
        }
    }
    raisedFlags = work->mFlags;
    if ((raisedFlags & PANFRY_FLAG_RAISED) == 0) {
        return;
    }
    turnY = gPanFryTossTopY + 3;
    newY = touch->mY;
    if (newY < turnY) {
        return;
    }
    if ((raisedFlags & PANFRY_FLAG_GRABBED) == 0) {
        return;
    }
    if (inColumn != 1) {
        return;
    }
    work->mFlags = raisedFlags | PANFRY_FLAG_SHORT_TOSS;
    flagsPtr = &work->mFlags;
    if ((work->mFlags & PANFRY_FLAG_GRABBED) != 0) {
        *flagsPtr = *flagsPtr & 0xffef;
    }
    tossFlags = work->mFlags;
    if ((tossFlags & PANFRY_FLAG_RAISED) != 0) {
        work->mFlags = tossFlags & 0xfff7;
    }
    gPanFryTossTopY = touch->mY;
    work->mFlags = work->mFlags | PANFRY_FLAG_TOSSING;
    work->mFlags = work->mFlags | 0x200;
    StopSound(0x2b);
    PlaySoundEffect(0x2b);
    toss = (struct Unk02035084W *) AddTask(AdvancePanFryToss, 0x15);
    toss->mFlags = &work->mFlags;
    toss->mTossCount = work->mTossCount;
    toss->mTossFrames = 0;
}

void AdvancePanFryToss(void) {
    struct Unk02035084W *work;
    s32 i;
    s32 slot;
    struct RandomState *random;

    work = GetCurrentTask();
    work->mTossFrames++;
    if (work->mTossFrames < 5) {
        gPanFryPictures.mFoodPicture->mY -= 5;
        gPanFryPictures.mPanPicture->mY -= 5;
        gPanFryPictures.mUnk_08->mY -= 5;
        gPanFryPictures.mUnk_04->mY -= 5;
        gPanFryPictures.mUnk_0c->mY -= 5;
        if ((*work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            gPanFryPictures.mFoodDropPicture->mY -= 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            gPanFryPictures.mPanDropPicture->mY -= 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            gPanFryPictures.mAddedPicture->mY -= 5;
        }
    } else if (gPanFryPictures.mPanPicture->mY < 0x47) {
        gPanFryPictures.mFoodPicture->mY += 5;
        gPanFryPictures.mPanPicture->mY += 5;
        gPanFryPictures.mUnk_08->mY += 5;
        gPanFryPictures.mUnk_04->mY += 5;
        gPanFryPictures.mUnk_0c->mY += 5;
        if ((*work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            gPanFryPictures.mFoodDropPicture->mY += 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            gPanFryPictures.mPanDropPicture->mY += 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            gPanFryPictures.mAddedPicture->mY += 5;
        }
    }
    if (((*work->mFlags & PANFRY_FLAG_SHORT_TOSS) == 0 || work->mTossFrames < 8) && work->mTossFrames < 0x22) {
        return;
    }
    if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
        gPanFryPictures.mPanDropPicture->mY = 0x47;
    }
    if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
        if (gPanFryRecipeIndex == 4 || gPanFryRecipeIndex == 5) {
            gPanFryPictures.mAddedPicture->mY = gPanFryPictures.mPanPicture->mY;
        } else {
            gPanFryPictures.mAddedPicture->mY = 0x3c;
        }
    }
    SetPictureAnim(gPanFryPictures.mUnk_04, work->mTossCount + 9);
    for (i = 2; i < 6; i++) {
        slot = i + 0x30;
        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 6);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        (&gPanFryPictures.mFoodPicture)[slot]->mX = (u16) (((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
    }
    SetPictureAnim(gPanFryPictures.mUnk_0c, 2);
    if ((*work->mFlags & PANFRY_FLAG_SHORT_TOSS) != 0) {
        *work->mFlags &= 0xffdf;
    }
    *work->mFlags &= 0xfeff;
    work->mRemoveRequested = 1;
}

void PanFryThrowPan(void) {
    struct PanFryWork *work;
    struct Picture *pan;
    s32 panY;
    struct Picture *foodOverlay;
    struct Picture *panOverlay;
    struct Picture *addedPicture;
    struct Picture *food;
    s32 foodY;
    struct Picture *foodDrop;
    struct Picture *panDrop;

    work = GetCurrentTask();
    GetPressedTouch();
    pan = gPanFryPictures.mPanPicture;
    panY = pan->mY;
    if (panY > 0x1f) {
        pan->mY = panY - 5;
        foodOverlay = gPanFryPictures.mUnk_04;
        foodOverlay->mY = foodOverlay->mY - 5;
        panOverlay = gPanFryPictures.mUnk_08;
        panOverlay->mY = panOverlay->mY - 5;
        if ((work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            addedPicture = gPanFryPictures.mAddedPicture;
            addedPicture->mY = addedPicture->mY - 5;
        }
    }
    food = gPanFryPictures.mFoodPicture;
    foodY = food->mY;
    if (foodY > -0x1e) {
        food->mY = foodY - 0xa;
        if ((work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            foodDrop = gPanFryPictures.mFoodDropPicture;
            foodDrop->mY = foodDrop->mY - 0xa;
        }
        if ((work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            panDrop = gPanFryPictures.mPanDropPicture;
            panDrop->mY = panDrop->mY - 0xf;
        }
        if (gPanFryPictures.mPanPicture->mY > -0x1e) {
            return;
        }
        PlaySoundEffect(0x19);
        return;
    }
    food->mY = -0x64;
    gPanFryPictures.mFoodPicture->mPriority = 0;
    work->mUpdateCallback = PanFryWaitEnd;
}

void PanFryWaitEnd(void) {
    struct PanFryWork *work;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    struct Picture *food;
    s32 foodY;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & PANFRY_FLAG_THROWN) == 0) {
        for (i = 0; i <= 1; i++) {
            slot = i + 0x30;
            if (IsPictureAnimFinished((&gPanFryPictures.mFoodPicture)[slot]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) (((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    if ((work->mFlags & PANFRY_FLAG_FINISHED) != 0) {
                        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 6);
                    } else {
                        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 7);
                    }
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    (&gPanFryPictures.mFoodPicture)[slot]->mX =
                        (u16) (((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
        if (IsPictureAnimFinished(gPanFryPictures.mUnk_0c) != 0) {
            SetPictureAnim(gPanFryPictures.mUnk_0c, 2);
        }
    } else {
        food = gPanFryPictures.mFoodPicture;
        foodY = food->mY;
        if (foodY < 0xfa) {
            food->mY = foodY + 2;
            if (gPanFryPictures.mFoodPicture->mY >= 0xfa) {
                PlaySoundEffect(0x24);
            }
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = 1;
}
