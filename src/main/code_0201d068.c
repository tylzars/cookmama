#include "main/code_0201d068.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053788.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gResultFoodFiles;
struct PictureFiles gResultFiles;
struct PictureFiles gResultInfoU02Files;

struct PictureFiles gResultInfoU01Files;
struct PictureFiles gResultFontFiles;

void CreateResultPictures(struct ResultWork *work) {
    work->mUnk_30 = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFiles, -1, 0, 0);
    PlacePicture(work->mUnk_30, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mUnk_30, 0);
    work->mUnk_34 = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFiles, -1, 1, 0);
    PlacePicture(work->mUnk_34, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mUnk_34, 0);
    work->mUnk_38 = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFiles, 4, -1, 0);
    PlacePicture(work->mUnk_38, 0x80, 0x60, 1);
    if (GetCooking()->mCookMode != 3) {
        return;
    }
    work->mUnk_3c = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 0, -1, 0);
    PlacePicture(work->mUnk_3c, 0x80, 0x60, 0x32);
    work->mUnk_40 = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 1, -1, 0);
    PlacePicture(work->mUnk_40, 0x80, 0x60, 0x33);
    work->mUnk_44 = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 2, -1, 0);
    PlacePicture(work->mUnk_44, 0x80, 0x60, 0x34);
    SetPictureAlpha(work->mUnk_44, 0xf);
}

s32 PrintResultRecipeName(void) {
    struct CookingState *cooking;
    struct TextParams *params;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (cooking->mCookMode == 3) {
        params = SetupTextParams(0x18);
        StrcpyWrapper(params->mString, GetMixName(cooking->mMixRecipeId, cooking->mBaseRecipeId));
        return CreateTextFromTable(0x18, &gResultFontFiles);
    }
    SetupTextParams(0x17)->mString = cooking->mRecipe->mName + 1;
    return CreateTextFromTable(0x17, &gResultFontFiles);
}

void StartResultEffects(s32 score) {
    struct Task *effectWork;
    s32 effectIndex;
    s32 effectCount;

    effectCount = score / 8;
    effectIndex = 0;
    if (effectCount <= 0) {
        return;
    }
    do {
        effectWork = AddTask(AdvanceResultEffect, 0x10);
        effectWork->mUnk_24 = effectIndex;
        effectIndex++;
        effectWork->mUnk_28 = effectCount;
    } while (effectIndex < effectCount);
}

void AdvanceResultEffect(void) {
    struct ResultEffectWork *work;
    s32 state;
    u16 waitRange;
    struct RandomState *waitRandom;
    u16 wait;
    struct RandomState *delayRandom;
    struct RandomState *replayRandom;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            waitRange = work->mCount * 0x1e;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            if (waitRange == 0) {
                wait = waitRandom->mValue >> 0x10;
            } else {
                wait = (u32) ((waitRandom->mValue >> 0x10) * waitRange) >> 0x10;
            }
            work->mTimer = wait;
            delayRandom = GetRandomState();
            delayRandom->mValue = delayRandom->mMultiplier * delayRandom->mValue + delayRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((delayRandom->mValue >> 0x10) * 0x78) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            work->mPictures[work->mIndex] = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU02Files, -1, 0xb, 0);
            PlacePicture(work->mPictures[work->mIndex], (s16) ComputeResultEffectX(work), 0x60, 0xa);
            RandomizePictureAnimTime(work->mPictures[work->mIndex]);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mPictures[work->mIndex]) != 1) {
                return;
            }
            replayRandom = GetRandomState();
            replayRandom->mValue = replayRandom->mMultiplier * replayRandom->mValue + replayRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((replayRandom->mValue >> 0x10) * 0x78) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case 3:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            SetPictureAnim(work->mPictures[work->mIndex], 0xb);
            work->mState = work->mState - 1;
            break;
    }
}

s32 ComputeResultEffectX(struct ResultEffectWork *work) {
    s32 count;
    s32 spacing;
    s32 left;

    count = work->mCount;
    spacing = 0x100 / count;
    left = 0x80 - count / 2 * spacing;
    if (count % 2 == 0) {
        left += spacing / 2;
    }
    return left + work->mIndex * spacing;
}

void AdvanceResultRank(void) {
    struct ResultWork *work;
    s32 state;
    s32 rank;
    struct Picture *flat;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 hideFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    struct Picture *imagePicture;
    struct Picture *animPicture;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            rank = GetScoreRank(1, GetCooking()->mRecipeId);
            if (rank > 2) {
                PlaySoundEffect(0x12);
                work->mState = 0x63;
                return;
            }
            work->mUnk_50 = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU01Files, -1, rank + 3, PICTURE_SCALED);
            PlacePicture(work->mUnk_50, 0x118, 0, 2);
            work->mUnk_50->mScaleY = 0;
            flat = work->mUnk_50;
            flat->mScaleX = flat->mScaleY;
            work->mUnk_54 = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU01Files, 0x46, -1, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mUnk_54, 0x11b, 3, 3);
            work->mUnk_54->mAlpha = 0;
            SetPictureObjMode(work->mUnk_54, 1);
            if (rank == 0) {
                work->mUnk_58 = CreatePicture(PICTURE_KIND_SUB, &gResultInfoU02Files, -1, 0xa, PICTURE_SCALED);
                PlacePicture(work->mUnk_58, 0xe0, 0x48, 1);
            }
            work->mState++;
            break;
        case 1:
            work->mStateFrames++;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mUnk_50;
                growX->mScaleX += 0x200;
                growY = work->mUnk_50;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PlaySoundEffect(0x14 - GetScoreRank(1, GetCooking()->mRecipeId));
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mUnk_50;
                settleX->mScaleX -= 0x100;
                settleY = work->mUnk_50;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mUnk_50->mScaleY = 0x1000;
            full = work->mUnk_50;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames++;
            hideFrames = work->mStateFrames;
            if (hideFrames <= 2) {
                swellX = work->mUnk_50;
                swellX->mScaleX += 0x100;
                swellY = work->mUnk_50;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (hideFrames <= 9) {
                shrinkX = work->mUnk_50;
                shrinkX->mScaleX -= 0x200;
                shrinkY = work->mUnk_50;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mUnk_50->mScaleY = 0;
            gone = work->mUnk_50;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (IsPictureAnimFinished(work->mUnk_50) != 1) {
                return;
            }
            FreePictureAnim(work->mUnk_50);
            imagePicture = work->mUnk_50;
            imagePicture->mImageIndex += 3;
            animPicture = work->mUnk_50;
            SetPictureAnim(animPicture, animPicture->mImageIndex);
            work->mUnk_54->mAlpha = 0xb;
            work->mState++;
            break;
        case 4:
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mUnk_50));
            FreePictureAndClearPointer((&work->mUnk_54));
            FreePictureAndClearPointer((&work->mUnk_58));
            work->mRemoveRequested = TRUE;
            break;
    }
}
