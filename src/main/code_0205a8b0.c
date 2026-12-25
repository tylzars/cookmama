#include "main/code_0205a8b0.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02059c34.h"
#include "main/code_0206e6a4.h"

void (*gChopNextScene)();

void ChopWaitStart(void) {
    struct ChopWork *work;
    s32 frames;
    struct ChopParams *params;
    struct ChopParams *otherParams;
    struct Picture *picture;
    s32 remaining;
    s32 scaledY;
    s32 scaledAlpha;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames < 0x1e) {
        work->mStateFrames = frames + 1;
        if (gChopKind == 0x11) {
            params = gChopParams;
            work->mSlidingPicture->mX = (params->mWidth / 2) + 0x24 - params->mSliceWidth;
        } else {
            otherParams = gChopParams;
            work->mSlidingPicture->mX = (otherParams->mWidth / 2) + 0x44 - otherParams->mSliceWidth;
        }
        picture = work->mSlidingPicture;
        remaining = 0x1e - work->mStateFrames;
        picture->mX = picture->mX - (remaining << 7) / 0x1e;
        scaledY = (0x1e - work->mStateFrames) * 0x98;
        work->mSlidingPicture->mY = scaledY / 0x1e + 0x48;
        work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
        work->mSlidingShadowPicture->mY = work->mSlidingPicture->mY + 4;
        scaledAlpha = work->mStateFrames * 0x1f;
        work->mKnifePicture->mAlpha = scaledAlpha / 0x1e;
        return;
    }
    GetCooking()->mUnk_1c = 0;
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = ChopPlay;
}

void ChopPlay(void) {
    struct ChopWork *work;
    s32 finished;
    s32 frames;
    struct ChopParams *params;
    s32 goal;
    s32 done;
    struct Picture *slidingPicture;
    struct Picture *knifePicture;
    struct Picture *secondPicture;

    work = GetCurrentTask();
    finished = 0;
    work->mCutGapFrames = work->mCutGapFrames + 1;
    frames = work->mStateFrames;
    if (frames == 0) {
        if (IsPicturePressed(work->mKnifePicture, finished) != 0) {
            work->mCutCount = work->mCutCount + 1;
            work->mStateFrames = work->mStateFrames + 1;
            ChopCutFood();
            if (gChopKind == 0x11) {
                work->mSecondPicture->mAlpha = 0x1f;
                SetPictureCell(work->mKnifePicture, 0xe);
            } else {
                SetPictureCell(work->mKnifePicture, 0xf);
            }
            PlaySoundEffect(gChopParams->mSoundEffect);
        }
    } else {
        work->mStateFrames = frames + 1;
        if (work->mStateFrames == 8) {
            work->mStateFrames = finished;
            work->mCutGapFrames = finished;
            params = gChopParams;
            goal = params->mCutCount;
            done = work->mCutCount;
            if (done >= goal) {
                finished = 1;
            } else {
                slidingPicture = work->mSlidingPicture;
                slidingPicture->mX = slidingPicture->mX - params->mSliceWidth;
                work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
                knifePicture = work->mKnifePicture;
                knifePicture->mX = knifePicture->mX - gChopParams->mSliceWidth;
            }
            if (gChopKind == 0x11) {
                SetPictureCell(work->mKnifePicture, 0xd);
                secondPicture = work->mSecondPicture;
                secondPicture->mX = secondPicture->mX - gChopParams->mSliceWidth;
            } else {
                SetPictureCell(work->mKnifePicture, 0x10);
            }
        }
    }
    if (work->mStateFrames != 0) {
        return;
    }
    if (finished != 1 && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = ChopWaitEnd;
}

void ChopWaitEnd(void) {
    struct ChopWork *work;
    struct CookingState *cooking;
    s32 done;
    s32 goal;
    s32 scaledGoal;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0x14) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mCutCount == gChopParams->mCutCount) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            done = work->mCutCount;
            goal = gChopParams->mCutCount;
            if (done == goal && work->mQuickCutCount >= (goal << 3) / 0xa) {
                RecordStepResult(0);
            } else {
                scaledGoal = goal << 3;
                if (done >= scaledGoal / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gChopNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void ChopCutFood(void) {
    struct ChopWork *work;
    struct ChopPieceWork *piece;
    struct ChopParams *params;
    struct ChopParams *sourceParams;
    struct ChopParams *rectParams;

    work = GetCurrentTask();
    piece = (struct ChopPieceWork *) (gChopParams->mUseSlices == 0 ? AddTask(ChopScrapsInit, 0x10)
                                                                   : AddTask(ChopSliceInit, 0x10));
    params = gChopParams;
    piece->mX = (params->mWidth / 2) + 0x68 - params->mSliceWidth * work->mCutCount;
    piece->mY = 0x58;
    sourceParams = gChopParams;
    piece->mSrcRight = sourceParams->mSrcX + sourceParams->mWidth - sourceParams->mSliceWidth * work->mCutCount;
    piece->mSrcY = gChopParams->mSrcY;
    piece->mHeight = gChopParams->mHeight;
    piece->mCutNumber = work->mCutCount;
    piece->mCutGapFrames = work->mCutGapFrames;
    if (work->mCutGapFrames < 0x10) {
        work->mQuickCutCount = work->mQuickCutCount + 1;
    }
    rectParams = gChopParams;
    SetImagePictureRect(work->mFoodPicture, rectParams->mSrcX, rectParams->mSrcY,
                        (u16) (rectParams->mWidth - rectParams->mSliceWidth * work->mCutCount), rectParams->mHeight);
}

void ChopScrapsInit(void) {
    struct ChopPieceWork *piece;
    s32 i;
    s32 rowY;
    s32 kind;
    struct RandomState *random;
    u16 anim;
    s32 distance;
    s16 midY;
    s16 farY;
    s16 nearY;
    s32 kindNow;
    struct RandomState *jitterRandom;
    s32 jitter;
    struct RandomState *signRandom;
    struct Picture *moved;
    struct Picture *movedSecond;
    s32 gapFrames;
    struct Picture *mid;
    struct Picture *midSecond;
    struct Picture *full;
    struct Picture *fullSecond;
    struct Picture *small;
    struct Picture *smallSecond;
    struct RandomState *shakeRandom;
    s32 shake;
    struct RandomState *shakeSignRandom;
    struct Picture *shaken;
    struct Picture *shakenSecond;
    s32 shakeGapFrames;
    struct Picture *shakeMid;
    struct Picture *shakeMidSecond;
    struct Picture *shakeFull;
    struct Picture *shakeFullSecond;
    struct Picture *shakeSmall;
    struct Picture *shakeSmallSecond;
    s32 plainGapFrames;
    struct Picture *plainMid;
    struct Picture *plainMidSecond;
    struct Picture *plainFull;
    struct Picture *plainFullSecond;
    struct Picture *plainSmall;
    struct Picture *plainSmallSecond;

    piece = GetCurrentTask();
    for (i = 0, rowY = 0x48; i < 3; rowY += 0x10, i++) {
        kind = gChopKind;
        if (kind == 4 || kind == 0xa || kind == 0xd) {
            if (i != 1) {
                continue;
            }
        } else if (piece->mCutGapFrames >= 0x10 && i == 1) {
            continue;
        }
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        anim = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10);
        piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp10Files, 0, anim, PICTURE_SCALED);
        piece->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp10Files, 0, anim + 4, PICTURE_SCALED);
        piece->mPicture->mX = piece->mX - 4;
        piece->mSecondPicture->mX = piece->mX - 4;
        piece->mPicture->mPriority = 0x3b - piece->mCutNumber;
        piece->mSecondPicture->mPriority = 0x3c;
        distance = gChopParams->mSliceWidth * piece->mCutNumber;
        if (distance <= 8) {
            nearY = rowY;
            piece->mPicture->mY = nearY;
            piece->mSecondPicture->mY = nearY;
        } else if (distance <= 0x10) {
            midY = i * 0x14 + 0x44;
            piece->mPicture->mY = midY;
            piece->mSecondPicture->mY = midY;
        } else {
            farY = i * 0x18 + 0x40;
            piece->mPicture->mY = farY;
            piece->mSecondPicture->mY = farY;
        }
        kindNow = gChopKind;
        if (kindNow == 4) {
            plainGapFrames = piece->mCutGapFrames;
            if (plainGapFrames < 8) {
                piece->mPicture->mScaleY = 0xaaa;
                plainSmall = piece->mPicture;
                plainSmall->mScaleX = plainSmall->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                plainSmallSecond = piece->mSecondPicture;
                plainSmallSecond->mScaleX = plainSmallSecond->mScaleY;
            } else if (plainGapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xccc;
                plainMid = piece->mPicture;
                plainMid->mScaleX = plainMid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xccc;
                plainMidSecond = piece->mSecondPicture;
                plainMidSecond->mScaleX = plainMidSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                plainFull = piece->mPicture;
                plainFull->mScaleX = plainFull->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                plainFullSecond = piece->mSecondPicture;
                plainFullSecond->mScaleX = plainFullSecond->mScaleY;
            }
        } else if (kindNow == 0xa || kindNow == 0xd) {
            shakeRandom = GetRandomState();
            shakeRandom->mValue = shakeRandom->mMultiplier * shakeRandom->mValue + shakeRandom->mIncrement;
            shake = (u16) ((u32) ((shakeRandom->mValue >> 0x10) * 3) >> 0x10) << 1;
            shakeSignRandom = GetRandomState();
            shakeSignRandom->mValue =
                shakeSignRandom->mMultiplier * shakeSignRandom->mValue + shakeSignRandom->mIncrement;
            if ((u16) ((u32) ((shakeSignRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
                shake *= -1;
            }
            shaken = piece->mPicture;
            shaken->mY = shaken->mY + shake;
            shakenSecond = piece->mSecondPicture;
            shakenSecond->mY = shakenSecond->mY + shake;
            shakeGapFrames = piece->mCutGapFrames;
            if (shakeGapFrames < 8) {
                piece->mPicture->mScaleY = 0xaaa;
                shakeSmall = piece->mPicture;
                shakeSmall->mScaleX = shakeSmall->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                shakeSmallSecond = piece->mSecondPicture;
                shakeSmallSecond->mScaleX = shakeSmallSecond->mScaleY;
            } else if (shakeGapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xccc;
                shakeMid = piece->mPicture;
                shakeMid->mScaleX = shakeMid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xccc;
                shakeMidSecond = piece->mSecondPicture;
                shakeMidSecond->mScaleX = shakeMidSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                shakeFull = piece->mPicture;
                shakeFull->mScaleX = shakeFull->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                shakeFullSecond = piece->mSecondPicture;
                shakeFullSecond->mScaleX = shakeFullSecond->mScaleY;
            }
        } else {
            jitterRandom = GetRandomState();
            jitterRandom->mValue = jitterRandom->mMultiplier * jitterRandom->mValue + jitterRandom->mIncrement;
            jitter = (u16) ((u32) ((jitterRandom->mValue >> 0x10) * 3) >> 0x10) << 2;
            signRandom = GetRandomState();
            signRandom->mValue = signRandom->mMultiplier * signRandom->mValue + signRandom->mIncrement;
            if ((u16) ((u32) ((signRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
                jitter *= -1;
            }
            moved = piece->mPicture;
            moved->mY = moved->mY + jitter;
            movedSecond = piece->mSecondPicture;
            movedSecond->mY = movedSecond->mY + jitter;
            gapFrames = piece->mCutGapFrames;
            if (gapFrames < 8) {
                piece->mPicture->mScaleY = 0x800;
                small = piece->mPicture;
                small->mScaleX = small->mScaleY;
                piece->mSecondPicture->mScaleY = 0x800;
                smallSecond = piece->mSecondPicture;
                smallSecond->mScaleX = smallSecond->mScaleY;
            } else if (gapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xaaa;
                mid = piece->mPicture;
                mid->mScaleX = mid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                midSecond = piece->mSecondPicture;
                midSecond->mScaleX = midSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                full = piece->mPicture;
                full->mScaleX = full->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                fullSecond = piece->mSecondPicture;
                fullSecond->mScaleX = fullSecond->mScaleY;
            }
        }
    }
    piece->mUpdateCallback = NopChopPiece;
}
