#include "main/code_02062284.h"
#include "cell_data_unpack.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020590d4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s32 gPeelPotatoStageFrameCount;

void AdvancePeelPotatoPlace(void) {
    struct PeelPotatoWork *work;
    s32 grabbed;
    struct TouchState *touch;
    s32 i;
    s32 index;
    struct Picture *picture;
    s32 heldIndex;
    struct Picture *held;
    s32 deltaY;
    s32 deltaX;
    s32 offsetX;

    work = GetCurrentTask();
    touch = GetTouch();
    grabbed = work->mGrabbedHandle;
    if (grabbed == 0) {
        for (i = 0; i < 4; i++) {
            index = i + 7;
            picture = work->mPictures[index];
            if (picture->mAlpha != 0 && IsPicturePressed(picture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                PlaySoundEffect(0xb);
                work->mGrabbedHandle = i + 1;
                work->mGripOffsetX = work->mPictures[index]->mX - touch->mX;
                work->mGripOffsetY = work->mPictures[index]->mY - touch->mY;
                work->mPictures[index]->mPriority = 0xa;
            }
        }
        return;
    }
    heldIndex = grabbed + 6;
    if (touch->mTouch == 1) {
        work->mPictures[heldIndex]->mX = touch->mX + work->mGripOffsetX;
        work->mPictures[heldIndex]->mY = touch->mY + work->mGripOffsetY;
        return;
    }
    held = work->mPictures[heldIndex];
    deltaX = held->mX - 0x44;
    deltaY = held->mY - 0x58;
    if (deltaX * deltaX + deltaY * deltaY <= 0x400) {
        held->mX = 0x44;
        work->mPictures[heldIndex]->mY = 0x44;
        work->mPictures[heldIndex]->mAlpha = 0;
        work->mPictures[6]->mAlpha = 0x1f;
        work->mPictures[5]->mAlpha = work->mPictures[6]->mAlpha;
        work->mPictures[4]->mAlpha = work->mPictures[5]->mAlpha;
        work->mPictures[3]->mAlpha = work->mPictures[4]->mAlpha;
        work->mPictures[2]->mAlpha = work->mPictures[3]->mAlpha;
        work->mPictures[0]->mFiles = &gPeelPotatoSp01Files;
        SetPictureCell(work->mPictures[0], 0);
        work->mState = PEEL_POTATO_STATE_PEEL;
    } else {
        SetYajiState(YAJI_STATE_BLINK_LATER);
        offsetX = ((work->mGrabbedHandle - 1) & 1) != 0 ? 0x18 : -0x20;
        work->mPictures[heldIndex]->mX = offsetX + 0xc0;
        work->mPictures[heldIndex]->mY = (work->mGrabbedHandle - 1) * 0x24 + 0x29;
        work->mPictures[heldIndex]->mPriority = 0x23;
    }
    work->mGrabbedHandle = 0;
}

void AdvancePeelPotatoPeel(void) {
    struct PeelPotatoWork *work;
    s32 frames;
    struct TouchState *touch;
    s32 stageLength;
    s32 elapsed;
    s32 stage;
    s32 grabbed;
    s32 i;
    s32 skinIndex;
    s32 fromY;
    s32 fromX;
    s32 angle;
    BOOL inDirection;
    s32 deltaY;
    s32 deltaX;

    work = GetCurrentTask();
    touch = GetTouch();
    frames = work->mStateFrames;
    if (frames < gPeelPotatoStageFrameCount * 5) {
        work->mStateFrames = frames + 1;
        stageLength = gPeelPotatoStageFrameCount;
        elapsed = work->mStateFrames;
        if (elapsed % stageLength == 0) {
            stage = elapsed / stageLength;
            if (stage < 5) {
                SetPictureCell(work->mPictures[0], stage);
            } else {
                work->mPeeledBits = 0;
                work->mState = PEEL_POTATO_STATE_BURNED;
                work->mStateFrames = 0;
                work->mGrabbedHandle = 0;
                return;
            }
        }
        PeelPotatoAddStagePuffs(work->mStateFrames);
    }
    grabbed = work->mGrabbedHandle;
    if (grabbed == 0) {
        for (i = 0; i < 4; i++) {
            if ((work->mPeeledBits & (1 << i)) == 0 && IsPictureDown(work->mPictures[i + 3], 0) != 0) {
                work->mGrabbedHandle = i + 1;
                work->mGrabX = touch->mX;
                work->mGripOffsetX = work->mGrabX;
                work->mGrabY = touch->mY;
                work->mGripOffsetY = work->mGrabY;
            }
        }
        return;
    }
    skinIndex = grabbed + 2;
    if (touch->mTouch == 1) {
        fromY = touch->mY - 0x58;
        fromX = touch->mX - 0x44;
        if (fromX * fromX + fromY * fromY < 9) {
            return;
        }
        angle = (u16) (FX_Atan2Idx(fromY, fromX) + 0x4000);
        switch (work->mGrabbedHandle) {
            case 2:
                inDirection = angle >= 0x1000 && angle <= 0x3000;
                break;
            case 4:
                inDirection = angle >= 0x5000 && angle <= 0x7000;
                break;
            case 3:
                inDirection = angle >= 0x9000 && angle <= 0xb000;
                break;
            case 1:
                inDirection = angle >= 0xd000 && angle <= 0xf000;
                break;
        }
        if (inDirection == TRUE) {
            deltaY = touch->mY - work->mGrabY;
            deltaX = touch->mX - work->mGrabX;
            if (deltaX * deltaX + deltaY * deltaY >= 0x240) {
                PlaySoundEffect(0x23);
                PeelPotatoAddPuffs(-skinIndex);
                SetPictureAnim(work->mPictures[skinIndex], work->mGrabbedHandle - 1);
                work->mPeeledBits = work->mPeeledBits | (1 << work->mGrabbedHandle - 1);
                work->mGrabbedHandle = 0;
                if (work->mPeeledBits == 0xf) {
                    work->mPeeledBits = 0;
                    work->mState = PEEL_POTATO_STATE_PEELED;
                    work->mStateFrames = 0;
                }
            }
            work->mGripOffsetX = touch->mX;
            work->mGripOffsetY = touch->mY;
            return;
        }
        work->mGrabbedHandle = 0;
        return;
    }
    work->mGrabbedHandle = 0;
}

void AdvancePeelPotatoPeeled(void) {
    struct PeelPotatoWork *work;
    s32 frames;
    s32 slideFrames;
    s32 i;
    s32 cell;
    s32 index;
    s32 wave;
    s32 offset;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x28) {
        return;
    }
    slideFrames = frames - 0x28;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            i = 0;
            cell = 6;
            do {
                index = i + 3;
                FreePictureAnim(work->mPictures[index]);
                SetPictureCell(work->mPictures[index], cell);
                i++;
                work->mPictures[index]->mAlpha = 0;
                cell += 7;
            } while (i < 4);
            work->mPictures[2]->mAlpha = 0;
            work->mPictures[0]->mFiles = &gPeelPotatoSp00Files;
            SetPictureCell(work->mPictures[0], 3);
        }
        wave = data_0207c53c[(slideFrames << 0xf) / 0x3c >> 4].mUnk_00[0] << 7;
        offset = wave / 0x1000;
        work->mPictures[1]->mX = 0x40 - offset;
        work->mPictures[0]->mX = work->mPictures[1]->mX;
        work->mPictures[6]->mX = 0x44 - offset;
        work->mPictures[5]->mX = work->mPictures[6]->mX;
        work->mPictures[4]->mX = work->mPictures[5]->mX;
        work->mPictures[3]->mX = work->mPictures[4]->mX;
        work->mPictures[2]->mX = work->mPictures[3]->mX;
        return;
    }
    work->mPeeledCount = work->mPeeledCount + 1;
    work->mState = PEEL_POTATO_STATE_PLACE;
    work->mStateFrames = work->mState;
    if (work->mPeeledCount + work->mBurnedCount == 4) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
}

void AdvancePeelPotatoBurned(void) {
    struct PeelPotatoWork *work;
    s32 i;
    s32 cell;
    s32 index;
    s32 frames;
    s32 nextFrames;
    s32 phase;
    s32 wave;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        PlaySoundEffect(0x25);
        SetPictureCell(work->mPictures[1], 4);
        work->mPictures[1]->mPriority = 0;
        SetPictureCell(work->mPictures[2], 1);
        work->mPictures[2]->mX = 0x64;
        i = 0;
        work->mPictures[0]->mAlpha = i;
        cell = 6;
        do {
            index = i + 3;
            FreePictureAnim(work->mPictures[index]);
            SetPictureCell(work->mPictures[index], cell);
            i++;
            work->mPictures[index]->mAlpha = 0;
            cell += 7;
        } while (i < 4);
    }
    frames = work->mStateFrames;
    if (frames % 0x12 == 0) {
        PlaySoundEffect(0x1a);
    }
    work->mStateFrames = work->mStateFrames + 1;
    nextFrames = work->mStateFrames;
    if (nextFrames <= 0xb4) {
        phase = nextFrames * 0xa0000;
        wave = data_0207c53c[(u16) (phase / 0xb4) >> 4].mUnk_00[0] << 6;
        work->mPictures[1]->mX = wave / 0x1000 + 0x40;
        return;
    }
    SetPictureCell(work->mPictures[1], 2);
    work->mPictures[1]->mPriority = 0x2d;
    SetPictureCell(work->mPictures[2], 3);
    work->mPictures[2]->mX = 0x44;
    work->mPictures[2]->mAlpha = 0;
    work->mPictures[0]->mFiles = &gPeelPotatoSp00Files;
    SetPictureCell(work->mPictures[0], 3);
    work->mPictures[0]->mAlpha = 0x1f;
    work->mBurnedCount = work->mBurnedCount + 1;
    work->mState = PEEL_POTATO_STATE_PLACE;
    work->mStateFrames = work->mState;
    if (work->mPeeledCount + work->mBurnedCount == 4) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
}

void PeelPotatoAddStagePuffs(s32 frames) {
    s32 stage;
    s32 i;
    s32 speed;
    struct Picture *picture;
    s16 positionsX[4] = {0x68, 0x10, 0x78, 0x30};
    s16 positionsY[4] = {0x78, 0x70, 0x40, 0x30};

    stage = frames / gPeelPotatoStageFrameCount;
    if (stage == 2) {
        if (frames % 0x1e != 0) {
            return;
        }
    } else if (stage == 3) {
        if (frames % 0x14 != 0) {
            return;
        }
    } else {
        if (stage != 4) {
            return;
        }
        if (frames % 0xa != 0) {
            return;
        }
    }
    speed = stage - 1 << 0xc;
    i = 0;
    do {
        picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp01Files, 0, i, PICTURE_FREE_AT_END);
        picture->mX = positionsX[i];
        picture->mY = positionsY[i];
        picture->mPriority = 0x28;
        SetPictureAnimSpeed(picture, speed);
        i++;
    } while (i < 4);
}

static inline u16 PeelPotatoRandomBelow(struct RandomState *state, u16 limit) {
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if (limit == 0) {
        return state->mValue >> 0x10;
    }
    return (u32) ((state->mValue >> 0x10) * limit) >> 0x10;
}

void PeelPotatoAddPuffs(s32 signedIndex) {
    s32 index;
    struct PeelPotatoWork *work;
    struct Picture *puff;
    s32 i;
    s32 count;
    s16 *bounds;
    struct Picture *picture;
    s32 taskPriority;
    s32 pictureFlags;
    s32 cell;
    s32 zero;
    s32 noAnim;

    index = signedIndex;
    work = GetCurrentTask();
    if (index >= 0) {
        if (PeelPotatoRandomBelow(GetRandomState(), 0x64) != 0) {
            return;
        }
        count = 1;
    } else {
        index *= -1;
        count = 5;
    }
    picture = work->mPictures[index];
    bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
    i = 0;
    if (count <= 0) {
        return;
    }
    taskPriority = 0x11;
    pictureFlags = 1;
    cell = 0x20;
    zero = 0;
    noAnim = -1;
    do {
        puff = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp01Files, cell, noAnim, PICTURE_SCALED);
        puff->mX = bounds[2] + work->mPictures[index]->mX +
                   PeelPotatoRandomBelow(GetRandomState(), work->mPictures[index]->mWidth);
        puff->mY = bounds[3] + work->mPictures[index]->mY +
                   PeelPotatoRandomBelow(GetRandomState(), work->mPictures[index]->mHeight);
        puff->mPriority = 0;
        puff->mScaleY = 0;
        puff->mScaleX = puff->mScaleY;
        AddTask(AdvancePeelPotatoPuff, 0x11)->mUnk_1c = (s32 *) puff;
        i++;
    } while (i < count);
}

void AdvancePeelPotatoPuff(void) {
    struct PeelPotatoPuffWork *work;
    s32 frames;
    struct Picture *picture;
    s32 fade;
    s32 priority;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x3c) {
        work->mPicture->mScaleY = (frames << 0xc) / 0x3c;
        picture = work->mPicture;
        picture->mScaleX = picture->mScaleY;
        fade = work->mStateFrames * 0x1f;
        work->mPicture->mAlpha = 0x1f - fade / 0x3c;
        priority = work->mStateFrames * 5;
        work->mPicture->mPriority = priority / 0x3c;
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}
