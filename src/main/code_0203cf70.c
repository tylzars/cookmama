#include "main/code_0203cf70.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0203c170.h"
#include "main/code_0203cd94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

void PlaceOnStickPlay(void) {
    struct PlaceOnStickWork *work;
    struct TouchState *touch;
    s32 held;
    s16 prevY;
    s16 i;
    s16 other;
    s32 found;
    s32 height;
    struct RandomState *random;
    s16 spot;
    s32 spare;
    s16 prevX;
    s32 clear;
    s32 nearStick;

    work = GetCurrentTask();
    touch = GetTouch();
    found = 0;
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if ((work->mFlags & PLACE_ON_STICK_DRAGGING) == 0) {
        for (i = 0; i < 0x24; i++) {
            if (IsPicturePressed(gPlaceOnStickPictures.mPictures[i + 0xc], 0) != 0) {
                if (gPlaceOnStickPieces[i].mStackPos == -1) {
                    found = 1;
                } else if (gPlaceOnStickPieces[i].mStackPos ==
                           work->mStackCounts[gPlaceOnStickPieces[i].mStickIndex] - 1) {
                    work->mStackedCount--;
                    work->mStackCounts[gPlaceOnStickPieces[i].mStickIndex]--;
                    gPlaceOnStickPieces[i].mStackPos = -1;
                    gPlaceOnStickPieces[i].mStacked = 0;
                    found = 1;
                }
                if (found == 1) {
                    work->mHeldPieceIndex = i;
                    if (gPlaceOnStickPieces[i].mTakenFromTray == 0) {
                        gPlaceOnStickTraySpotTaken[gPlaceOnStickPieces[i].mTraySpot] = 0;
                        gPlaceOnStickPieces[i].mTakenFromTray = 1;
                    }
                    work->mFlags |= PLACE_ON_STICK_DRAGGING;
                    gPlaceOnStickPictures.mPictures[i + 0xc]->mPriority = 2;
                    PlaySoundEffect(0xb);
                    return;
                }
            }
        }
        return;
    }
    held = work->mHeldPieceIndex + 0xc;
    if (touch->mTouch != 1) {
        work->mFlags &= 0xfffe;
        gPlaceOnStickPictures.mPictures[held]->mPriority = 2;
        return;
    }
    prevY = gPlaceOnStickPictures.mPictures[held]->mY;
    gPlaceOnStickPictures.mPictures[held]->mY = touch->mY;
    if (gPlaceOnStickPictures.mPictures[held]->mY < 0x34) {
        gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = -1;
    }
    for (i = 0; i < work->mStickCount; i++) {
        if (gPlaceOnStickPictures.mPictures[held]->mX - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 &&
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 <= gPlaceOnStickPictures.mPictures[held]->mX + 8 &&
            gPlaceOnStickPictures.mPictures[held]->mY - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 &&
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 <= gPlaceOnStickPictures.mPictures[held]->mY + 8) {
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = i;
            for (other = 0; other < 0x24; other++) {
                if (other != work->mHeldPieceIndex && i == gPlaceOnStickPieces[other].mStickIndex) {
                    if ((prevY < gPlaceOnStickPictures.mPictures[other + 0xc]->mY &&
                         gPlaceOnStickPieces[other].mStacked == 0 &&
                         gPlaceOnStickPictures.mPictures[other + 0xc]->mY - 0x10 <=
                             gPlaceOnStickPictures.mPictures[held]->mY) ||
                        (prevY >= gPlaceOnStickPictures.mPictures[other + 0xc]->mY &&
                         PlaceOnStickDoPicturesOverlap(gPlaceOnStickPictures.mPictures[held],
                                                       gPlaceOnStickPictures.mPictures[other + 0xc]) != 0)) {
                        found = 1;
                        break;
                    }
                }
            }
            if (prevY > 0x94 || work->mStackCounts[i] >= 4 || found == 1) {
                gPlaceOnStickPictures.mPictures[held]->mY = prevY;
                return;
            }
            height = work->mStackCounts[i] * 0x14;
            if (gPlaceOnStickPictures.mPictures[held]->mY < 0x6e - height &&
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch == 1) {
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch = 0;
                return;
            }
            if (0x78 - height > gPlaceOnStickPictures.mPictures[held]->mY) {
                return;
            }
            gPlaceOnStickPictures.mPictures[held]->mY = 0x78 - height;
            if (gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch == 1) {
                return;
            }
            PlaySoundEffect(0x42);
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStackPos = work->mStackCounts[i];
            if (gPlaceOnStickPieces[work->mHeldPieceIndex].mSpareAdded == 0 && work->mSpareUsedCount < 0x18) {
                do {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    spot = (u16) ((u32) ((random->mValue >> 0x10) * 0xc) >> 0x10);
                } while (gPlaceOnStickTraySpotTaken[spot] == 1);
                gPlaceOnStickTraySpotTaken[spot] = 1;
                gPlaceOnStickPieces[work->mSpareUsedCount + 0xc].mTraySpot = spot;
                gPlaceOnStickPieces[work->mSpareUsedCount + 0xc].mKind =
                    gPlaceOnStickPieces[work->mHeldPieceIndex].mKind;
                spare = work->mSpareUsedCount + 0x18;
                PlacePicture(gPlaceOnStickPictures.mPictures[spare], (s16) (spot / 6 * 0x16 + 0xdc),
                             (s16) (spot % 6 * 0x14 + 0x28), 2);
                SetPictureCell(gPlaceOnStickPictures.mPictures[spare],
                               gPlaceOnStickPieces[work->mHeldPieceIndex].mKind * 2);
                work->mSpareUsedCount++;
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSpareAdded = 1;
            }
            work->mPlacedKinds[i][work->mStackCounts[i]] = gPlaceOnStickPieces[work->mHeldPieceIndex].mKind;
            work->mStackedCount++;
            work->mStackCounts[i]++;
            work->mFlags &= 0xfffe;
            gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch = 1;
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStacked = TRUE;
            if (work->mStackedCount >= work->mStickCount * 4) {
                PlaceOnStickJudge();
            }
            return;
        }
        gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = -1;
    }
    prevX = gPlaceOnStickPictures.mPictures[held]->mX;
    clear = 1;
    for (i = 0; i < work->mStickCount; i++) {
        if (gPlaceOnStickPictures.mPictures[held]->mX - 0x10 > gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 ||
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 > gPlaceOnStickPictures.mPictures[held]->mX + 0x10 ||
            gPlaceOnStickPictures.mPictures[held]->mY - 8 > gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 ||
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 > gPlaceOnStickPictures.mPictures[held]->mY + 8) {
            gPlaceOnStickPictures.mPictures[held]->mX = touch->mX;
            if (gPlaceOnStickPictures.mPictures[held]->mX - 0x10 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 &&
                gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 <= gPlaceOnStickPictures.mPictures[held]->mX + 0x10 &&
                gPlaceOnStickPictures.mPictures[held]->mY - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 &&
                gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 <= gPlaceOnStickPictures.mPictures[held]->mY + 8) {
                clear = 0;
                nearStick = i;
            }
        } else {
            clear = 0;
            nearStick = i;
        }
        gPlaceOnStickPictures.mPictures[held]->mX = prevX;
    }
    gPlaceOnStickPictures.mPictures[held]->mX = prevX;
    if (clear == 1 || gPlaceOnStickPictures.mPictures[held]->mY < 0x3e) {
        gPlaceOnStickPictures.mPictures[held]->mX = touch->mX;
        return;
    }
    if (gPlaceOnStickPictures.mPictures[held]->mX < gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX) {
        gPlaceOnStickPictures.mPictures[held]->mX = gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX - 0x18;
    } else {
        gPlaceOnStickPictures.mPictures[held]->mX = gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX + 0x18;
    }
    if (gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex != -1) {
        return;
    }
    work->mFlags &= 0xfffe;
    gPlaceOnStickPictures.mPictures[held]->mPriority = 1;
}
