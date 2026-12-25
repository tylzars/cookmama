#include "main/code_0203058c.h"
#include "main/code_020166d8.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct PanFryRollEggPictures gPanFryRollEggPictures;

s32 gPanFryRollEggDragFrames;

void PanFryRollEggCheckDrag(void) {
    s32 isInsideX;
    s32 touchX;
    s32 flags;
    s32 left;
    s32 touchY;
    s32 dragging;
    s32 thresholdY;
    s32 currentY;
    struct PanFryRollEggWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    flags = work->mFlags;
    isInsideX = FALSE;
    if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) == 0) {
        return;
    }
    touchX = touch->mX;
    left = gPanFryRollEggGrabRect.mLeft;
    if (left <= touchX && touchX <= gPanFryRollEggGrabRect.mRight) {
        touchY = touch->mY;
        if (gPanFryRollEggGrabRect.mTop <= touchY && touchY <= gPanFryRollEggGrabRect.mBottom &&
            press->mPressed == TRUE) {
            work->mDragY = press->mY;
            gPanFryRollEggDragFrames = isInsideX;
            work->mFlags = work->mFlags | PAN_FRY_ROLL_EGG_FLAG_DRAGGING;
            return;
        }
    }
    dragging = flags & PAN_FRY_ROLL_EGG_FLAG_DRAGGING;
    if (dragging != 0 && touch->mTouch != 1) {
        work->mFlags = work->mFlags & 0xffef;
        return;
    }
    if (left <= touchX && touchX <= gPanFryRollEggGrabRect.mRight) {
        isInsideX = TRUE;
    }
    if (dragging != 0 && isInsideX == TRUE && gPanFryRollEggDragFrames == 5) {
        if (work->mRollCount < 4 && touch->mY >= work->mDragY + 0x32) {
            RecordStepResultWrapper(2);
            SetPictureAnim(gPanFryRollEggPictures.mPictures[0], (work->mRollCount << 1) + 1);
            work->mUpdateCallback = PanFryRollEggWaitEnd;
            return;
        }
        thresholdY = work->mDragY + 3;
        currentY = touch->mY;
        if (currentY >= thresholdY) {
            PlaySoundEffect(0x22);
            work->mFlags = work->mFlags & 0xffef;
            work->mPressFlags = work->mPressFlags | PAN_FRY_ROLL_EGG_PRESS_ROLL;
            work->mDragY = touch->mY;
            return;
        }
        gPanFryRollEggDragFrames = 0;
    }
    gPanFryRollEggDragFrames = gPanFryRollEggDragFrames + 1;
}

void PanFryRollEggWaitEnd(void) {
    struct PanFryRollEggWork *work;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *xRandom;
    struct Picture *eggPicture;
    s32 eggY;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & 4) == 0) {
        if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            for (i = 0; i <= 1; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_FINISHED) != 0) {
                            SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 6);
                        } else {
                            SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 7);
                        }
                        xRandom = GetRandomState();
                        xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
                        gPanFryRollEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        eggPicture = gPanFryRollEggPictures.mPictures[0];
        eggY = eggPicture->mY;
        if (eggY < 0xfa) {
            eggPicture->mY = eggY + 2;
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
