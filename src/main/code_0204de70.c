#include "main/code_0204de70.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204d404.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gWashRiceSp11Files;

static inline u16 WashRicePlayRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRicePlay(void) {
    struct WashRicePlayWork *work;
    struct TouchState *touch;
    s32 value;
    s32 result;
    s16 i;
    s32 sector;
    s16 turn;
    s16 swirlTurn;
    s32 advance;
    struct WashRiceFadeWork *fadeWork;
    struct WashRiceScatterWork *scatterWork;
    s16 interval;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        value = gWashRicePictures.mIndicatorPicture->mX;
        if (value >= 0xc8 && value <= 0xe0) {
            result = 0;
        } else if (value >= 0x70 && value <= 0xc8) {
            result = 1;
        } else {
            result = 2;
        }
        RecordStepResultWrapper(result);
        if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
            FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
        }
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = WashRiceWaitEnd;
        return;
    }
    if (work->mMode == 0) {
        WashRiceRespawnSpots();
    }
    if (IsPicturePressed(gWashRicePictures.mLayerPictures[0], 0) != 0) {
        value = FX_Atan2Idx(touch->mX - 0x80, touch->mY - 0x60);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= value && value <= (i + 1) * 0xffff / 0x20) {
                work->mPrevSector = i;
                work->mTurnSector = 0x10;
                break;
            }
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        SetYajiState(YAJI_STATE_HIDE2);
        work->mIsStirring = TRUE;
    }
    if (touch->mTouch == 1 && work->mIsStirring == TRUE) {
        if (work->mMode == 0) {
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) == 0 &&
                (work->mPrevTouchX != touch->mX || work->mPrevTouchY != touch->mY)) {
                work->mFlags |= WASH_RICE_TOUCH_SHOWN;
                gWashRicePictures.mTouchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, 1, -1, PICTURE_ROTATED);
                PlacePicture(gWashRicePictures.mTouchPicture, 0x80, 0x60, 1);
            }
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0 && work->mPrevTouchX == touch->mX &&
                work->mPrevTouchY == touch->mY) {
                FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
                work->mFlags &= 0xfffb;
            }
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
                gWashRicePictures.mTouchPicture->mX = touch->mX;
                gWashRicePictures.mTouchPicture->mY = touch->mY;
                gWashRicePictures.mTouchPicture->mAngle =
                    0xffff - FX_Atan2Idx(work->mPrevTouchX - touch->mX, work->mPrevTouchY - touch->mY);
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            }
        }
        value = FX_Atan2Idx(touch->mX - 0x80, touch->mY - 0x60);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= value && value <= (i + 1) * 0xffff / 0x20) {
                sector = i;
                break;
            }
        }
        if (work->mStirDirection == WASH_RICE_STIR_NONE) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                work->mStirDirection = WASH_RICE_STIR_RISING;
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mStirDirection = WASH_RICE_STIR_FALLING;
            }
        } else if (work->mStirDirection == WASH_RICE_STIR_RISING) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                if (work->mStirSpeed == 0) {
                    work->mStirSpeed = 1;
                }
                if (sector < 8 && work->mPrevSector > 0x18) {
                    work->mCrossedZero = TRUE;
                }
                if (work->mCrossedZero == TRUE && work->mTurnSector < sector) {
                    if (work->mStirSpeed < 0) {
                        work->mStirSpeed = work->mStirSpeed + 5 < 0 ? (s16) (work->mStirSpeed + 5) : (s16) 0;
                    }
                    work->mStirSpeed++;
                    work->mCrossedZero = FALSE;
                    work->mFlags |= WASH_RICE_TURNED;
                    PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mTurnSound);
                }
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mStirDirection = WASH_RICE_STIR_NONE;
                work->mCrossedZero = FALSE;
            }
        } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
            if (work->mStirSpeed == 0) {
                work->mStirSpeed = -1;
            }
            if (sector > 0x18 && work->mPrevSector < 8) {
                work->mCrossedZero = TRUE;
            }
            if (work->mCrossedZero == TRUE && work->mTurnSector > sector) {
                if (work->mStirSpeed > 0) {
                    work->mStirSpeed = work->mStirSpeed - 5 > 0 ? (s16) (work->mStirSpeed - 5) : (s16) 0;
                }
                work->mStirSpeed--;
                work->mCrossedZero = FALSE;
                work->mFlags |= WASH_RICE_TURNED;
                PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mTurnSound);
            }
        } else if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
            work->mStirDirection = WASH_RICE_STIR_NONE;
            work->mCrossedZero = FALSE;
        }
        work->mPrevSector = sector;
    } else {
        if (work->mIsStirring == TRUE) {
            SetYajiState(YAJI_STATE_START_BLINK);
        }
        work->mStirDirection = WASH_RICE_STIR_NONE;
        work->mIsStirring = FALSE;
    }
    if (work->mStirSpeed > 0) {
        work->mAngleRises = FALSE;
    } else {
        work->mAngleRises = TRUE;
    }
    if (ABS(work->mStirSpeed) > 0) {
        turn = (ABS(work->mStirSpeed) + 1) * 0x64;
        if (work->mAngleRises == FALSE) {
            for (i = 0; i < 3; i++) {
                gWashRicePictures.mLayerPictures[i]->mAngle =
                    gWashRicePictures.mLayerPictures[i]->mAngle - turn >= 0
                        ? (u16) (gWashRicePictures.mLayerPictures[i]->mAngle - turn)
                        : (u16) (0xffff - gWashRicePictures.mLayerPictures[i]->mAngle);
                if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
                    gWashRicePictures.mLayerPictures[i + 3]->mAngle =
                        gWashRicePictures.mLayerPictures[i + 3]->mAngle - turn >= 0
                            ? (u16) (gWashRicePictures.mLayerPictures[i + 3]->mAngle - turn)
                            : (u16) (0xffff - gWashRicePictures.mLayerPictures[i + 3]->mAngle);
                }
            }
            swirlTurn = (ABS(work->mStirSpeed) + 1) * 0xc8;
            if (work->mMode == 0) {
                for (i = 0; i < 0xa; i++) {
                    gWashRiceSwirlPieces.mPieces[i].mAngle =
                        gWashRiceSwirlPieces.mPieces[i].mAngle - swirlTurn >= 0
                            ? (u16) (gWashRiceSwirlPieces.mPieces[i].mAngle - swirlTurn)
                            : (u16) (0xffff - gWashRiceSwirlPieces.mPieces[i].mAngle);
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                        (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                            (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2 + 1] /
                            0x1000 +
                        0x80;
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
                        (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                            (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2] / 0x1000 +
                        0x60;
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                gWashRicePictures.mLayerPictures[i]->mAngle =
                    turn + gWashRicePictures.mLayerPictures[i]->mAngle <= 0xffff
                        ? (u16) (turn + gWashRicePictures.mLayerPictures[i]->mAngle)
                        : (u16) (turn + gWashRicePictures.mLayerPictures[i]->mAngle - 0xffff);
                if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
                    gWashRicePictures.mLayerPictures[i + 3]->mAngle =
                        turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle <= 0xffff
                            ? (u16) (turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle)
                            : (u16) (turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle - 0xffff);
                }
            }
            swirlTurn = (ABS(work->mStirSpeed) + 1) * 0xc8;
            if (work->mMode == 0) {
                for (i = 0; i < 0xa; i++) {
                    gWashRiceSwirlPieces.mPieces[i].mAngle =
                        swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle <= 0xffff
                            ? (u16) (swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle)
                            : (u16) (swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle - 0xffff);
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                        (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                            (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2 + 1] /
                            0x1000 +
                        0x80;
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
                        (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                            (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2] / 0x1000 +
                        0x60;
                }
            }
        }
    }
    if ((work->mFadedLayerCount == 0 && gWashRicePictures.mIndicatorPicture->mX >= 0x70) ||
        (work->mFadedLayerCount == 1 && gWashRicePictures.mIndicatorPicture->mX >= 0xc8)) {
        fadeWork = (struct WashRiceFadeWork *) AddTask(WashRiceFadeLayer, 0x15);
        fadeWork->mLayerIndex = work->mFadedLayerCount;
        fadeWork->mFadeFrames = 0;
        work->mFadedLayerCount++;
    }
    interval = 4 - ABS(work->mStirSpeed) / 0xc;
    if (interval == 0) {
        interval = 1;
    }
    if (work->mPlayFrames % interval == 0) {
        advance = 0;
        if (ABS(work->mStirSpeed) > 5) {
            advance = 1;
        } else if (ABS(work->mStirSpeed) > 0) {
            if (work->mPlayFrames % 8 == 0) {
                advance = 1;
            }
        } else {
            gWashRicePictures.mIndicatorPicture->mX = gWashRicePictures.mIndicatorPicture->mX - 1 > 0x10
                                                          ? (s16) (gWashRicePictures.mIndicatorPicture->mX - 1)
                                                          : (s16) 0x10;
        }
        gWashRicePictures.mIndicatorPicture->mX += advance;
        if (gWashRicePictures.mIndicatorPicture->mX > WASH_RICE_INDICATOR_MAX) {
            gWashRicePictures.mIndicatorPicture->mX = WASH_RICE_INDICATOR_MAX;
        }
        if (gWashRicePictures.mIndicatorPicture->mX < 0x10) {
            gWashRicePictures.mIndicatorPicture->mX = 0x10;
        }
        if (gWashRicePictures.mIndicatorPicture->mX == WASH_RICE_INDICATOR_MAX) {
            if (gWashRicePictures.mIndicatorPicture->mX == WASH_RICE_INDICATOR_MAX) {
                scatterWork = (struct WashRiceScatterWork *) AddTask(WashRiceScatter, 0x15);
                scatterWork->mScatterFrames = 0;
                scatterWork->mAngleRises = work->mAngleRises;
                scatterWork->mStirSpeed = work->mStirSpeed;
                scatterWork->mMode = work->mMode;
                if (work->mMode == 0) {
                    for (i = 0; i < 0xa; i++) {
                        gWashRicePictures.mLayerPictures[i + 0x12] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, -1, 2, PICTURE_ROTATED);
                        PlacePicture(gWashRicePictures.mLayerPictures[i + 0x12],
                                     gWashRiceSwirlPieces.mPieces[i].mPicture->mX,
                                     gWashRiceSwirlPieces.mPieces[i].mPicture->mY,
                                     (s16) (gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority + 1));
                    }
                } else {
                    for (i = 0; i < 0xa; i++) {
                        gWashRiceSwirlPieces.mPieces[i].mPicture =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, -1, WashRicePlayRandom(2) + 1, PICTURE_ROTATED);
                        gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                            (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                                (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2 + 1] /
                                0x1000 +
                            0x80;
                    }
                }
            }
            PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mOverflowSound);
            RecordStepResultWrapper(2);
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
                FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
            }
            SetClockState(CLOCK_STOPPED);
            work->mUpdateCallback = WashRiceWaitEnd;
        }
    }
    work->mPlayFrames++;
    if (work->mPlayFrames % (work->mClockFrameCount / 8) == 0 && work->mSpotCount < 0xa && work->mMode == 0) {
        do {
            gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mX = WashRicePlayRandom(0x8c) + 0x3a;
            gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mY = WashRicePlayRandom(0x8c) + 0x1a;
            offsetX = gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mX - 0x80;
            offsetY = gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mY - 0x60;
        } while (offsetX * offsetX + offsetY * offsetY > 0x1081);
        work->mSpotCount++;
    }
    if (work->mPlayFrames % 0x19 != 0) {
        return;
    }
    if ((work->mFlags & WASH_RICE_TURNED) == 0) {
        if (work->mStirSpeed < 0) {
            work->mStirSpeed = work->mStirSpeed + 5 < 0 ? (s16) (work->mStirSpeed + 5) : (s16) 0;
        }
        if (work->mStirSpeed > 0) {
            work->mStirSpeed = work->mStirSpeed - 5 > 0 ? (s16) (work->mStirSpeed - 5) : (s16) 0;
        }
    } else {
        work->mFlags &= 0xfff7;
    }
    if (work->mPrevStirSpeed == 0 && work->mStirSpeed == 0 && touch->mTouch != 1) {
        work->mIsStirring = FALSE;
    }
    work->mPrevStirSpeed = work->mStirSpeed;
}
