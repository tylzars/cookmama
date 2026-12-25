#include "main/code_02053a78.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02053080.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

struct DeepFryPiece gDeepFryPieces[10];

struct Unk020546d8U gDeepFryServeRect;

// Pieces are dropped into the pan, fried, and dragged out to the serve rect.
void DeepFryPlay(void) {
    struct DeepFryWork *work;
    struct TouchState *touch;
    s16 i;
    s32 x;
    s32 y;
    s32 priority;
    BOOL allPerfect;
    s32 floatY;
    s32 result;

    work = GetCurrentTask();
    touch = GetTouch();
    allPerfect = TRUE;
    if (gDeepFryVariant == 0xc && work->mDragging == FALSE && IsPictureDown(gDeepFryPictures.mSupplyPicture, 0) != 0 &&
        work->mSuppliedCount < 4) {
        work->mDragging = TRUE;
        work->mHeldPieceIndex = work->mSuppliedCount;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mX = touch->mX;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mY = touch->mY;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mPriority = 0;
        PlaySoundEffect(0xb);
        work->mSuppliedCount++;
        if (work->mSuppliedCount < 4) {
            SetPictureCell(gDeepFryPictures.mSupplyCountPicture, 4 - work->mSuppliedCount);
        } else {
            FreePictureAndClearPointer(&gDeepFryPictures.mSupplyCountPicture);
        }
    }
    for (i = 0; i < work->mPieceCount; i++) {
        if (gDeepFryPieces[i].mState == 0) {
            if (work->mDragging == FALSE) {
                if (IsPictureDown(gDeepFryPieces[i].mPicture, 0) != 0) {
                    work->mDragging = TRUE;
                    work->mHeldPieceIndex = i;
                    gDeepFryPieces[i].mPicture->mPriority = 0;
                    PlaySoundEffect(0xb);
                }
            } else if (work->mHeldPieceIndex == i) {
                if (touch->mTouch == 1) {
                    gDeepFryPieces[i].mPicture->mX = touch->mX;
                    gDeepFryPieces[i].mPicture->mY = touch->mY;
                } else {
                    work->mHeldPieceIndex = -1;
                    PlaySoundEffect(0x19);
                    if (gDeepFryPieces[i].mPicture->mX >= 0xb5 && gDeepFryPieces[i].mPicture->mX <= 0xed &&
                        gDeepFryPieces[i].mPicture->mY < 0x32) {
                        gDeepFryPieces[i].mPicture->mPriority = 0x15;
                        gDeepFryPieces[i].mFryFrames = 0;
                        gDeepFryPieces[i].mState = 1;
                        if (work->mInOilCount == 0) {
                            StopSound(0x47);
                            PlaySoundEffect(0x46);
                        }
                        work->mInOilCount++;
                    } else {
                        gDeepFryPieces[i].mState = 8;
                        work->mDoneCount++;
                    }
                    work->mDragging = FALSE;
                }
            }
        } else if (gDeepFryPieces[i].mState == 1) {
            if (gDeepFryPieces[i].mPicture->mY == 0x4f) {
                gDeepFryPictures.mPictures[i]->mX = gDeepFryPieces[i].mPicture->mX;
            }
            if (gDeepFryPieces[i].mPicture->mY < 0x32) {
                gDeepFryPieces[i].mPicture->mY += 5;
            }
            if (gDeepFryPieces[i].mPicture->mY < 0x50) {
                gDeepFryPieces[i].mPicture->mY++;
            } else {
                gDeepFryPieces[i].mFryFrames++;
            }
            if (gDeepFryPieces[i].mPicture->mY >= 0x32 && gDeepFryPieces[i].mSplashed == FALSE) {
                SetPictureAnim(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind);
                SetPictureAnim(gDeepFryPictures.mSplashPicture, 0);
                PlacePicture(gDeepFryPictures.mSplashPicture, 0xcd, 0x3c,
                             (s16) (gDeepFryPieces[i].mPicture->mPriority + 1));
                gDeepFryPieces[i].mSplashed = TRUE;
            }
            if (gDeepFryPieces[i].mFryFrames >=
                    gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 2 &&
                work->mFryingCount < 2) {
                if ((work->mFrySlotMask & 1) == 0) {
                    gDeepFryPieces[i].mSlotBit = 1;
                } else {
                    gDeepFryPieces[i].mSlotBit = 2;
                }
                x = gDeepFryPieces[i].mPicture->mX;
                y = gDeepFryPieces[i].mPicture->mY;
                priority = gDeepFryPieces[i].mPicture->mPriority;
                FreePictureAndClearPointer(&gDeepFryPieces[i].mPicture);
                gDeepFryPieces[i].mPicture =
                    CreatePicture(1, &gDeepFrySp10Files, gDeepFryPieces[i].mKind * 9 + 5, -1, 0);
                PlacePicture(gDeepFryPieces[i].mPicture, x, y, priority);
                gDeepFryPieces[i].mState = 2;
                gDeepFryPictures.mPictures[i]->mX = -0x28;
                if (gDeepFryPieces[i].mSlotBit == 1) {
                    gDeepFryPieces[i].mPicture->mPriority = 0x15;
                } else {
                    gDeepFryPieces[i].mPicture->mPriority = 0x13;
                }
                work->mFrySlotMask |= gDeepFryPieces[i].mSlotBit;
                work->mFryingCount++;
            }
        } else if (gDeepFryPieces[i].mState == 2) {
            floatY = gDeepFryPieces[i].mSlotBit == 1 ? 0x23 : 0x32;
            if (gDeepFryPieces[i].mPicture->mY > floatY) {
                gDeepFryPieces[i].mPicture->mY--;
            } else {
                gDeepFryPieces[i].mFryFrames = 0;
                gDeepFryPieces[i].mState = 0x10;
                PlacePicture(gDeepFryPictures.mPictures[i], gDeepFryPieces[i].mPicture->mX,
                             gDeepFryPieces[i].mPicture->mY, (s16) (gDeepFryPieces[i].mPicture->mPriority - 1));
                SetPictureAnim(gDeepFryPictures.mPictures[i], 5);
                work->mFloatedCount++;
            }
        } else if (gDeepFryPieces[i].mState == 0x10) {
            if (work->mHeldPieceIndex != i) {
                gDeepFryPieces[i].mFryFrames++;
                if (gDeepFryPieces[i].mFryFrames ==
                    gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind]) {
                    SetPictureCell(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind * 9 + 6);
                } else if (gDeepFryPieces[i].mFryFrames ==
                           gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 2) {
                    SetPictureCell(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind * 9 + 7);
                } else if (gDeepFryPieces[i].mFryFrames ==
                           gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 3) {
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i]);
                    gDeepFryPieces[i].mState = 8;
                    gDeepFryPieces[i].mState |= 0x20;
                    gDeepFryPieces[i].mState |= 0x80;
                    SetPictureAnim(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind + 0x10);
                    work->mDoneCount++;
                    work->mFryingCount--;
                    work->mFrySlotMask &= gDeepFryPieces[i].mSlotBit ^ 0xffff;
                    work->mInOilCount--;
                    if (work->mInOilCount == 0) {
                        StopSound(0x46);
                        PlaySoundEffect(0x47);
                    }
                    PlaySoundEffect(0x1b);
                    break;
                }
                if (work->mDragging == FALSE && IsPictureDown(gDeepFryPieces[i].mPicture, 0) != 0) {
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i]);
                    gDeepFryPieces[i].mFryFrames +=
                        gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind];
                    gDeepFryPieces[i].mDoneness =
                        gDeepFryPieces[i].mFryFrames /
                        gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind];
                    work->mDragging = TRUE;
                    work->mHeldPieceIndex = i;
                    work->mFryingCount--;
                    gDeepFryPieces[i].mPicture->mPriority = 0;
                    work->mFrySlotMask &= gDeepFryPieces[i].mSlotBit ^ 0xffff;
                    work->mInOilCount--;
                    PlaySoundEffect(0xb);
                    if (work->mInOilCount == 0) {
                        StopSound(0x46);
                        PlaySoundEffect(0x47);
                    }
                }
            } else if (work->mHeldPieceIndex == i) {
                if (touch->mTouch == 1) {
                    gDeepFryPieces[i].mPicture->mX = touch->mX;
                    gDeepFryPieces[i].mPicture->mY = touch->mY;
                } else {
                    work->mHeldPieceIndex = -1;
                    work->mDragging = FALSE;
                    gDeepFryPieces[i].mState = 0x200;
                    if (!(gDeepFryServeRect.mLeft <= gDeepFryPieces[i].mPicture->mX &&
                          gDeepFryPieces[i].mPicture->mX <= gDeepFryServeRect.mRight &&
                          gDeepFryServeRect.mTop <= gDeepFryPieces[i].mPicture->mY &&
                          gDeepFryPieces[i].mPicture->mY <= gDeepFryServeRect.mBottom)) {
                        PlaySoundEffect(0x19);
                    }
                }
            }
        } else if (gDeepFryPieces[i].mState == 0x200) {
            if (gDeepFryServeRect.mLeft <= gDeepFryPieces[i].mPicture->mX &&
                gDeepFryPieces[i].mPicture->mX <= gDeepFryServeRect.mRight &&
                gDeepFryServeRect.mTop <= gDeepFryPieces[i].mPicture->mY &&
                gDeepFryPieces[i].mPicture->mY <= gDeepFryServeRect.mBottom) {
                gDeepFryPieces[i].mState = 4;
                gDeepFryPieces[i].mPicture->mPriority = 0x15 - work->mServedCount;
                if ((work->mFlags & 0x100) == 0) {
                    gDeepFryPictures.mServeEffectPicture = CreatePicture(1, &gDeepFrySp00Files, 2, -1, 1);
                    PlacePicture(gDeepFryPictures.mServeEffectPicture, 0x32, 0x78, 0x18);
                    work->mFlags |= 0x100;
                }
                if (gDeepFryPieces[i].mDoneness == 2) {
                    IncrementPieceCounter();
                }
                work->mServedCount++;
                work->mDoneCount++;
            } else if (gDeepFryPieces[i].mPicture->mY < 0x8c) {
                gDeepFryPieces[i].mPicture->mY += 5;
            } else {
                gDeepFryPieces[i].mState = 8;
                work->mDoneCount++;
            }
        } else if (gDeepFryPieces[i].mState != 4 && (gDeepFryPieces[i].mState & 8) != 0) {
            if ((gDeepFryPieces[i].mState & 0x80) != 0) {
                if ((gDeepFryPieces[i].mState & 0x40) == 0) {
                    gDeepFryPieces[i].mPicture->mY++;
                    if (gDeepFryPieces[i].mPicture->mY >= 0x50) {
                        gDeepFryPieces[i].mState |= 0x40;
                    }
                }
            } else if ((gDeepFryPieces[i].mState & 0x20) == 0) {
                gDeepFryPieces[i].mPicture->mY += 5;
                if (gDeepFryPieces[i].mPicture->mY >= 0x8c) {
                    SetPictureAnim(
                        gDeepFryPieces[i].mPicture,
                        gDeepFryPieces[i].mKind * 4 + 6 +
                            gDeepFryPieces[i].mFryFrames /
                                gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind]);
                    gDeepFryPieces[i].mPicture->mPriority = 1;
                    gDeepFryPictures.mPictures[i + 0x19] = CreatePicture(1, &gDeepFrySp10Files, -1, 0xf, 0);
                    PlacePicture(gDeepFryPictures.mPictures[i + 0x19], gDeepFryPieces[i].mPicture->mX,
                                 gDeepFryPieces[i].mPicture->mY, (s16) (gDeepFryPieces[i].mPicture->mPriority + 1));
                    gDeepFryPictures.mPictures[i + 0xf] = CreatePicture(1, &gDeepFrySp10Files, -1, 0xe, 0);
                    PlacePicture(gDeepFryPictures.mPictures[i + 0xf], gDeepFryPieces[i].mPicture->mX,
                                 gDeepFryPieces[i].mPicture->mY, gDeepFryPieces[i].mPicture->mPriority);
                    gDeepFryPieces[i].mState |= 0x20;
                }
            } else if ((gDeepFryPieces[i].mState & 0x40) == 0 &&
                       IsPictureAnimFinished(gDeepFryPieces[i].mPicture) != 0) {
                FreePictureAndClearPointer(&gDeepFryPieces[i].mPicture);
                FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0x19]);
                FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0xf]);
                gDeepFryPieces[i].mState |= 0x40;
            }
        }
    }
    if ((work->mFlags & 0x100) != 0) {
        gDeepFryPictures.mServeEffectPicture->mScaleX += 0x46;
        gDeepFryPictures.mServeEffectPicture->mScaleY += 0x32;
        if (gDeepFryPictures.mServeEffectPicture->mScaleX >= 0x1fa0) {
            work->mFlags &= 0xfeff;
        }
    }
    if (work->mDoneCount < work->mPieceCount) {
        return;
    }
    if (work->mServedCount >= work->mPieceCount) {
        for (i = 0; i < work->mPieceCount; i++) {
            if (gDeepFryPieces[i].mDoneness != 2) {
                allPerfect = FALSE;
            }
        }
        if (allPerfect == TRUE) {
            result = 0;
        } else {
            result = 1;
        }
    } else if (work->mPieceCount >= 2 && work->mServedCount >= work->mPieceCount / 2) {
        result = 1;
    } else {
        result = 2;
    }
    RecordStepResultWrapper(result);
    work->mUpdateCallback = DeepFryWaitEnd;
}
