#include "main/code_02070850.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02060ab8.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"

s32 gSauteRecipeIndex = 1;
void (*gSauteNextScene)();
struct PictureFiles gSauteAKsp00Files;
struct PictureFiles gSauteSp10Files;
struct PictureFiles gSauteUp10Files;
struct PictureFiles gSauteFontFiles;
struct PictureFiles gSauteBKsp00Files;
struct PictureFiles gSauteMainFontFiles;

char *gSauteSeasoningNames[1][24][4] = {
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Salt & Pepper", "Wine", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Salt"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "Salt & Pepper", "Wine"},
        {"", "", "Salt & Pepper", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
    },
};

s32 gSauteSeasoningCount;
s32 gSauteIngredientCount;

void SauteRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = &gSauteAKsp00Files;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 6);
}

void SauteStart(void) {
    void (**handler)();
    s32 index;
    struct SauteRecipe *recipe;
    s32 ingredient;
    s32 piece;
    struct Unk020713c0Y *pieceWork;
    s32 owner;

    handler = GetCurrentTask();
    PrintStepTitle(&gSauteFontFiles);
    CreateCaption(&gSauteBKsp00Files, &gSauteMainFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    index = 0;
    recipe = gSauteRecipe;
    gSauteIngredientCount = index;
    gSauteSeasoningCount = index;
    do {
        ingredient = recipe->mIngredients[index];
        if (ingredient != -1) {
            index++;
            if (ingredient >= 8) {
                gSauteSeasoningCount = gSauteSeasoningCount + 1;
            } else {
                gSauteIngredientCount = gSauteIngredientCount + 1;
            }
        } else {
            break;
        }
    } while (index < 4);
    SauteCreatePictures();
    piece = 0;
    do {
        if (gSauteIngredientCount == 0) {
            break;
        }
        pieceWork = (struct Unk020713c0Y *) AddTask(SautePieceInit, 0x11);
        pieceWork->mSauteWork = handler;
        pieceWork->mPieceIndex = piece;
        owner = piece % gSauteIngredientCount;
        piece++;
        pieceWork->mIngredientIndex = owner;
    } while (piece < 0x1e);
    *handler = SauteWaitStart;
}

void SauteCreatePictures(void) {
    struct Unk02060ab8Y *work;
    s32 count;
    s32 index;
    s32 free;
    s32 x;
    struct Picture *icon;

    work = GetCurrentTask();
    work->mPanPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteAKsp00Files, 2, -1, 0);
    work->mPanPicture->mX = 0x80;
    work->mPanPicture->mY = 0x58;
    work->mPanPicture->mPriority = 0x3f;
    work->mFinishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteAKsp00Files, 3, -1, 0);
    work->mFinishPicture->mX = 0x28;
    work->mFinishPicture->mY = 0xa8;
    work->mFinishPicture->mPriority = 0xa;
    count = gSauteIngredientCount;
    index = 0;
    free = 0x20 - count * 6;
    x = free / 2 + 3 << 3;
    if (count <= 0) {
        return;
    }
    do {
        icon = CreatePicture(PICTURE_KIND_SUB, &gSauteUp10Files, gSauteRecipe->mIngredients[index], -1, 0);
        icon->mX = x;
        icon->mY = 0xa8;
        icon->mPriority = 1;
        index++;
        x += 0x30;
    } while (index < gSauteIngredientCount);
}

void SauteWaitStart(void) {
    void (**handler)();
    s32 piece;
    s32 y;
    s32 seasoning;
    s32 slot;
    s32 anim;

    handler = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    piece = 0;
    if (gSauteIngredientCount > 0) {
        y = 0x20;
        do {
            ShowButton(piece, &gSauteSp10Files, 0xe0, y, gSauteRecipe->mIngredients[piece]);
            piece++;
            y += 0x20;
        } while (piece < gSauteIngredientCount);
    }
    for (seasoning = 0; seasoning < gSauteSeasoningCount; seasoning++) {
        slot = seasoning + gSauteIngredientCount;
        anim = gSauteRecipe->mIngredients[slot] != 0x1f ? 6 : 7;
        ShowDisabledButton(slot, &gSauteSp10Files, 0xe0, (slot << 5) + 0x20, anim);
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x35);
    *handler = SautePlay;
}

void SautePlay(void) {
    struct SauteWork *work;
    struct TouchState *touch;
    s32 finished;
    s32 button;
    s32 seasonings;
    s32 seasoning;
    s32 anim;
    struct Picture *picture;
    struct Task *burst;
    s32 isSecond;
    s32 offsetY;
    s32 offsetX;
    s32 moveY;
    s32 moveX;
    s32 moved;
    s32 added;
    struct RandomState *random;
    s32 speed;
    s32 shake;
    s32 state;
    s32 frames;
    s32 levelFrames;
    s32 cookLevel;
    s32 index;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = 0;
    button = GetAndClosePressedButton();
    if (button >= 0) {
        if (button < gSauteIngredientCount) {
            work->mIngredientStates[button] = SAUTE_INGREDIENT_COOKING;
            work->mLastAddedHandle = button + 1;
            work->mAddStep = 1;
            work->mAddedCount = work->mAddedCount + 1;
            seasonings = gSauteSeasoningCount;
            if (seasonings != 0 && work->mAddedCount == gSauteIngredientCount) {
                seasoning = 0;
                if (seasonings > 0) {
                    do {
                        EnableButton(seasoning + gSauteIngredientCount);
                        seasoning++;
                    } while (seasoning < gSauteSeasoningCount);
                }
            }
        } else {
            work->mAddedCount = work->mAddedCount + 1;
            anim = gSauteRecipe->mIngredients[button] == 0x1f ? 0x1f : 0x1e;
            picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteSp10Files, 0, anim, PICTURE_FREE_AT_END);
            picture->mX = 0x80;
            picture->mY = 0x60;
            picture->mPriority = 0xa;
            if (gSauteRecipe->mIngredients[button] != 0x1f) {
                burst = AddTask(SautePuffBurst, 0x11);
                isSecond = gSauteRecipe->mIngredients[button] == 0x20;
                burst->mUnk_24 = isSecond;
            } else {
                PlaySoundEffect(0x33);
            }
            ShowCaptionAt((u8 *) gSauteSeasoningNames[GetLanguage()][gSauteRecipeIndex][button], 0x18);
        }
    }
    if (touch->mTouch == 1) {
        if (work->mTouching == FALSE) {
            work->mTouching = TRUE;
            offsetX = touch->mX - 0x80;
            offsetY = touch->mY - work->mPanPicture->mY;
            if (offsetX * offsetX + offsetY * offsetY < 0x1000) {
                PlaySoundEffect(0x48);
            }
        } else {
            moveX = work->mPrevTouchX - touch->mX;
            moveY = work->mPrevTouchY - touch->mY;
            moved = (moveX * moveX + moveY * moveY) * 0x64;
            work->mTouchSpeedSquared = moved / 0x40;
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
    } else {
        work->mTouching = FALSE;
    }
    if (gSauteRecipe->mPanKind == 0 && ((added = work->mAddedCount) > 1 || (added == 1 && work->mAddStep == 0))) {
        if (work->mBobAngle == 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            speed = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) == 0 ? 0x800 : 0x1000;
            work->mBobAnglePerFrame = speed;
        }
        work->mBobAngle = work->mBobAngle + work->mBobAnglePerFrame;
        work->mPanMoveY = work->mPanPicture->mY;
        shake = ((struct Unk02070d0cS *) data_0207c53c)[work->mBobAngle >> 4].mUnk_00 << 3;
        work->mPanPicture->mY = shake / 0x1000 + 0x58;
        work->mPanMoveY = work->mPanPicture->mY - work->mPanMoveY;
    }
    for (index = 0; index < gSauteIngredientCount; index++) {
        state = work->mIngredientStates[index];
        if (state != 0) {
            if (state == SAUTE_INGREDIENT_COOKING) {
                work->mCookFrames[index] = work->mCookFrames[index] + 1;
                frames = work->mCookFrames[index];
                levelFrames = gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[index]];
                if (frames > levelFrames << 2) {
                    if (frames >= (levelFrames << 2) + 0x14) {
                        work->mCookFrames[index] = levelFrames << 2;
                    }
                } else if (frames % levelFrames == 0 && (cookLevel = frames / levelFrames) >= 2) {
                    SauteShowCookMark(index, cookLevel - 2);
                }
            } else {
                work->mIngredientStates[index] = SAUTE_INGREDIENT_COOKING;
            }
        }
    }
    if (IsPicturePressed(work->mFinishPicture, 0) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(work->mFinishPicture, 4);
        finished = 1;
    }
    if (GetClockState() != CLOCK_TIME_UP && finished != 1) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SauteWaitEnd;
}

void SauteWaitEnd(void) {
    struct SauteWork *work;
    s32 done;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        if (work->mAddedCount == gSauteIngredientCount + gSauteSeasoningCount) {
            done = work->mDoneCount;
            if (done == 0x1e) {
                RecordStepResult(0);
            } else if (done + work->mOverdoneCount == 0x1e) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        } else {
            RecordStepResult(2);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gSauteNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void SauteShowCookMark(s32 index, s32 cookLevel) {
    struct Unk02070b6cY *work;
    s32 column;

    work = GetCurrentTask();
    FreePictureAndClearPointer(&work->mPictures[index + 2]);
    if (cookLevel == 0) {
        cookLevel = 6;
        PlaySoundEffect(9);
    } else if (cookLevel == 1) {
        cookLevel = 7;
        PlaySoundEffect(8);
    } else {
        cookLevel = 8;
        PlaySoundEffect(0xa);
    }
    column = 0x20 - gSauteIngredientCount * 6;
    column = column / 2 + 3;
    work->mPictures[index + 2] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0, cookLevel, 0);
    work->mPictures[index + 2]->mX = index * 0x30 + (column << 3) - 8;
    work->mPictures[index + 2]->mY = 0xc0;
    work->mPictures[index + 2]->mPriority = 0;
}

void SautePieceInit(void) {
    struct SautePieceWork *work;
    s32 ingredient;
    struct RandomState *pickRandom;
    s32 variant;
    struct RandomState *radiusRandom;
    u16 radius;
    struct RandomState *bigRandom;
    struct RandomState *angleRandom;
    s32 angle;
    s32 cosX;
    s32 sinY;
    struct RandomState *frameRandom;
    struct RandomState *spinRandom;
    s32 spin;

    work = GetCurrentTask();
    if (gSauteIngredientCount + gSauteSeasoningCount == 1) {
        pickRandom = GetRandomState();
        pickRandom->mValue = pickRandom->mMultiplier * pickRandom->mValue + pickRandom->mIncrement;
        ingredient = gSauteRecipe->mIngredients[work->mIngredientIndex] +
                     (u16) ((u32) ((pickRandom->mValue >> 0x10) * 3) >> 0x10);
    } else {
        ingredient = gSauteRecipe->mIngredients[work->mIngredientIndex];
    }
    work->mIngredient = ingredient;
    variant = gSauteRecipe->mVariant;
    if (variant == 0xa || (variant == 0x13 && work->mIngredientIndex == 0)) {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteSp10Files, 0x21, -1, 3);
        bigRandom = GetRandomState();
        bigRandom->mValue = bigRandom->mMultiplier * bigRandom->mValue + bigRandom->mIncrement;
        radius = (u16) ((u32) ((bigRandom->mValue >> 0x10) * 0x10) >> 0x10);
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteSp10Files, work->mIngredient * 5 + 8, -1, 3);
        radiusRandom = GetRandomState();
        radiusRandom->mValue = radiusRandom->mMultiplier * radiusRandom->mValue + radiusRandom->mIncrement;
        radius = (u32) ((radiusRandom->mValue >> 0x10) * 0x30) >> 0x10;
    }
    angleRandom = GetRandomState();
    angleRandom->mValue = angleRandom->mMultiplier * angleRandom->mValue + angleRandom->mIncrement;
    angle = (u16) ((u32) ((angleRandom->mValue >> 0x10) * 0xffff) >> 0x10) >> 4 << 1;
    cosX = radius * ((s16 *) data_0207c53c)[angle + 1];
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = radius * ((s16 *) data_0207c53c)[angle];
    work->mPicture->mY = sinY / 0x1000 + 0x58;
    work->mPicture->mPriority = 0xf;
    frameRandom = GetRandomState();
    frameRandom->mValue = frameRandom->mMultiplier * frameRandom->mValue + frameRandom->mIncrement;
    work->mPicture->mAngle = (u16) ((u32) ((frameRandom->mValue >> 0x10) * 8) >> 0x10) * 0x2000;
    work->mPicture->mAlpha = 0;
    work->mShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteSp10Files, 0, work->mIngredient * 6 + 5, PICTURE_ROTATED);
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mPriority = 0x3e;
    work->mShadowPicture->mAngle = work->mPicture->mAngle;
    work->mShadowPicture->mAlpha = 0;
    spinRandom = GetRandomState();
    spinRandom->mValue = spinRandom->mMultiplier * spinRandom->mValue + spinRandom->mIncrement;
    spin = (u16) ((u32) ((spinRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
    work->mSpinDirection = spin;
    work->mUpdateCallback = SautePieceAppear;
}
