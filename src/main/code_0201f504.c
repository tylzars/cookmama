#include "fixed_arctangent.h"
#include "main/code_0201f504.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0201fbd4.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

s32 gSeparateStockRunning;

struct PictureFiles gSeparateStockSp10Files;

static inline s32 ComputeSeparateStockTarget(u16 angle) {
    s32 tilt;
    s32 result;
    s16 sine;
    s16 cosine;

    tilt = 0xffff - angle;
    result = 0;
    if (tilt < 0x3fff) {
        if (angle != 0 && tilt > 0x666) {
            if (tilt > 0x1fff) {
                tilt = 0x3fff - tilt;
                sine = FX_SinIdx(tilt) * 1000 / 0x1000;
                cosine = FX_CosIdx(tilt) * 1000 / 0x1000;
                result = 10000 - sine * 100 / cosine * 1000 / 2 / 10;
            } else {
                sine = FX_SinIdx(tilt) * 1000 / 0x1000;
                cosine = FX_CosIdx(tilt) * 1000 / 0x1000;
                result = sine * 100 / cosine * 1000 / 2 / 10;
                if (gSeparateStockRemaining > 0x26d0) {
                    result = 0xf9;
                } else if (gSeparateStockRemaining > 0x2690) {
                    result = 0x1c1;
                }
            }
        }
    } else if (angle != 0) {
        result = 10000;
    }
    return result;
}

void AdvanceSeparateStockControl(void) {
    long stage;
    s32 level;
    struct CookingState *cooking;
    struct SeparateStockControlWork *work;
    s32 value;
    struct TouchState *touch;

    touch = GetTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles, 3, -1, 0x82);
            PlacePicture(work->mPictures[0], 0x88, 0x38, 0x14);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockSp10Files, -1, 0, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x1e);
            work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockSp10Files, -1,
                                               work->mPictures[1]->mImageIndex + 6, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x16);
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
                work->mLevelFrames = 0;
                work->mState++;
                return;
            }
            if (GetClockState() == CLOCK_TIME_UP) {
                work->mState = 0x63;
            }
            break;
        case 4:
            if (touch->mTouch == 1 && touch->mY < 0x93) {
                value = (touch->mY - work->mTouchStartY) * 0xb6;
                if (value < -0x42d4) {
                    value = -0x42d4;
                }
                if (value > 0 && value <= 0x4000) {
                    work->mPictures[0]->mAngle = 0;
                } else {
                    work->mPictures[0]->mAngle = value;
                }
                value = 10000 - ComputeSeparateStockTarget(work->mPictures[0]->mAngle);
                level = 0;
                if (gSeparateStockRemaining > value) {
                    value = gSeparateStockRemaining - value;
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
                if (work->mPictures[1]->mImageIndex != level || gSeparateStockRemaining <= 0) {
                    if (work->mLevelFrames > 6 || level == 0) {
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
                        work->mLevelFrames = 0;
                        SetPictureAnim(work->mPictures[1], level);
                        SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                    } else {
                        level = work->mPictures[1]->mImageIndex;
                    }
                }
                work->mLevelFrames++;
                gSeparateStockRemaining -= level * level * 2;
                if (gSeparateStockRemaining <= 0) {
                    SetPictureAnim(work->mPictures[1], 0);
                    SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                }
                switch (level) {
                    case 0:
                        break;
                    case 1:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 2:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 3:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 4:
                        gSeparateStockScore += level * level;
                        break;
                }
                if (0xffff - work->mPictures[0]->mAngle > 0x1555) {
                    stage = (10000 - gSeparateStockRemaining) / 1500;
                    if (stage != 0 && stage < 6 && gSeparateStockPictureShown[stage] == FALSE) {
                        if (cooking->mUnk_14 == 0) {
                            work->mPictures[(s32) (stage + 3)] =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockSp10Files, -1, stage + 0xb, 0);
                        } else {
                            work->mPictures[(s32) (stage + 3)] =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockSp10Files, -1, stage + 0x10, 0);
                        }
                        PlacePicture(work->mPictures[(s32) (stage + 3)], 0x80, 0x60, 0x19);
                        gSeparateStockPictureShown[stage] = TRUE;
                        PlaySoundEffect(0x3b);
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
            if (gSeparateStockRemaining <= 0 || GetClockState() == CLOCK_TIME_UP) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            gSeparateStockRunning = FALSE;
            work->mRemoveRequested = TRUE;
            break;
    }
}
