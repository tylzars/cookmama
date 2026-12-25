#include "fixed_arctangent.h"
#include "main/code_02072074.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0206e6a4.h"
#include "main/code_020717b0.h"

void (*gAddIngredientsNextScene)();
struct PictureFiles gAddIngredientsBKsp01Files;
struct PictureFiles gAddIngredientsFontFiles[1];

void AddIngredientsRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = &gAddIngredientsBKsp01Files;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 6);
}

void AddIngredientsStart(void) {
    struct AddIngredientsWork *work;
    struct CookingState *scene;
    s32 item;
    struct Task *task;
    u16 limit;
    s32 swap;
    struct RandomState *random;
    u16 pick;
    s32 held;
    s32 saved;

    work = GetCurrentTask();
    scene = GetCooking();
    PrintStepTitle(gAddIngredientsFontFiles);
    CreateCaption(gAddIngredientsBKsp00Files, gAddIngredientsMainFontFiles);
    AddIngredientsShowBowlName();
    AddIngredientsCreateBowl();
    for (item = 0; item < 8; item++) {
        if (gAddIngredientsRecipe->mOrder[item] == -1) {
            break;
        }
        task = AddTask(AddIngredientsItemInit, 0x10);
        task->mUnk_28 = item;
        task->mUnk_1c = (s32 *) work;
        work->mOrder[item] = item;
        gAddIngredientsCount = gAddIngredientsCount + 1;
    }
    for (swap = 0; swap < 0xa; swap++) {
        limit = gAddIngredientsCount - 1;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        if (limit == 0) {
            pick = random->mValue >> 0x10;
        } else {
            pick = ((random->mValue >> 0x10) * limit) >> 0x10;
        }
        held = work->mOrder[pick + 1];
        work->mOrder[pick + 1] = work->mOrder[0];
        work->mOrder[0] = held;
    }
    AddTask(InitClock, 0x15);
    if (scene->mCookMode == 4) {
        saved = scene->mStage.mStageIndex * 0x3c;
        SetClockFrameCount((s16) (gAddIngredientsCount * (0xb4 - saved / 4)));
    } else {
        SetClockFrameCount((s16) (gAddIngredientsCount * 0xb4));
    }
    work->mUpdateCallback = AddIngredientsWaitStart;
}

void AddIngredientsCreateBowl(void) {
    struct AddIngredientsWork *work;

    work = GetCurrentTask();
    if (gAddIngredientsRecipe->mFileNumber == 0xe) {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files, 0xa, -1, 0);
    } else {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsBKsp01Files, 0, -1, 0);
    }
    work->mBackPicture->mX = 0x80;
    work->mBackPicture->mY = 0x88;
    work->mBackPicture->mPriority = 0x29;
    work->mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files, 2, -1, 0);
    work->mFrontPicture->mX = 0x80;
    work->mFrontPicture->mY = 0x88;
    work->mFrontPicture->mPriority = 0x28;
}

void AddIngredientsWaitStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    AddTask(AddIngredientsPromptInit, 0x11)->mUnk_24 = (s32) handler;
    *handler = AddIngredientsPlay;
}

void AddIngredientsPlay(void) {
    struct AddIngredientsWork *work;

    work = GetCurrentTask();
    if (work->mPromptRequested != FALSE) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mAddedCount != gAddIngredientsCount && work->mMissCount < 3) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = AddIngredientsWaitEnd;
}

void AddIngredientsWaitEnd(void) {
    struct AddIngredientsWork *work;
    struct CookingState *scene;
    s32 added;
    s32 total;

    work = GetCurrentTask();
    scene = GetCooking();
    if (work->mStateFrames == 0) {
        if (scene->mCookMode == 4) {
            scene->mStage.mPoints = scene->mStage.mStageIndex;
            if (work->mAddedCount == gAddIngredientsCount) {
                if (scene->mStage.mStageIndex == scene->mStage.mStageCount - 1) {
                    scene->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                scene->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            added = work->mAddedCount;
            total = gAddIngredientsCount;
            if (added == total && work->mMissCount == 0) {
                RecordStepResult(0);
            } else if (added == total) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gAddIngredientsNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AddIngredientsItemInit(void) {
    struct AddIngredientsItemWork *work;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;
    s32 itemIndex;
    s32 itemX;
    s32 itemY;

    work = GetCurrentTask();
    if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind < INGREDIENT_KIND_SALT) {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsBKsp01Files, 1, -1, PICTURE_ROTATED);
        sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        cosX = -FX_SinCosTable_[sinIndex + 1] * 0x60;
        work->mPicture->mX = cosX / 0x1000 + 0x80;
        sinY = -FX_SinCosTable_[sinIndex] * 0x60;
        work->mPicture->mY = sinY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mOverlayPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files,
                          gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1, 0);
        work->mOverlayPicture->mX = work->mPicture->mX;
        work->mOverlayPicture->mY = work->mPicture->mY;
        work->mOverlayPicture->mPriority = 0xc;
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files,
                                       gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1,
                                       PICTURE_ROTATED);
        itemIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        itemX = -FX_SinCosTable_[itemIndex + 1] * 0x60;
        work->mPicture->mX = itemX / 0x1000 + 0x80;
        itemY = -FX_SinCosTable_[itemIndex] * 0x60;
        work->mPicture->mY = itemY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mOverlayPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files,
                          gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1, 0);
        work->mOverlayPicture->mAlpha = 0;
    }
    work->mUpdateCallback = AddIngredientsItemWait;
}

void AddIngredientsItemWait(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *handler = AddIngredientsItemDrag;
    }
}

void AddIngredientsItemDrag(void) {
    struct AddIngredientsItemWork *work;
    struct TouchState *touch;
    struct AddIngredientsWork *parent;
    s32 dragged;
    s32 index;
    struct Picture *moveX;
    struct Picture *moveY;
    struct Picture *overlayX;
    struct Picture *overlayY;
    struct Picture *picture;
    s32 offsetX;
    s32 offsetY;
    s32 kind;
    struct AddIngredientsWork *added;
    struct AddIngredientsWork *missed;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    parent = work->mAddIngredientsWork;
    if (parent->mPromptRequested != FALSE) {
        return;
    }
    if (work->mDropped == TRUE) {
        return;
    }
    dragged = parent->mDraggedHandle;
    if (dragged == 0) {
        if (IsPictureDown(work->mPicture, 0) == 0) {
            return;
        }
        work->mAddIngredientsWork->mDraggedHandle = work->mIndex + 1;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        PlaySoundEffect(0xb);
        return;
    }
    index = work->mIndex;
    if (dragged != index + 1) {
        return;
    }
    if (touch->mTouch == 1) {
        moveX = work->mPicture;
        moveX->mX = moveX->mX + (touch->mX - work->mPrevTouchX);
        moveY = work->mPicture;
        moveY->mY = moveY->mY + (touch->mY - work->mPrevTouchY);
        work->mPicture->mPriority = 0xb;
        overlayX = work->mOverlayPicture;
        overlayX->mX = overlayX->mX + (touch->mX - work->mPrevTouchX);
        overlayY = work->mOverlayPicture;
        overlayY->mY = overlayY->mY + (touch->mY - work->mPrevTouchY);
        work->mOverlayPicture->mPriority = 0xa;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        return;
    }
    picture = work->mPicture;
    offsetX = picture->mX - 0x80;
    offsetY = picture->mY - 0x88;
    if (offsetX * offsetX + offsetY * offsetY <= 0x1900) {
        if (index == parent->mOrder[parent->mAddedCount]) {
            kind = gAddIngredientsTable[gAddIngredientsRecipe->mOrder[index]].mKind;
            if (kind < INGREDIENT_KIND_SALT) {
                if (kind == INGREDIENT_KIND_LIQUID) {
                    PlaySoundEffect(0x32);
                }
                work->mUpdateCallback = AddIngredientsItemPour;
            } else {
                PlaySoundEffect(0x33);
                work->mUpdateCallback = AddIngredientsItemAnimate;
            }
            added = work->mAddIngredientsWork;
            added->mAddedCount = added->mAddedCount + 1;
            work->mAddIngredientsWork->mPromptRequested = TRUE;
            PlaySoundEffect(8);
            ShowCaption((u8 *) gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mNames[GetLanguage()]);
        } else {
            work->mUpdateCallback = AddIngredientsItemRefuse;
            AddIngredientsShowMiss();
            missed = work->mAddIngredientsWork;
            missed->mMissCount = missed->mMissCount + 1;
        }
        work->mDropped = TRUE;
        work->mAddIngredientsWork->mDraggedHandle = 0;
        return;
    }
    work->mUpdateCallback = AddIngredientsItemReturn;
    work->mDropped = TRUE;
    work->mAddIngredientsWork->mDraggedHandle = 0;
}

void AddIngredientsShowMiss(void) {
    struct AddIngredientsItemWork *work;
    struct Picture *mark;

    work = GetCurrentTask();
    mark = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0, 2, 0);
    mark->mX = work->mAddIngredientsWork->mMissCount * 0x28 + 0x20;
    mark->mY = 0xc0;
    PlaySoundEffect(0xa);
}

void AddIngredientsItemPour(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    s32 homeIndex;
    s32 homeX;
    s32 homeY;
    struct Picture *picture;
    s32 tilt;
    s32 sinIndex;
    s32 sinX;
    s32 cosY;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        picture = work->mPicture;
        tilt = picture->mX < 0x80 ? 0x6000 : 0xa000;
        picture->mAngle = tilt;
        sinIndex = 0x10000 / gAddIngredientsCount * work->mIndex >> 4 << 1;
        sinX = FX_SinCosTable_[sinIndex] << 4;
        work->mOverlayPicture->mX = sinX / 0x1000 + 0x80;
        cosY = -FX_SinCosTable_[sinIndex + 1] << 4;
        work->mOverlayPicture->mY = cosY / 0x1000 + 0x90;
        work->mOverlayPicture->mPriority = gAddIngredientsCount - work->mAddIngredientsWork->mAddedCount + 0x14;
    } else if (frames == 0x14) {
        homeIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        homeX = -FX_SinCosTable_[homeIndex + 1] * 0x60;
        work->mPicture->mX = homeX / 0x1000 + 0x80;
        homeY = -FX_SinCosTable_[homeIndex] * 0x60;
        work->mPicture->mY = homeY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mPicture->mAngle = 0;
    } else if (frames > 0x14) {
        if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind == INGREDIENT_KIND_LIQUID) {
            work->mStateFrames = 0;
            work->mUpdateCallback = AddIngredientsItemFadeOut;
        }
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
}
