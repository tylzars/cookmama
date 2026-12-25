#include "main/code_0206fccc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206f058.h"

#define PUFF_BURST_STEP_START 0
#define PUFF_BURST_STEP_DELAY 1
#define PUFF_BURST_STEP_EMIT 2

s32 gSauteCookFrameCounts[4] = {0x2d0, 0x258, 0x1e0, 0x168};
struct SauteRecipe *gSauteRecipe;

s32 gCutStageKinds[5] = {0, 3, 1, 2, 7};
struct CutParams gCutStageParams[5] = {{0x258, 0, 0, 0x70, 0x38, 0, 0x38, 0x70, 0x10, 0, 8, {0, 0}, 0x40, 0, 0xd, 0xa},
                                       {0x384, 0, 0, 0x90, 0x40, 0, 0x40, 0x90, 0x10, 0, 0x10, {0, 0}, 0xd0, 1, 8, 8},
                                       {0x4b0, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 0x10, {0, 0}, 0x140, 1, 9, 6},
                                       {0x4b0, 0, 0, 0x78, 0x28, 0, 0x28, 0x78, 0x18, 0, 8, {0, 0}, 0xb0, 1, 0xe, 0xc},
                                       {0x5dc, 0, 0, 0x80, 0x20, 0, 0, 0, 0, 0, 4, {0, 0}, 0xc0, 0, 0x1c, 0}};
struct CutParams gCutKindParams[9] = {{0x258, 0, 0, 0x70, 0x38, 0, 0x38, 0x70, 0x10, 0, 8, {0, 0}, 0x40, 0, 0xd, 0xa},
                                      {0x4b0, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 0x10, {0, 0}, 0x100, 1, 9, 6},
                                      {0x4b0, 0, 0, 0x78, 0x28, 0, 0x28, 0x78, 0x18, 0, 8, {0, 0}, 0x90, 1, 0xe, 0xc},
                                      {0x384, 0, 0, 0x90, 0x40, 0, 0x40, 0x90, 0x10, 0, 0x10, {0, 0}, 0xc0, 1, 8, 8},
                                      {0x12c, 0, 0, 0x40, 0x38, 0, 0, 0, 0, 0, 8, {0, 0}, 0x40, 0, 7, 0},
                                      {0x258, 0, 0, 0x50, 0x50, 0, 0, 0, 0, 0, 8, {0, 0}, 0x80, 0, 9, 0},
                                      {0x4b0, 0, 0, 0x78, 0x38, 0, 0x38, 0x78, 8, 0, 8, {0, 0}, 0x90, 1, 0xe, 4},
                                      {0x834, 0, 0, 0x80, 0x20, 0, 0, 0, 0, 0, 4, {0, 0}, 0xc0, 0, 0x1c, 0},
                                      {0x834, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 8, {0, 0}, 0xe0, 1, 0x11, 6}};

void SautePieceAppear(void) {
    struct SautePieceWork *work;
    s32 frames;
    struct SauteWork *waiting;
    s32 alpha;
    s32 age;
    struct Picture *piece;
    struct SauteWork *parent;
    s32 variant;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        waiting = work->mSauteWork;
        if (waiting->mLastAddedHandle - 1 != work->mIngredientIndex) {
            return;
        }
        if (waiting->mAddStep == 1) {
            PlaySoundEffect(0x19);
            work->mSauteWork->mAddStep = 2;
        }
        work->mStateFrames = work->mStateFrames + 1;
        return;
    }
    alpha = frames * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1e;
    age = work->mStateFrames;
    work->mPicture->mScaleY = 0x2000 - (age << 0xc) / 0x1e;
    piece = work->mPicture;
    piece->mScaleX = piece->mScaleY;
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        return;
    }
    parent = work->mSauteWork;
    if (parent->mAddStep != 0) {
        if (parent->mAddedCount == 1) {
            StopSound(0x35);
            PlaySoundEffect(0x27);
        }
        PlaySoundEffect(0x29);
        work->mSauteWork->mAddStep = 0;
    }
    variant = gSauteRecipe->mVariant;
    if (variant == 0xa || (variant == 0x13 && work->mIngredientIndex == 0)) {
        SetPictureCell(work->mPicture, work->mIngredient * 5 + 8);
    }
    work->mStateFrames = 0;
    work->mPicture->mFlags = PICTURE_ROTATED;
    work->mPicture->mPriority = work->mPieceIndex + 0x14;
    work->mShadowPicture->mAlpha = 0x10;
    work->mUpdateCallback = SautePieceCook;
}

void SautePieceCook(void) {
    struct SautePieceWork *work;
    struct TouchState *touch;
    s32 cookLevel;
    struct SauteWork *overdone;
    struct SauteWork *done;
    struct RandomState *drift;
    struct Picture *drifter;
    s32 driftStep;
    s32 touchDx;
    s32 touchDy;
    s32 touchAngle;
    s32 spread;
    struct RandomState *sideRandom;
    s32 side;
    struct RandomState *spreadRandom;
    const struct Unk0207c53c *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;
    struct Picture *piece;
    s32 spin;
    struct RandomState *soundRandom;
    struct RandomState *turnRandom;
    s32 turn;
    struct Picture *picture;
    s32 panDx;
    s32 panDy;
    s32 edgeIndex;
    const struct Unk0207c53c *edgeTable;
    s32 edgeX;
    s32 edgeY;
    s32 cooked;
    s32 levelFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        cookLevel = work->mStateFrames / gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
        if (cookLevel == 2) {
            done = work->mSauteWork;
            done->mDoneCount = done->mDoneCount + 1;
        } else if (cookLevel == 3) {
            overdone = work->mSauteWork;
            overdone->mOverdoneCount = overdone->mOverdoneCount + 1;
        }
        work->mStateFrames = 0;
        work->mUpdateCallback = SautePieceRest;
        return;
    }
    drift = GetRandomState();
    drift->mValue = drift->mMultiplier * drift->mValue + drift->mIncrement;
    drifter = work->mPicture;
    driftStep = work->mSauteWork->mPanMoveY * ((u16) (((drift->mValue >> 0x10) * 3) >> 0x10) + 1);
    drifter->mY = drifter->mY + driftStep / 3;
    if (touch->mTouch == 1 && work->mSauteWork->mTouchSpeedSquared > 3) {
        touchDx = work->mPicture->mX - touch->mX;
        touchDy = work->mPicture->mY - touch->mY;
        if (touchDx * touchDx + touchDy * touchDy <= 0x400) {
            SetPictureAnim(work->mPicture,
                           work->mIngredient * 6 +
                               work->mStateFrames /
                                   gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]]);
            touchAngle = FX_Atan2Idx(touchDy, touchDx);
            sideRandom = GetRandomState();
            sideRandom->mValue = sideRandom->mMultiplier * sideRandom->mValue + sideRandom->mIncrement;
            side = (u16) (((sideRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
            spreadRandom = GetRandomState();
            sinTable = data_0207c53c;
            spreadRandom->mValue = spreadRandom->mMultiplier * spreadRandom->mValue + spreadRandom->mIncrement;
            spread = (u16) (((spreadRandom->mValue >> 0x10) * 0x400) >> 0x10);
            sinIndex = (u16) (touchAngle + spread * side) >> 4 << 1;
            cosX = sinTable->mUnk_00[sinIndex + 1] << 5;
            work->mPicture->mX = touch->mX + cosX / 0x1000;
            sinY = sinTable->mUnk_00[sinIndex] << 5;
            work->mPicture->mY = touch->mY + sinY / 0x1000;
            piece = work->mPicture;
            piece->mAngle = piece->mAngle + (work->mSpinDirection << 9);
            spin = work->mPicture->mAngle;
            if (spin % 0x2000 == 0) {
                soundRandom = GetRandomState();
                soundRandom->mValue = soundRandom->mMultiplier * soundRandom->mValue + soundRandom->mIncrement;
                if ((u16) (((soundRandom->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    PlaySoundEffect(0x2a);
                }
                turnRandom = GetRandomState();
                turnRandom->mValue = turnRandom->mMultiplier * turnRandom->mValue + turnRandom->mIncrement;
                turn = (u16) (((turnRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
                work->mSpinDirection = turn;
            }
            work->mSauteWork->mIngredientStates[work->mIngredientIndex] = SAUTE_INGREDIENT_TOUCHED;
            if (work->mStateFrames % gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]] >
                2) {
                work->mStateFrames = work->mStateFrames - 2;
            }
        }
    }
    picture = work->mPicture;
    panDx = picture->mX - 0x80;
    panDy = picture->mY - work->mSauteWork->mPanPicture->mY;
    if (panDx * panDx + panDy * panDy > 0x900) {
        edgeIndex = FX_Atan2Idx(panDy, panDx) >> 4 << 1;
        edgeTable = data_0207c53c;
        edgeX = edgeTable->mUnk_00[edgeIndex + 1] * 0x30;
        work->mPicture->mX = edgeX / 0x1000 + 0x80;
        edgeY = edgeTable->mUnk_00[edgeIndex] * 0x30;
        work->mPicture->mY = work->mSauteWork->mPanPicture->mY + edgeY / 0x1000;
    }
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mAngle = work->mPicture->mAngle;
    if (work->mSauteWork->mIngredientStates[work->mIngredientIndex] != SAUTE_INGREDIENT_COOKING) {
        return;
    }
    work->mStateFrames = work->mSauteWork->mCookFrames[work->mIngredientIndex];
    SauteEmitPuff();
    cooked = work->mStateFrames;
    levelFrames = gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
    if (cooked > levelFrames << 2) {
        return;
    }
    if (cooked % levelFrames != 0) {
        return;
    }
    FreePictureAnim(work->mPicture);
    SetPictureCell(work->mPicture,
                   work->mIngredient * 5 + 8 +
                       work->mStateFrames /
                           gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]]);
}

void SautePieceRest(void) {
    struct SautePieceWork *work;
    s32 frames;

    work = GetCurrentTask();
    frames = work->mStateFrames + 1;
    work->mStateFrames = frames % 0x14;
    SauteEmitPuff();
}

void SauteEmitPuff(void) {
    struct SautePieceWork *work;
    s32 frames;
    u16 skip;
    s32 anim;
    s32 cookLevel;
    struct RandomState *random1;
    struct RandomState *random2;
    struct RandomState *random3;
    struct RandomState *random4;
    struct SautePuffWork *puff;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    skip = 0;
    anim = 0;
    if (frames % 0x14 != 0) {
        return;
    }
    cookLevel = frames / gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
    switch (cookLevel) {
        case 0:
            skip = 1;
            break;
        case 1:
            random1 = GetRandomState();
            random1->mValue = random1->mMultiplier * random1->mValue + random1->mIncrement;
            anim = 0;
            skip = ((random1->mValue >> 0x10) * 0x64) >> 0x10;
            break;
        case 2:
            random2 = GetRandomState();
            random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
            anim = 0;
            skip = ((random2->mValue >> 0x10) * 0x3c) >> 0x10;
            break;
        case 3:
            random3 = GetRandomState();
            random3->mValue = random3->mMultiplier * random3->mValue + random3->mIncrement;
            anim = 1;
            skip = ((random3->mValue >> 0x10) * 0x1e) >> 0x10;
            break;
        case 4:
            random4 = GetRandomState();
            random4->mValue = random4->mMultiplier * random4->mValue + random4->mIncrement;
            anim = 2;
            skip = ((random4->mValue >> 0x10) * 0x1e) >> 0x10;
            break;
    }
    if (skip != 0) {
        return;
    }
    puff = (struct SautePuffWork *) AddTask(SautePuffInit, 0x11);
    puff->mAnimIndex = anim;
    puff->mX = work->mPicture->mX;
    puff->mY = work->mPicture->mY;
}

void SautePuffInit(void) {
    struct SautePuffWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteAKsp00Files, 0, work->mAnimIndex, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xe;
    work->mUpdateCallback = SautePuffUpdate;
}

void SautePuffUpdate(void) {
    struct SautePuffWork *work;
    s32 frames;
    s32 alpha;

    work = GetCurrentTask();
    frames = work->mFadeFrames;
    if (frames < 0x1c) {
        work->mFadeFrames = frames + 1;
        alpha = work->mFadeFrames * 0x1f;
        work->mPicture->mAlpha = 0x1f - alpha / 0x1c;
    }
    if (IsPictureAnimFinished(work->mPicture) != 1) {
        return;
    }
    FreePictureAndClearPointer((&work->mPicture));
    work->mRemoveRequested = TRUE;
}

void SautePuffBurst(void) {
    struct SautePuffBurstWork *work;
    s32 step;
    s32 frames;
    s32 count;
    struct SautePuffWork *puff;
    struct RandomState *randomX;
    struct RandomState *randomY;

    work = GetCurrentTask();
    step = work->mStep;
    if (step == PUFF_BURST_STEP_DELAY) {
        frames = work->mStepFrames;
        if (frames < 0xe) {
            work->mStepFrames = frames + 1;
        } else {
            work->mStepFrames = 0;
            work->mStep = PUFF_BURST_STEP_START;
        }
        return;
    }
    if (step == PUFF_BURST_STEP_START) {
        PlaySoundEffect(0x29);
        work->mStep = PUFF_BURST_STEP_EMIT;
        return;
    }
    work->mStepFrames = work->mStepFrames + 1;
    if (work->mStepFrames < 0x3c) {
        count = 0;
        do {
            puff = (struct SautePuffWork *) AddTask(SautePuffInit, 0x11);
            puff->mAnimIndex = 0;
            randomX = GetRandomState();
            randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
            puff->mX = (u16) (((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
            randomY = GetRandomState();
            count++;
            randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
            puff->mY = (u16) (((randomY->mValue >> 0x10) * 0x60) >> 0x10) + 0x30;
        } while (count < 2);
        return;
    }
    work->mRemoveRequested = TRUE;
}

void CutInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *scene;
    s32 kind;

    task = GetCurrentTask();
    scene = GetCooking();
    gCutNextScene = NULL;
    scene->mUnk_1c = 1;
    if (scene->mCookMode == 4) {
        scene->mStage.mStageCount = 5;
        gCutKind = gCutStageKinds[scene->mStage.mStageIndex];
        gCutParams = &gCutStageParams[scene->mStage.mStageIndex];
    } else {
        kind = scene->mUnk_14;
        if (kind < 9) {
            gCutKind = kind;
        } else {
            gCutKind = 0;
        }
        gCutParams = &gCutKindParams[gCutKind];
    }
    CutLoadScreen();
    CutLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(CutStart, 0x10);
    task->mUpdateCallback = CutUpdate;
    task->mExitCallback = CutExit;
    SetDisplaysOn(1);
}
