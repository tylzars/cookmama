#include "main/code_0205d8ec.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205b34c.h"
#include "main/code_0205cc84.h"
#include "main/code_0205e5cc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gStuffCabbageSp00Files;

void (*gStuffCabbageStateFuncs[10])() = {AdvanceStuffCabbagePlaceLeaf, AdvanceStuffCabbageAddStuffing,
                                         AdvanceStuffCabbageDragLeft,  AdvanceStuffCabbageDragDown,
                                         AdvanceStuffCabbageRollUp,    AdvanceStuffCabbageRollLeft,
                                         AdvanceStuffCabbageRollRight, AdvanceStuffCabbageRollDown,
                                         AdvanceStuffCabbageSlideOut,  NopStuffCabbageState};
void (*gStuffCabbageNextScene)();
struct PictureFiles gStuffCabbageSp10Files;
struct PictureFiles gStuffCabbageKsp02Files;
struct PictureFiles gStuffCabbageFontFiles;

void AdvancePeelSlideIn(void) {
    struct Unk0205e4d8Y *work;
    s32 frames;
    const struct Unk0207c53c *sinTable;
    s32 scaledX;
    s32 yFrames;
    s32 scaledY;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        SetPictureCell(work->mFoodPicture, 0);
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames > 0x1e) {
        work->mStateFrames = 0;
        work->mUpdateCallback = PeelPlay;
        return;
    }
    sinTable = data_0207c53c;
    scaledX = sinTable->mUnk_00[((frames << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
    work->mFoodPicture->mX = scaledX / 0x1000 + 0x80;
    yFrames = work->mStateFrames;
    scaledY = -sinTable[(yFrames << 0xf) / 0x1e >> 4].mUnk_00[0] << 6;
    work->mFoodPicture->mY = scaledY / 0x1000 + 0x60;
}

void PeelWaitEnd(void) {
    struct Unk0205e4d8Y *work;
    struct CookingState *cooking;
    s32 target;
    s32 peeled;
    s32 scaled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mPeeledCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            target = work->mFoodCount;
            peeled = work->mPeeledCount;
            if (peeled == target) {
                RecordStepResult(0);
            } else {
                scaled = target << 3;
                if (peeled >= scaled / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gPeelNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void StuffCabbageInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gStuffCabbageNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 8;
    }
    StuffCabbageLoadScreen();
    StuffCabbageLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(StuffCabbageStart, 0x10);
    task->mUpdateCallback = StuffCabbageUpdate;
    task->mExitCallback = StuffCabbageExit;
    SetDisplaysOn(1);
}

void StuffCabbageUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gStuffCabbageNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gStuffCabbageNextScene = NULL;
    }
}

void StuffCabbageExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    StuffCabbageRelease();
}

s32 StuffCabbageLoadScreen(void) {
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

void StuffCabbageLoad(void) {
    struct PictureFileNames names[3] = {
        {{0,
          0,
          "data/yama/sp/MG025_sp10.NCBR",
          "data/yama/sp/MG025_sp10.NCER",
          "data/yama/sp/MG025_sp10.NANR",
          "data/yama/sp/MG025_sp10.NCLR",
          {0},
          97280}},
        {{0, 0, "data/yama/sp/MG025_sp00.NCBR", "data/yama/sp/MG025_sp00.NCER", "data/yama/sp/MG025_sp00.NANR",
          "data/yama/sp/MG025_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", NULL, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gStuffCabbageSp10Files);
    LoadPictureFiles(&names[1], &gStuffCabbageSp00Files);
    LoadPictureFiles(&names[2], &gStuffCabbageKsp02Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gStuffCabbageFontFiles);
}

void StuffCabbageRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gStuffCabbageSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void StuffCabbageStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gStuffCabbageFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x834);
    }
    ShowPieceCounter(0x19, 5);
    StuffCabbageCreatePictures();
    *updateCallback = StuffCabbageWaitStart;
}

void StuffCabbageCreatePictures(void) {
    struct StuffCabbageWork *work;
    struct Picture *picture;
    s32 i;
    s32 pictureX;
    s32 noAnim;
    struct Picture *basePicture;
    s32 leafIndex;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp10Files, 1, -1, 0);
    i = 0;
    pictureX = 0x40;
    picture->mX = pictureX;
    picture->mY = 0x30;
    picture->mPriority = 0x14;
    noAnim = -1;
    do {
        basePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageKsp02Files, 2, noAnim, 0);
        basePicture->mX = pictureX;
        basePicture->mY = 0x30;
        i++;
        basePicture->mPriority = 0x1e;
        pictureX += 0x80;
    } while (i < 2);
    work->mLeafPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp10Files, 0, -1, 0);
    work->mLeafPicture->mX = 0x88;
    work->mLeafPicture->mY = 0x88;
    work->mLeafPicture->mPriority = 0xc;
    work->mLeafPicture->mAlpha = 0;
    work->mStuffingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp10Files, 4, -1, 0);
    work->mStuffingPicture->mX = 0x88;
    work->mStuffingPicture->mY = 0x88;
    work->mStuffingPicture->mPriority = 0xa;
    work->mStuffingPicture->mAlpha = 0;
    work->mHintPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp00Files, 0, 0, 0);
    work->mHintPicture->mPriority = 2;
    leafIndex = 0;
    work->mHintPicture->mAlpha = leafIndex;
    do {
        work->mLeafTasks[leafIndex] = (struct StuffCabbageLeafWork *) AddTask(StuffCabbageLeafInit, 0x10);
        work->mLeafTasks[leafIndex]->mIndex = leafIndex;
        leafIndex++;
    } while (leafIndex < 5);
}

void StuffCabbageLeafInit(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp10Files, 0, -1, 0);
    work->mPicture->mX = (work->mIndex << 1) + 0xc0;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x14;
    work->mUpdateCallback = AdvanceStuffCabbageLeaf;
}

void AdvanceStuffCabbageLeaf(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void StuffCabbageWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = StuffCabbagePlay;
}

void StuffCabbagePlay(void) {
    struct StuffCabbageWork *work;
    BOOL isOver;

    work = GetCurrentTask();
    isOver = FALSE;
    gStuffCabbageStateFuncs[work->mState]();
    if (work->mState == 8) {
        return;
    }
    if (work->mDragState == STUFF_CABBAGE_DRAG_DONE) {
        return;
    }
    if (GetClockState() == CLOCK_TIME_UP) {
        isOver = TRUE;
    }
    if (GetCooking()->mCookMode != 4 && work->mRollCount == 5) {
        isOver = TRUE;
    }
    if (isOver != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = StuffCabbageWaitEnd;
}

void StuffCabbageWaitEnd(void) {
    struct StuffCabbageWork *work;
    struct CookingState *cooking;
    s32 rolls;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mRollCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            rolls = work->mRollCount;
            if (rolls == 5) {
                RecordStepResult(0);
            } else if (rolls >= 4) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gStuffCabbageNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceStuffCabbagePlaceLeaf(void) {
    struct StuffCabbageWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mHintPicture->mX = 0xc0;
        work->mHintPicture->mY = 0x30;
        work->mHintPicture->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mLeafTasks[0]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    if (GetCooking()->mCookMode != 4) {
        work->mLeafTasks[work->mRollCount]->mHideRequested = TRUE;
    }
    work->mLeafPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageAddStuffing(void) {
    struct StuffCabbageWork *work;
    struct TouchPoint *touch;
    struct Rect touchRect;
    struct Rect stuffingRect;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mHintPicture->mX = 0x40;
        work->mHintPicture->mY = 0x30;
        work->mStateFrames = 1;
    }
    if (touch->mPressed != 1) {
        return;
    }
    touchRect.mRight = touch->mX;
    touchRect.mLeft = touchRect.mRight;
    touchRect.mBottom = touch->mY;
    touchRect.mTop = touchRect.mBottom;
    stuffingRect.mLeft = 0x18;
    stuffingRect.mRight = 0x68;
    stuffingRect.mTop = 8;
    stuffingRect.mBottom = 0x58;
    if (DoRectsOverlap(&touchRect, &stuffingRect) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mHintPicture->mAlpha = 0;
    work->mStuffingPicture->mAlpha = 0x1f;
    work->mGuideTask = (struct GuideWork *) AddTask(StuffCabbageGuideInit, 0x10);
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageDragLeft(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0xb0) {
            return;
        }
        if (startX > 0xc0) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x88) {
                SetPictureAnim(work->mLeafPicture, 0);
                SetPictureAnim(work->mStuffingPicture, 1);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = 5;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageDragDown(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x70) {
            return;
        }
        if (startX > 0xa0) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x60) {
            return;
        }
        if (startY < 0x50) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        touchY = touch->mY;
        if (touchY < work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x70 && touchX <= 0xa0) {
            if (touchY >= 0x88) {
                SetPictureAnim(work->mLeafPicture, 2);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = 6;
    work->mState = work->mState + 1;
}
