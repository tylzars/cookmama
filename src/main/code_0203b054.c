#include "main/code_0203b054.h"
#include "fixed_arctangent.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203ac18.h"
#include "main/code_0203b950.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

#define BEAT_EGG_DRAGGING 1
#define BEAT_EGG_ENDED 2
#define BEAT_EGG_PIECES_GONE 0x10

struct BeatEggPiece gBeatEggPieces[4];

static inline u16 SubtractBeatEggAngle(u16 angle, s16 step) {
    s32 difference;

    difference = angle - step;
    return difference >= 0 ? (u16) difference : (u16) (0xffff - angle);
}

static inline u16 WrapBeatEggAngle(s32 angle) {
    return angle <= 0xffff ? (u16) angle : (u16) (angle - 0xffff);
}

static inline void PlaceBeatEggPiece(s16 index) {
    gBeatEggPieces[index].mSprite->mX =
        gBeatEggPieces[index].mRadius * FX_CosIdx(gBeatEggPieces[index].mAngle) / 0x1000 + 0x82;
    gBeatEggPieces[index].mSprite->mY =
        gBeatEggPieces[index].mRadius * FX_SinIdx(gBeatEggPieces[index].mAngle) / 0x1000 + 0x50;
}

void BeatEggPlay(void) {
    struct BeatEggWork *work;
    struct TouchState *touch;
    s32 sector;
    s32 turned;
    BOOL moving;
    s32 value;
    s32 angle;
    s16 i;
    s16 j;
    s16 step;

    work = GetCurrentTask();
    touch = GetTouch();
    turned = 0;
    moving = FALSE;
    if (GetClockState() == CLOCK_TIME_UP || (work->mTurnCount >= 0x1f && work->mSplashCount == 0) || work->mSplashCount >= 0x28) {
        if (work->mSplashCount >= 0x28) {
            value = 2;
        } else if (work->mTurnCount >= 0x1f && work->mSplashCount == 0) {
            value = 0;
        } else if (work->mTurnCount >= 0x14) {
            value = 1;
        } else {
            value = 2;
        }
        work->mFlags |= BEAT_EGG_ENDED;
        RecordStepResultWrapper(value);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = BeatEggWaitEnd;
        return;
    }
    if (IsPicturePressed(gBeatEggSprites[0x2a], 0) != 0) {
        angle = FX_Atan2Idx(touch->mX - 0x82, touch->mY - 0x50);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= angle && angle <= (i + 1) * 0xffff / 0x20) {
                work->mPrevSector = i;
                work->mHalfTurnSector = 0x10;
                break;
            }
        }
        work->mPressX = touch->mX;
        work->mPressY = touch->mY;
        work->mFlags |= BEAT_EGG_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if ((work->mFlags & BEAT_EGG_DRAGGING) != 0) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mFlags &= 0xfffe;
            work->mDirection = -1;
            return;
        }
        angle = FX_Atan2Idx(touch->mX - 0x82, touch->mY - 0x50);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= angle && angle <= (i + 1) * 0xffff / 0x20) {
                sector = i;
                break;
            }
        }
        if (work->mDirection == -1) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                work->mDirection = 0;
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mDirection = 1;
            }
        } else if (work->mDirection == 0) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                moving = TRUE;
                if (work->mTurnSpeed == 0) {
                    work->mTurnSpeed = 1;
                }
                if (sector < 8 && work->mPrevSector > 0x18) {
                    work->mWrapped = TRUE;
                }
                if (work->mWrapped == TRUE && work->mHalfTurnSector < sector) {
                    turned = 1;
                    work->mTurnSpeed++;
                    work->mWrapped = FALSE;
                }
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mDirection = -1;
                work->mWrapped = FALSE;
            }
        } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
            moving = TRUE;
            if (work->mTurnSpeed == 0) {
                work->mTurnSpeed = -1;
            }
            if (sector > 0x18 && work->mPrevSector < 8) {
                work->mWrapped = TRUE;
            }
            if (work->mWrapped == TRUE && work->mHalfTurnSector > sector) {
                turned = 1;
                work->mTurnSpeed--;
                work->mWrapped = FALSE;
            }
        } else if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
            work->mDirection = -1;
            work->mWrapped = FALSE;
        }
        work->mPrevSector = sector;
        if (turned == 1) {
            if (work->mTurnCount < 0x1f) {
                work->mTurnCount++;
            }
            turned = work->mTurnCount * 0x1f / 0x1f;
            PlaySoundEffect(0x3c);
            gBeatEggSprites[0]->mAlpha = turned;
            if (work->mTurnCount < 0x1f && work->mTurnCount % 0xf == 0 && gBeatEggSprites[0]->mAlpha < 0x19) {
                for (j = 0; j < 4; j++) {
                    SetPictureCell(gBeatEggPieces[j].mSprite, work->mTurnCount / 0xf);
                    if (gBeatEggSprites[0]->mAlpha >= 0x19) {
                        gBeatEggPieces[j].mSprite->mX = -0x32;
                    }
                }
                if (gBeatEggSprites[0]->mAlpha >= 0x19) {
                    work->mFlags |= BEAT_EGG_PIECES_GONE;
                }
            }
        }
    }
    if (work->mTurnSpeed > 0) {
        work->mAngleIncreasing = FALSE;
    } else {
        work->mAngleIncreasing = TRUE;
    }
    if (ABS(work->mTurnSpeed) > 0) {
        step = (ABS(work->mTurnSpeed) + 1) * 0x64;
        if (work->mAngleIncreasing == FALSE) {
            gBeatEggSprites[0]->mAngle = SubtractBeatEggAngle(gBeatEggSprites[0]->mAngle, step);
            gBeatEggSprites[1]->mAngle = SubtractBeatEggAngle(gBeatEggSprites[1]->mAngle, step);
            if ((work->mFlags & BEAT_EGG_PIECES_GONE) == 0) {
                step = (ABS(work->mTurnSpeed) + 1) * 0xc8;
                for (j = 0; j < 4; j++) {
                    gBeatEggPieces[j].mAngle = SubtractBeatEggAngle(gBeatEggPieces[j].mAngle, step);
                    PlaceBeatEggPiece(j);
                }
            }
        } else {
            gBeatEggSprites[0]->mAngle = WrapBeatEggAngle(gBeatEggSprites[0]->mAngle + step);
            gBeatEggSprites[1]->mAngle = WrapBeatEggAngle(gBeatEggSprites[1]->mAngle + step);
            if ((work->mFlags & BEAT_EGG_PIECES_GONE) == 0) {
                step = (ABS(work->mTurnSpeed) + 1) * 0xc8;
                for (j = 0; j < 4; j++) {
                    gBeatEggPieces[j].mAngle = WrapBeatEggAngle(step + gBeatEggPieces[j].mAngle);
                    PlaceBeatEggPiece(j);
                }
            }
        }
    }
    work->mPlayFrames++;
    value = 0xa - (ABS(work->mTurnSpeed) - 0xf);
    if (value < 1) {
        value = 1;
    }
    if (ABS(work->mTurnSpeed) >= 0xf && work->mPlayFrames % value == 0 && work->mSplashCount < 0x28) {
        BeatEggAddSplash(work->mSplashCount + 2);
        work->mSplashCount++;
    }
    if (ABS(work->mTurnSpeed) < 0xf && work->mPlayFrames % 0xa == 0 && work->mSplashCount > 0) {
        work->mSplashCount--;
        gBeatEggSprites[work->mSplashCount + 2]->mX = -0x32;
    }
    if (work->mPlayFrames % 0x19 == 0 && moving == 0 && work->mTurnSpeed != 0) {
        work->mTurnSpeed += work->mTurnSpeed > 0 ? -1 : 1;
    }
}
