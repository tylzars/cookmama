#include "main/code_02048438.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gFryDumplingSp00Files;
struct PictureFiles gFryDumplingSp10Files;

// Before pouring, flag 1 means the pressed jug is moving to the first hole
void FryDumplingPlayStartPour(void) {
    struct FryDumplingWork *work;
    struct Picture *slidJug;
    struct Picture *liftedJug;

    work = GetCurrentTask();
    GetTouch();
    if ((work->mFlags & 1) == 0 && GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    if (IsPicturePressed(gFryDumplingPictures[0x39], 0) != 0) {
        gFryDumplingPictures[1]->mX = -0x32;
        work->mFlags = work->mFlags | 1;
    }
    if ((work->mFlags & 1) == 0) {
        return;
    }
    slidJug = gFryDumplingPictures[0x39];
    slidJug->mX = slidJug->mX - 5;
    liftedJug = gFryDumplingPictures[0x39];
    liftedJug->mY = liftedJug->mY - 5;
    if (gFryDumplingPictures[0x39]->mX <= 0xa3) {
        work->mFlags = 0;
        work->mUpdateCallback = FryDumplingPlayPour;
    }
}

void FryDumplingPlayPour(void) {
    struct FryDumplingWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 soundTimer;
    s32 pourFrames;
    s32 fillFrames;
    s32 flags;
    struct Picture *jug;
    s32 releaseFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    soundTimer = work->mSoundTimer;
    if (soundTimer > 0) {
        work->mSoundTimer = soundTimer - 1;
    }
    if (pressed->mPressed == 1 && IsPictureDown(gFryDumplingPictures[0x39], 0) != 0) {
        gFryDumplingPictures[1]->mX = -0x32;
        SetPictureCell(gFryDumplingPictures[0x39], 9);
        work->mFlags = work->mFlags | FRY_DUMPLING_FLAG_HELD;
        if (work->mSoundTimer == 0) {
            PlaySoundEffect(0x29);
            work->mSoundTimer = 0x78;
        }
    }
    if (touch->mTouch == 1 && (work->mFlags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mStateFrames = work->mStateFrames + 1;
        pourFrames = work->mStateFrames;
        if (pourFrames % 0xa != 0) {
            return;
        }
        SetPictureCell(gFryDumplingPictures[work->mPourIndex + 0x1d], pourFrames / 0xa + 2);
        fillFrames = work->mStateFrames;
        if (fillFrames / 0xa < 4) {
            return;
        }
        SetPictureCell(gFryDumplingPictures[0x39], 8);
        work->mTakenCount = work->mTakenCount + 1;
        work->mDumplingStates[work->mPourIndex] = FRY_DUMPLING_SPOILED;
        FryDumplingPourNext();
        return;
    }
    flags = work->mFlags;
    if ((flags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mFlags = flags & 0xfffe;
    }
    SetPictureCell(gFryDumplingPictures[0x39], 8);
    jug = gFryDumplingPictures[0x39];
    PlacePicture(gFryDumplingPictures[1], jug->mX, jug->mY - 0x28, 1);
    releaseFrames = work->mStateFrames;
    if (releaseFrames / 0xa != 3) {
        return;
    }
    work->mDumplingStates[work->mPourIndex] = FRY_DUMPLING_POURED;
    work->mStateFrames = 0;
    FryDumplingPourNext();
}

void FryDumplingPourNext(void) {
    struct FryDumplingWork *work;
    s32 hasGoodHole;
    s32 i;

    work = GetCurrentTask();
    hasGoodHole = FALSE;
    work->mPourIndex = work->mPourIndex + 1;
    work->mStateFrames = 0;
    if ((work->mFlags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mFlags = work->mFlags & 0xfffe;
    }
    if (work->mPourIndex >= 0xe) {
        for (i = 0; i < 0xe; i++) {
            if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
                SetPictureCell(gFryDumplingPictures[i + 0xf], 0xe);
                PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY - 0x96, gFryDumplingPictures[0x1d]->mPriority - 2);
            } else {
                SetPictureCell(gFryDumplingPictures[i + 0xf], 0x15);
                PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY, gFryDumplingPictures[0x1d]->mPriority - 2);
            }
            if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
                hasGoodHole = TRUE;
            }
        }
        FreePictureAndClearPointer(&gFryDumplingPictures[1]);
        if (hasGoodHole != TRUE) {
            work->mUpdateCallback = FryDumplingSetResult;
            return;
        }
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        work->mUpdateCallback = FryDumplingPlayDropPieces;
        return;
    }
    PlacePicture(gFryDumplingPictures[0x39], gFryDumplingPictures[work->mPourIndex + 0x2b]->mX,
                 gFryDumplingPictures[work->mPourIndex + 0x2b]->mY, 2);
    PlacePicture(gFryDumplingPictures[1], gFryDumplingPictures[0x39]->mX, gFryDumplingPictures[0x39]->mY - 0x28, 1);
}

void FryDumplingPlayDropPieces(void) {
    struct FryDumplingWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames++;
    if (gFryDumplingPictures[0x39]->mX <= 0x12c) {
        gFryDumplingPictures[0x39]->mX += 5;
    }
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
            if (work->mStateFrames < 0x32) {
                gFryDumplingPictures[i + 0xf]->mY += 3;
            } else if (work->mStateFrames == 0x32) {
                gFryDumplingPictures[i + 0xf]->mY = gFryDumplingPictures[i + 0x1d]->mY;
                SetPictureAnim(gFryDumplingPictures[i + 0xf], 0);
                SetPictureCell(gFryDumplingPictures[i + 0x1d], 0x17);
            }
        }
    }
    if (work->mStateFrames >= 0x42) {
        work->mStateFrames = 0;
        work->mUpdateCallback = FryDumplingPlayCook;
    }
}

void FryDumplingPlayCook(void) {
    struct FryDumplingWork *work;
    struct RandomState *random;
    s32 i;
    s32 k;
    s32 j;
    s32 doneCount;

    work = GetCurrentTask();
    doneCount = 0;
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames % 0x64 == 0 && work->mTakenCount < 0xe) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        k = (u16) (((random->mValue >> 0x10) * 2) >> 0x10) + 1;
        if (k + work->mTakenCount > 0xe) {
            k = 0xe - work->mTakenCount;
        }
        for (i = 0; i < k; i++) {
            do {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                j = (u16) (((random->mValue >> 0x10) * 0xe) >> 0x10);
            } while (work->mDumplingStates[j] != FRY_DUMPLING_POURED);
            gFryDumplingPictures[j + 1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp00Files, -1, 0, 0);
            PlacePicture(gFryDumplingPictures[j + 1], gFryDumplingPictures[j + 0x2b]->mX,
                         gFryDumplingPictures[j + 0x2b]->mY - 0x14, gFryDumplingPictures[j + 0xf]->mPriority - 1);
            work->mDumplingStates[j] = FRY_DUMPLING_READY;
            work->mReadyFrames[j] = 0;
        }
        work->mTakenCount = work->mTakenCount + k;
    }
    FryDumplingCheckTurn();
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] == FRY_DUMPLING_READY) {
            work->mReadyFrames[i] = work->mReadyFrames[i] + 1;
            if (work->mReadyFrames[i] % 0xc8 == 0) {
                SetPictureCell(gFryDumplingPictures[i + 0x1d], work->mReadyFrames[i] / 0xc8 + 0x11);
            }
            if (work->mReadyFrames[i] >= 0x190) {
                FreePictureAndClearPointer((&gFryDumplingPictures[i + 1]));
                gFryDumplingPictures[i + 1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 0x15, -1, 0);
                PlacePicture(gFryDumplingPictures[i + 1], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY, gFryDumplingPictures[0x1d]->mPriority - 2);
                work->mDumplingStates[i] = FRY_DUMPLING_SPOILED;
            }
        }
        if (work->mDumplingStates[i] == FRY_DUMPLING_SPOILED || work->mDumplingStates[i] == FRY_DUMPLING_TURNED) {
            doneCount++;
        }
    }
    if (doneCount >= 0xe) {
        work->mUpdateCallback = FryDumplingSetResult;
    }
}
