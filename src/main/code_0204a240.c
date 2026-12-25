#include "main/code_0204a240.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_0203285c.h"
#include "main/code_02036f34.h"
#include "main/code_02049618.h"
#include "main/code_0206e6a4.h"
#include "main/code_020335b0.h"

struct PanFryEggPictures gPanFryEggPictures;

s32 gPanFryEggTossFrames;
s32 gPanFryEggTossGrabY;

void PanFryEggCheckToss(void) {
    struct Unk0204a5b4Z *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 onHandle;
    s32 handleX;
    s32 touchX;
    s32 inColumn;
    s32 handleLeft;
    u32 grabTouchY;
    s32 held;
    s32 newFlags;
    s32 touchY;
    s32 flags;
    s32 tossFlags;
    s32 tossY;
    s32 tossTouchY;
    s32 *flagsPtr;
    s32 endFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    onHandle = FALSE;
    handleX = gPanFryEggPictures.mHandlePicture->mX;
    touchX = touch->mX;
    inColumn = FALSE;
    handleLeft = handleX - 0x18;
    if (handleLeft <= touchX && touchX <= handleX + 0x18 && (u32) (grabTouchY = touch->mY) >= 0x6f &&
        grabTouchY <= 0xa7) {
        onHandle = TRUE;
    }
    if (handleLeft <= touchX && touchX <= handleX + 0x18) {
        inColumn = TRUE;
    }
    held = work->mFlags & PANFRYEGG_FLAG_GRABBED;
    if (held == 0 && touch->mTouch == 1 && onHandle == TRUE) {
        work->mDragY = pressed->mY;
        gPanFryEggTossGrabY = work->mDragY;
        newFlags = work->mFlags;
        if ((newFlags & PANFRYEGG_FLAG_RAISED) != 0) {
            work->mFlags = newFlags & 0xfff7;
        }
        work->mFlags = work->mFlags | PANFRYEGG_FLAG_GRABBED;
        return;
    }
    if (held != 0 && (touch->mTouch == 0 || inColumn == FALSE) && held != 0) {
        work->mFlags = work->mFlags & 0xffef;
    }
    touchY = touch->mY;
    if (touchY <= gPanFryEggTossGrabY - 0x96) {
        flags = work->mFlags;
        if ((flags & PANFRYEGG_FLAG_GRABBED) != 0 && (flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            RecordStepResultWrapper(2);
            FreePictureAndClearPointer(&gPanFryEggPictures.mTossGuidePicture);
            work->mUpdateCallback = PanFryEggThrowPan;
            work->mFlags = work->mFlags | PANFRYEGG_FLAG_THROWN;
            return;
        }
    }
    if (touchY < work->mDragY) {
        if ((work->mFlags & PANFRYEGG_FLAG_GRABBED) != 0 && inColumn == TRUE) {
            work->mFlags |= PANFRYEGG_FLAG_RAISED;
            work->mDragY = touch->mY;
        }
    }
    tossFlags = work->mFlags;
    if ((tossFlags & PANFRYEGG_FLAG_RAISED) == 0) {
        return;
    }
    tossY = work->mDragY + 3;
    tossTouchY = touch->mY;
    if (tossTouchY < tossY) {
        return;
    }
    if ((tossFlags & PANFRYEGG_FLAG_GRABBED) == 0) {
        return;
    }
    if (inColumn != TRUE) {
        return;
    }
    work->mFlags = tossFlags | PANFRYEGG_FLAG_SHORT_TOSS;
    flagsPtr = &work->mFlags;
    if ((work->mFlags & PANFRYEGG_FLAG_GRABBED) != 0) {
        *flagsPtr = *flagsPtr & 0xffef;
    }
    endFlags = work->mFlags;
    if ((endFlags & PANFRYEGG_FLAG_RAISED) != 0) {
        work->mFlags = endFlags & 0xfff7;
    }
    StopSound(0x2b);
    PlaySoundEffect(0x2b);
    work->mFlags = work->mFlags | PANFRYEGG_FLAG_TOSSING;
    AddTask(AdvancePanFryEggToss, 0x15)->mUnk_24 = (s32) (&work->mFlags);
}

void PanFryEggCheckTwoDrags(void) {
    struct StewWork *work;
    struct TouchState *touch;
    s32 flags;
    struct TouchPoint *pressed;
    struct Picture *food;
    s32 heldFlags;
    s32 touchX;
    struct Picture *dragPicture;
    s32 dragPictureX;
    s32 dragPictureY;
    s32 touchY;
    s32 dragFlags;
    s32 downY;
    s32 downEdge;
    s32 upY;
    s32 upEdge;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    flags = work->mFlags;
    if ((flags & PANFRYEGG_FLAG_DRAGGED_UP) != 0) {
        return;
    }
    if ((flags & PANFRYEGG_FLAG_DRAGGED_DOWN) != 0 && IsPictureAnimFinished(gPanFryEggPictures.mPictures[0]) != 0) {
        food = gPanFryEggPictures.mPictures[0];
        PlacePicture(gPanFryEggPictures.mDragPicture, 0x80, (s16) (food->mY + 0x14), (s16) (food->mPriority - 1));
    }
    if (touch->mTouch != 1) {
        heldFlags = work->mFlags;
        if ((heldFlags & PANFRYEGG_FLAG_DRAG_HELD) != 0) {
            work->mFlags = heldFlags & 0xfdff;
        }
        return;
    }
    if (pressed->mPressed == 1) {
        touchX = touch->mX;
        dragPicture = gPanFryEggPictures.mDragPicture;
        dragPictureX = dragPicture->mX;
        if (dragPictureX - 0x32 <= touchX && touchX <= dragPictureX + 0x32) {
            touchY = touch->mY;
            dragPictureY = dragPicture->mY;
            if (dragPictureY - 0x32 <= touchY && touchY <= dragPictureY + 0x32) {
                work->mShownSetCount = pressed->mY;
                work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAG_HELD;
            }
        }
    }
    dragFlags = work->mFlags;
    if ((dragFlags & PANFRYEGG_FLAG_DRAGGED_DOWN) == 0) {
        downY = touch->mY;
        downEdge = work->mShownSetCount + 3;
        if (downEdge >= downY) {
            return;
        }
        if ((dragFlags & PANFRYEGG_FLAG_DRAG_HELD) == 0) {
            return;
        }
        SetPictureAnim(gPanFryEggPictures.mPictures[0], 0);
        PlaySoundEffect(0x21);
        work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAGGED_DOWN;
        gPanFryEggPictures.mDragPicture->mY = -0x32;
        gPanFryEggPictures.mDragPicture->mAngle = 0x7fff;
        work->mFlags = work->mFlags & 0xfdff;
        return;
    }
    upY = touch->mY;
    upEdge = work->mShownSetCount - 3;
    if (upEdge <= upY) {
        return;
    }
    if ((dragFlags & PANFRYEGG_FLAG_DRAG_HELD) == 0) {
        return;
    }
    SetPictureAnim(gPanFryEggPictures.mPictures[0], 1);
    PlaySoundEffect(0x22);
    work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAGGED_UP;
    gPanFryEggPictures.mDragPicture->mY = -0x32;
    work->mFlags = work->mFlags & 0xfdff;
}

void AdvancePanFryEggToss(void) {
    struct Unk0203270cZ *toss;
    s32 frames;
    struct Picture *handle;
    struct Picture *pan;
    struct Picture *food;
    struct Picture *loweredHandle;
    s32 handleY;
    struct Picture *loweredPan;
    struct Picture *loweredFood;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    s32 *flagsPtr;
    s32 lastFlags;
    s32 *endFlags;

    toss = GetCurrentTask();
    frames = gPanFryEggTossFrames + 1;
    gPanFryEggTossFrames = frames;
    if (frames < 5) {
        handle = gPanFryEggPictures.mHandlePicture;
        handle->mY = handle->mY - 5;
        pan = gPanFryEggPictures.mPanPicture;
        pan->mY = pan->mY - 5;
        food = gPanFryEggPictures.mPictures[0];
        food->mY = food->mY - 5;
    } else {
        loweredHandle = gPanFryEggPictures.mHandlePicture;
        handleY = loweredHandle->mY;
        if (handleY < 0x47) {
            loweredHandle->mY = handleY + 5;
            loweredPan = gPanFryEggPictures.mPanPicture;
            loweredPan->mY = loweredPan->mY + 5;
            loweredFood = gPanFryEggPictures.mPictures[0];
            loweredFood->mY = loweredFood->mY + 5;
        }
    }
    flags = *toss->mFlags;
    if (((flags & PANFRYEGG_FLAG_SHORT_TOSS) == 0 || frames < 8) && frames < 0x22) {
        return;
    }
    if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
        i = 2;
        do {
            slot = i + 0x2e;
            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 6);
            random = GetRandomState();
            i++;
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gPanFryEggPictures.mPictures[slot]->mX = (u16) ((u32) ((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
        } while (i < 6);
    }
    gPanFryEggTossFrames = 0;
    flagsPtr = toss->mFlags;
    lastFlags = *flagsPtr;
    if ((lastFlags & PANFRYEGG_FLAG_SHORT_TOSS) != 0) {
        *flagsPtr = lastFlags & 0xffdf;
    }
    endFlags = toss->mFlags;
    *endFlags = *endFlags & 0xfeff;
    toss->mRemoveRequested = TRUE;
}
