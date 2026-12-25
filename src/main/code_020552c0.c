#include "main/code_020552c0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct MashPotatoPosition gMashPotatoPiecePositions[16] = {
    {0x7f, 0x70}, {0x8b, 0x63}, {0x91, 0x78}, {0x7f, 0x85}, {0x6e, 0x7b}, {0x6b, 0x67}, {0x78, 0x59}, {0x9d, 0x68},
    {0x94, 0x54}, {0x9f, 0x89}, {0x66, 0x8f}, {0x5b, 0x73}, {0x60, 0x5c}, {0x8e, 0x8b}, {0x75, 0x90}, {0xa8, 0x78}};
s32 gGrateVariant;
void (*gGrateNextScene)();
struct PictureFiles gGrateSp00Files;

u8 gMashPotatoBgPaletteName[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct PictureFiles gMashPotatoSp00Files;
struct PictureFiles gMashPotatoFontFiles;
struct PictureFiles gMashPotatoKsp01Files;

void GrateWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiEx(0x80, 0x70, 0, 7, 0);
    *update = GratePlay;
}

void GratePlay(void) {
    struct GrateWork *work;

    work = GetCurrentTask();
    GrateDragFood();
    if (work->mGratedAmount < work->mGoalAmount && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = GrateWaitEnd;
}

// The food follows the touch sideways; the distance moved sets the amount grated.
void GrateDragFood(void) {
    struct GrateWork *work;
    struct CookingState *cooking;
    s32 grabOffset;
    struct TouchState *touch;
    s32 foodX;
    s32 maxX;
    struct Picture *food;
    s32 prevX;
    s32 moveX;
    s32 stage;
    s32 i;
    s32 amount;
    s32 distance;
    s32 goal;
    struct RandomState *random;
    struct GrateShavingWork *shaving;
    s32 rise;
    s32 gratedRise;
    s32 smallRise;

    work = GetCurrentTask();
    cooking = GetCooking();
    touch = GetTouch();
    grabOffset = work->mGrabOffsetX;
    if (grabOffset == 0) {
        if (IsPictureDown(work->mFoodPicture, 0) == 0) {
            return;
        }
        SetYajiStateEx(2, 0);
        work->mGrabOffsetX = touch->mX - work->mFoodPicture->mX;
        work->mSoundDirection = 0;
        return;
    }
    if (touch->mTouch == 1) {
        foodX = touch->mX - grabOffset;
        maxX = gGrateVariant == 1 ? 0x80 : 0x98;
        if (foodX < 0x40) {
            foodX = 0x40;
        } else if (foodX > maxX) {
            foodX = maxX;
        }
        food = work->mFoodPicture;
        prevX = food->mX;
        food->mX = foodX;
        moveX = foodX - prevX;
        if (work->mPileAmount != 0x200) {
            if (cooking->mCookMode == 4) {
                stage = cooking->mStage.mStageIndex;
                amount = (moveX < 0 ? -moveX : moveX) / (stage + 4);
                work->mPileAmount = amount * (stage + 1) + work->mPileAmount;
            } else {
                distance = moveX < 0 ? -moveX : moveX;
                amount = distance / 4;
                work->mPileAmount = work->mPileAmount + amount;
            }
            if (work->mPileAmount >= 0x200) {
                ShowYajiAnimEx(0x80, 0x90, 1, 1);
                work->mPileAmount = 0x200;
            }
        } else {
            amount = (moveX < 0 ? -moveX : moveX) / 0x10;
        }
        work->mGratedAmount = work->mGratedAmount + amount;
        goal = work->mGoalAmount;
        if (work->mGratedAmount > goal) {
            work->mGratedAmount = goal;
        }
        if (amount != 0) {
            if (moveX > 0 && work->mSoundDirection != 1) {
                PlaySoundEffect(0x4c);
                work->mSoundDirection = 1;
            } else if (moveX < 0 && work->mSoundDirection != 2) {
                PlaySoundEffect(0x4d);
                work->mSoundDirection = 2;
            }
        }
        for (i = 0; i < amount; i++) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) == 0) {
                shaving = (struct GrateShavingWork *) AddTask(GrateShavingInit, 0x10);
                shaving->mX = work->mFoodPicture->mX + 0x20;
                shaving->mX = shaving->mX + (moveX > 0 ? i * -4 : i * 4);
                shaving->mY = 0xa0;
            }
        }
        if (gGrateVariant == 1) {
            rise = work->mGratedAmount * 0x38 / work->mGoalAmount;
            work->mFoodPicture->mY = rise + 0x22;
            SetImagePictureRect(work->mFoodPicture, 0, 0, 0x40, (u16) (0x60 - rise));
            gratedRise = (work->mGratedAmount << 5) / work->mGoalAmount;
        } else {
            smallRise = (work->mGratedAmount << 5) / work->mGoalAmount;
            work->mFoodPicture->mY = smallRise + 0x52;
            SetImagePictureRect(work->mFoodPicture, 0x40, 0, 0x28, (u16) (0x30 - smallRise));
            gratedRise = (work->mGratedAmount << 4) / work->mGoalAmount;
        }
        work->mGratedAmountPicture->mY = 0xd8 - gratedRise;
        return;
    }
    SetYajiStateEx(-1, 0);
    work->mGrabOffsetX = 0;
}

void GrateWaitEnd(void) {
    struct GrateWork *work;
    struct CookingState *cooking;
    s32 goal;
    s32 grated;
    s32 scaledGoal;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mEndFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mGratedAmount >= work->mGoalAmount) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            goal = work->mGoalAmount;
            grated = work->mGratedAmount;
            if (grated == goal) {
                RecordStepResult(0);
            } else {
                scaledGoal = goal << 3;
                if (grated >= scaledGoal / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mEndFrames = work->mEndFrames + 1;
    if (GetStepStatus() == 3) {
        gGrateNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void GrateShavingInit(void) {
    struct GrateShavingWork *work;
    s32 imageBase;
    struct RandomState *random;

    work = GetCurrentTask();
    imageBase = gGrateVariant == 1 ? 0 : 3;
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    work->mPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gGrateSp00Files, 0, imageBase + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10), 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0x1c;
    work->mUpdateCallback = AdvanceGrateShaving;
}

void AdvanceGrateShaving(void) {
    struct GrateShavingWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void GratePileInit(void) {
    struct GratePileWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateSp00Files, gGrateVariant == 1 ? 3 : 0xc, -1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x58;
    work->mPicture->mPriority = 0x1c;
    work->mUpdateCallback = AdvanceGratePile;
}

void AdvanceGratePile(void) {
    struct GratePileWork *work;
    struct GrateWork *grate;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    work->mPicture->mY = (work->mGrate->mPileAmount << 3) / 0x200 + 0x58;
    grate = work->mGrate;
    if (grate->mPileAmount != 0x200) {
        return;
    }
    if (IsPicturePressed(grate->mBoxPicture, 0) == 0) {
        return;
    }
    SetYajiStateEx(4, 1);
    PlaySoundEffect(0x4e);
    SetPictureCell(work->mPicture, gGrateVariant == 1 ? 4 : 0xd);
    work->mUpdateCallback = AdvanceGratePileDrop;
    work->mGrate->mPileAmount = 0;
}

void AdvanceGratePileDrop(void) {
    struct GratePileWork *work;
    s32 frames;

    work = GetCurrentTask();
    work->mDropFrames = work->mDropFrames + 1;
    frames = work->mDropFrames;
    if (frames <= 0x10) {
        work->mPicture->mY = frames * 0x38 / 0x10 + 0x60;
        return;
    }
    work->mDropFrames = 0;
    work->mPicture->mY = 0x58;
    SetPictureCell(work->mPicture, gGrateVariant == 1 ? 3 : 0xc);
    work->mUpdateCallback = AdvanceGratePile;
}

void MashPotatoInit(void) {
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    gMashPotatoNextScene = NULL;
    MashPotatoLoadScreen();
    MashPotatoLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(MashPotatoStart, 0x10);
    task->mUpdateCallback = MashPotatoUpdate;
    task->mExitCallback = MashPotatoExit;
    SetDisplaysOn(1);
}

void MashPotatoUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gMashPotatoNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gMashPotatoNextScene = NULL;
    }
}

void MashPotatoExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    MashPotatoRelease();
}

s32 MashPotatoLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    LoadPaletteRange(0, 1, 5, 5, gMashPotatoBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void MashPotatoLoad(void) {
    struct PictureFileNames fileNames[2] = {
        {{0, 0, "data/yama/sp/MG007_sp00.NCBR", "data/yama/sp/MG007_sp00.NCER", 0, "data/yama/sp/MG007_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&fileNames[0], &gMashPotatoSp00Files);
    LoadPictureFiles(&fileNames[1], &gMashPotatoKsp01Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gMashPotatoFontFiles);
}

void MashPotatoRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gMashPotatoSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void MashPotatoStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gMashPotatoFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x4b0);
    MashPotatoCreatePictures();
    *update = MashPotatoWaitStart;
}

void MashPotatoCreatePictures(void) {
    struct MashPotatoWork *work;
    struct Picture *backPicture;
    s32 i;

    work = GetCurrentTask();
    backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoKsp01Files, 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 0x3f;
    for (i = 0; i < 0x10; i++) {
        work->mPieces[i] = (struct MashPotatoPieceWork *) AddTask(MashPotatoPieceInit, 0x10);
        work->mPieces[i]->mX = gMashPotatoPiecePositions[i].mX;
        work->mPieces[i]->mY = gMashPotatoPiecePositions[i].mY - 0x10;
        work->mPieces[i]->mPriority = i + 0xa;
    }
}

void MashPotatoPieceInit(void) {
    struct MashPotatoPieceWork *work;
    struct RandomState *random;

    work = GetCurrentTask();
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    work->mBaseCell = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) * 5;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoSp00Files, work->mBaseCell, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = work->mPriority;
    work->mMashedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoSp00Files, work->mBaseCell + 4, -1, 0);
    work->mMashedPicture->mX = work->mX;
    work->mMashedPicture->mY = work->mY;
    work->mMashedPicture->mPriority = 0x3e;
    work->mMashedPicture->mAlpha = 0;
    work->mUpdateCallback = NopMashPotatoPiece;
}
