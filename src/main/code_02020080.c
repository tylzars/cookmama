#include "main/code_02020080.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

s32 gPourPotRemaining;
s32 gPourPotScore;
s32 gPourPotRunning;
s32 gPourMidPieceCount;
struct PictureFiles gPourPotFiles[1];

struct PictureFiles gPourPotSp10Files;

static inline s32 ComputePourPotTangent(s32 angle) {
    s16 sine;
    s16 cosine;

    sine = data_0207c53c->mUnk_00[(angle >> 4) * 2] * 1000 / 0x1000;
    cosine = data_0207c53c->mUnk_00[(angle >> 4) * 2 + 1] * 1000 / 0x1000;
    return sine * 100 / cosine * 1000 / 2 / 10;
}

void AdvancePourPotControl(void) {
    struct TouchState *touch;
    s32 pieceIndex;
    s32 dragAngle;
    s32 angle;
    s32 tilt;
    s32 value;
    s32 level;
    s32 square;
    struct PourPotControlWork *work;

    touch = GetTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles, 3, -1, 0x82);
            PlacePicture(work->mPictures[0], 0x88, 0x38, 0x14);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotSp10Files, -1, 0, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x1e);
            work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotSp10Files, -1, work->mPictures[1]->mImageIndex + 6, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x16);
            for (pieceIndex = 0; pieceIndex < 7; pieceIndex++) {
                work->mPictures[pieceIndex + 3] = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotSp10Files, -1, pieceIndex + 12, 0);
                PlacePicture(work->mPictures[pieceIndex + 3], 0x80, 0x60, 0x16);
                work->mPictures[pieceIndex + 3]->mAlpha = 0;
            }
            work->mState++;
            break;
        case 1:
            if (IsIntroPlaying() == FALSE) {
                work->mState = 3;
            }
            break;
        case 3:
            if (IsPicturePressed(work->mPictures[0], 0) != 0) {
                work->mTouchStartX = touch->mX;
                work->mTouchStartY = touch->mY;
                work->mFlowFrames = 0;
                work->mState++;
            } else if (GetClockState() == CLOCK_TIME_UP) {
                work->mState = 99;
            }
            break;
        case 4:
            if (touch->mTouch == 1 && touch->mY < 0x93) {
                dragAngle = (touch->mY - work->mTouchStartY) * 0xb6;
                if (dragAngle < -0x42d4) {
                    dragAngle = -0x42d4;
                }
                if (dragAngle > 0 && dragAngle <= 0x4000) {
                    work->mPictures[0]->mAngle = 0;
                } else {
                    work->mPictures[0]->mAngle = dragAngle;
                }
                angle = work->mPictures[0]->mAngle;
                tilt = 0xffff - angle;
                value = 0;
                if (tilt < 0x3fff) {
                    if (angle != 0 && tilt > 0x666) {
                        if (tilt > 0x1fff) {
                            value = 10000 - ComputePourPotTangent(0x3fff - tilt);
                        } else {
                            value = ComputePourPotTangent(tilt);
                            if (gPourPotRemaining > 0x26d0) {
                                value = 0xf9;
                            } else if (gPourPotRemaining > 0x2690) {
                                value = 0x1c1;
                            }
                        }
                    }
                } else if (angle != 0) {
                    value = 10000;
                }
                value = 10000 - value;
                level = 0;
                if (gPourPotRemaining > value) {
                    value = gPourPotRemaining - value;
                    if (value < 250) {
                        level = 1;
                    } else if (value < 500) {
                        level = 2;
                    } else if (value < 1000) {
                        level = 3;
                    } else if (value < 2000) {
                        level = 4;
                    } else {
                        level = 5;
                    }
                }
                if (work->mPictures[1]->mImageIndex != level) {
                    if (work->mLevelFrames > 6 || level == 0) {
                        work->mLevelFrames = 0;
                        if ((u32) (level - 1) > 1 ||
                            (work->mPictures[1]->mImageIndex != 2 && work->mPictures[1]->mImageIndex != 3)) {
                            work->mFlowFrames = 0;
                        }
                        if (level != 0) {
                            if (level >= 4) {
                                if (work->mPictures[1]->mImageIndex < 4) {
                                    StopSound(0x3a);
                                    PlaySoundEffect(0x39);
                                }
                            } else if (work->mPictures[1]->mImageIndex == 0) {
                                PlaySoundEffect(0x3a);
                            } else if (work->mPictures[1]->mImageIndex >= 4) {
                                StopSound(0x39);
                                PlaySoundEffect(0x3a);
                            }
                        } else {
                            StopSound(0x3a);
                            StopSound(0x39);
                        }
                        SetPictureAnim(work->mPictures[1], level);
                        SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                    } else {
                        level = work->mPictures[1]->mImageIndex;
                    }
                }
                if (level != 0) {
                    work->mFlowFrames++;
                }
                work->mLevelFrames++;
                square = level * level;
                gPourPotRemaining -= square * 2;
                if (gPourPotRemaining <= 0) {
                    SetPictureAnim(work->mPictures[1], 0);
                    SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                }
                switch (level) {
                    case 0:
                        break;
                    case 1:
                        gPourPotScore += square * 2;
                        break;
                    case 2:
                        gPourPotScore += square * 2;
                        break;
                    case 3:
                        gPourPotScore += square * 2;
                        break;
                    case 4:
                        gPourPotScore += square;
                        break;
                }
                if (0xffff - work->mPictures[0]->mAngle > 0x1555) {
                    switch (work->mPictures[1]->mImageIndex) {
                        case 0:
                        case 1:
                            break;
                        case 2:
                        case 3:
                            if (work->mFlowFrames > 36 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                gPourMidPieceCount++;
                                SetPictureAnim(work->mPictures[work->mMidPieceCount + 3], work->mMidPieceCount + 12);
                                work->mPictures[work->mMidPieceCount + 3]->mAlpha = 0x1f;
                                work->mMidPieceCount++;
                                PlaySoundEffect(0x24);
                            }
                            break;
                        case 4:
                            if (work->mFlowFrames > 20 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                SetPictureAnim(work->mPictures[8], 0x11);
                                work->mPictures[8]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                        case 5:
                            if (work->mFlowFrames > 20 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                SetPictureAnim(work->mPictures[9], 0x12);
                                work->mPictures[9]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                    }
                }
            } else {
                StopSound(0x3a);
                StopSound(0x39);
                work->mState = 3;
                work->mPictures[0]->mAngle = 0;
                SetPictureAnim(work->mPictures[1], 0);
                SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
            }
            if (gPourPotRemaining == 0 || GetClockState() == CLOCK_TIME_UP) {
                work->mState = 99;
            }
            break;
        case 99:
            gPourPotRunning = FALSE;
            work->mRemoveRequested = TRUE;
            break;
    }
}
