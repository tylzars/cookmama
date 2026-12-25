#include "fixed_arctangent.h"
#include "main/code_02062f34.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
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
#include "main/code_02062284.h"
#include "main/code_0205b34c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gPeelPotatoSp00Files;
struct PictureFiles gPeelPotatoSp01Files;
s32 gFoldDumplingVariant;
struct PictureFiles gFoldDumplingSp01Files;
void (*gPeelPotatoStateFuncs[4])(void) = {AdvancePeelPotatoPlace, AdvancePeelPotatoPeel, AdvancePeelPotatoPeeled,
                                          AdvancePeelPotatoBurned};
void (*gPeelPotatoNextScene)();
struct PictureFiles gPeelPotatoKsp03Files;
struct PictureFiles gPeelPotatoSp10Files;
struct PictureFiles gPeelPotatoFontFiles;

void AdvanceFoldDumplingTrail(void) {
    struct Unk02063b84Y *work;
    s32 faded;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    faded = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - faded / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void AdvanceFoldDumplingDragUp(void) {
    struct Unk020639b0W *work;
    s32 step;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x68) {
            return;
        }
        if (startX > 0x98) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x90) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mStep = 1;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            work->mGuideTask->mState = 3;
            return;
        }
        touchY = touch->mY;
        if (touchY > work->mPrevTouchY) {
            work->mStep = 0;
            work->mGuideTask->mState = 3;
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x68 && touchX <= 0x98) {
            if (touchY <= 0x68) {
                PlaySoundEffect(0x21);
                work->mFillingPicture->mAlpha = 0;
                SetPictureCell(work->mWrapPicture, 2);
                work->mStep = 2;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = 0;
        work->mGuideTask->mState = 3;
        return;
    }
    i = 0;
    work->mStep = i;
    work->mGuideTask->mRemoveRequested = TRUE;
    if (gFoldDumplingVariant != 2) {
        work->mState = 5;
        do {
            work->mArcTasks[i] = AddTask(FoldDumplingArcInit, 0x10);
            work->mArcTasks[i]->mUnk_20 = (struct Unk0206c5e8W *) i;
            i++;
        } while (i < 8);
        return;
    }
    work->mState = 6;
}

void FoldDumplingArcInit(void) {
    struct FoldDumplingArcWork *work;
    s32 angleIndex;
    s32 value;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingSp01Files, 0, 1, 0);
    angleIndex = (u16) ((work->mIndex << 0x10) / 0x10 + 0x8800) >> 4 << 1;
    work->mPicture->mX = FX_SinCosTable_[angleIndex + 1] * 0x30 / 0x1000 + 0x80;
    value = 5;
    work->mPicture->mY = FX_SinCosTable_[angleIndex] * 0x30 / 0x1000 + 0x80;
    work->mPicture->mPriority = value;
    value = work->mIndex == 0 ? 0x1f : 0;
    work->mPicture->mAlpha = value;
    work->mExitCallback = FoldDumplingArcExit;
    work->mUpdateCallback = NopFoldDumplingArc;
}

void NopFoldDumplingArc(void) {
    GetCurrentTask();
}

void FoldDumplingArcExit(struct FoldDumplingArcWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void AdvanceFoldDumplingPressArc(void) {
    struct Unk020637b4X *work;
    struct FoldDumplingArcWork *arc;
    struct FoldDumplingArcWork *movedArc;
    u32 next;

    work = GetCurrentTask();
    if (IsPicturePressed(work->mArcTasks[work->mArcIndex]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAnim(work->mArcTasks[work->mArcIndex]->mPicture);
    arc = work->mArcTasks[work->mArcIndex];
    SetPictureCell(arc->mPicture, arc->mIndex + 0xa);
    work->mArcTasks[work->mArcIndex]->mPicture->mX = 0x80;
    work->mArcTasks[work->mArcIndex]->mPicture->mY = 0x80;
    movedArc = work->mArcTasks[work->mArcIndex];
    movedArc->mPicture->mPriority = 0x12 - movedArc->mIndex;
    work->mArcIndex = work->mArcIndex + 1;
    next = work->mArcIndex;
    if (next < 8) {
        work->mArcTasks[next]->mPicture->mAlpha = 0x1f;
    } else {
        work->mArcIndex = 0;
        work->mState = 6;
    }
}

void AdvanceFoldDumplingSlideOut(void) {
    struct Unk0206365cT *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStep == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mStep = 1;
        }
        return;
    }
    work->mWrapPicture->mX = 0x80 - work->mStateFrames * 0xc0 / 0x20;
    if (gFoldDumplingVariant != 2) {
        for (i = 0; i < 8; i++) {
            work->mArcTasks[i]->mPicture->mX -= 6;
        }
    }
    if (work->mStateFrames != 0x20) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mStep = 0;
    SetPictureCell(work->mWrapPicture, 0);
    work->mWrapPicture->mX = 0x80;
    work->mWrapPicture->mAlpha = 0;
    if (gFoldDumplingVariant != 2) {
        for (i = 0; i < 8; i++) {
            work->mArcTasks[i]->mPicture->mAlpha = 0;
            work->mArcTasks[i]->mRemoveRequested = TRUE;
        }
    }
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < 5 || GetCooking()->mCookMode == 4) {
        work->mState = 0;
        return;
    }
    work->mState = 7;
}

void NopFoldDumplingState(void) {
    GetCurrentTask();
}

void PeelPotatoInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPeelPotatoNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 5;
    }
    PeelPotatoLoadScreen();
    PeelPotatoLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(PeelPotatoStart, 0x10);
    task->mUnk_00 = PeelPotatoUpdate;
    task->mUnk_14 = PeelPotatoExit;
    SetDisplaysOn(1);
}

void PeelPotatoUpdate(void) {
    struct Unk02008cf8B *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelPotatoNextScene;
    if (nextScene != NULL) {
        task->mUnk_1c = nextScene;
        task->mUnk_00 = FadeOutToNextScene;
        gPeelPotatoNextScene = NULL;
    }
}

void PeelPotatoExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelPotatoRelease();
}

s32 PeelPotatoLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PeelPotatoLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp03.NCBR", "data/com/obj/MG_a_ksp03.NCER", NULL, "data/com/obj/MG_a_ksp03.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp00.NCBR", "data/yama/sp/MG036_sp00.NCER", NULL, "data/yama/sp/MG036_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp01.NCBR", "data/yama/sp/MG036_sp01.NCER", "data/yama/sp/MG036_sp01.NANR",
          "data/yama/sp/MG036_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp10.NCBR", "data/yama/sp/MG036_sp10.NCER", "data/yama/sp/MG036_sp10.NANR",
          "data/yama/sp/MG036_sp10.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gPeelPotatoKsp03Files);
    LoadPictureFiles(&names[1], &gPeelPotatoSp00Files);
    LoadPictureFiles(&names[2], &gPeelPotatoSp01Files);
    LoadPictureFiles(&names[3], &gPeelPotatoSp10Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelPotatoFontFiles);
}

void PeelPotatoRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPeelPotatoKsp03Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void PeelPotatoStart(void) {
    struct Unk0206335cY *task = GetCurrentTask();
    struct CookingState *cooking = GetCooking();
    s32 stageFrames[5] = {40, 30, 25, 20, 15};

    PrintStepTitle(&gPeelPotatoFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x4b0);
    if (cooking->mCookMode == 4) {
        gPeelPotatoStageFrameCount = stageFrames[cooking->mStage.mStageIndex];
    } else {
        gPeelPotatoStageFrameCount = 0x28;
    }
    ShowPieceCounter(0x24, 4);
    PeelPotatoCreatePictures();
    task->mUpdateCallback = PeelPotatoWaitStart;
}

void PeelPotatoCreatePictures(void) {
    struct PeelPotatoWork *work;
    struct Picture *picture;
    s32 i;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoKsp03Files, 0, -1, 0);
    picture->mX = 0xb8;
    picture->mY = 0x60;
    picture->mPriority = 0x32;
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp00Files, 3, -1, 0);
    work->mPictures[0]->mX = 0x40;
    work->mPictures[0]->mY = 0x60;
    work->mPictures[0]->mPriority = 0x2d;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp00Files, 2, -1, 0);
    work->mPictures[1]->mX = 0x40;
    work->mPictures[1]->mY = 0x60;
    work->mPictures[1]->mPriority = 0x2d;
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp10Files, 3, -1, 0);
    work->mPictures[2]->mX = 0x44;
    work->mPictures[2]->mY = 0x58;
    work->mPictures[2]->mPriority = 0x28;
    work->mPictures[2]->mAlpha = 0;
    for (i = 0; i < 4; i++) {
        work->mPictures[i + 3] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp10Files, i * 7 + 6, -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i + 3]->mX = 0x44;
        work->mPictures[i + 3]->mY = 0x58;
        work->mPictures[i + 3]->mPriority = 0x23;
        work->mPictures[i + 3]->mAlpha = 0;
        work->mPictures[i + 7] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoSp10Files, 0, -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i + 7]->mX = ((i & 1) != 0 ? 0x18 : -0x20) + 0xc0;
        work->mPictures[i + 7]->mY = i * 0x24 + 0x29;
        work->mPictures[i + 7]->mPriority = 0x23;
    }
}

void PeelPotatoWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0x88, 0x60, 0, 4);
    *updateCallback = PeelPotatoPlay;
}

void PeelPotatoPlay(void) {
    struct Unk02063010X *work;
    s32 i;
    s32 index;
    s32 state;

    work = GetCurrentTask();
    gPeelPotatoStateFuncs[work->mState]();
    for (i = 0; i < 4; i++) {
        index = i + 7;
        if (work->mPictures[index]->mAlpha != 0) {
            PeelPotatoAddPuffs(index);
        }
    }
    if (work->mPotatoPicture->mAlpha != 0) {
        PeelPotatoAddPuffs(2);
    }
    state = work->mState;
    if (state == PEEL_POTATO_STATE_PEELED) {
        return;
    }
    if (state == PEEL_POTATO_STATE_BURNED) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mPeeledCount + work->mBurnedCount != 4) {
        if (GetCooking()->mCookMode != 4) {
            return;
        }
        if (work->mBurnedCount == 0) {
            return;
        }
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelPotatoWaitEnd;
}

void PeelPotatoWaitEnd(void) {
    struct Unk02062f34Z *work;
    struct CookingState *cooking;
    s32 peeled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mPeeledCount == 4) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            peeled = work->mPeeledCount;
            if (peeled == 4) {
                RecordStepResult(0);
            } else if (peeled == 3) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gPeelPotatoNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}
