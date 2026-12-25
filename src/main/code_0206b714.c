#include "fixed_arctangent.h"
#include "main/code_0206b714.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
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
#include "main/code_020517bc.h"
#include "main/code_0205b34c.h"
#include "main/code_0206aa8c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

#define ROLL_SUSHI_FOLD_IDLE 0
#define ROLL_SUSHI_FOLD_DRAGGING 1
#define ROLL_SUSHI_FOLD_FOLDING 2

#define ROLL_SUSHI_STATE_SEAWEED 0
#define ROLL_SUSHI_STATE_SLIDE_OUT 5

void (*gRollSushiNextScene)();

void (*gRollSushiPlayFuncs[7])() = {AdvanceRollSushiPickSeaweed,
                                    AdvanceRollSushiAddRice,
                                    AdvanceRollSushiPickFilling,
                                    AdvanceRollSushiFoldLeft,
                                    AdvanceRollSushiFoldRight,
                                    AdvanceRollSushiSlideOut,
                                    NopRollSushiDone};
struct PictureFiles gSushiRiceFontFiles[1];

void RollSushiWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = RollSushiPlay;
}

void RollSushiPlay(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    gRollSushiPlayFuncs[work->mState]();
    if (work->mState == ROLL_SUSHI_STATE_SLIDE_OUT) {
        return;
    }
    if (work->mFoldState == ROLL_SUSHI_FOLD_FOLDING) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mRollCount != 6) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RollSushiWaitEnd;
}

void RollSushiWaitEnd(void) {
    struct RollSushiWork *work;
    s32 rollCount;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        rollCount = work->mRollCount;
        if (rollCount == 6) {
            RecordStepResult(0);
        } else if (rollCount >= 4) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gRollSushiNextScene = AdvanceCooking;
        work->mRemoveRequested = 1;
    }
}

void AdvanceRollSushiPickSeaweed(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mWantedKind = ROLL_SUSHI_KIND_SEAWEED;
        work->mTapGuidePicture->mX = 0xc0;
        work->mTapGuidePicture->mY = 0x30;
        work->mTapGuidePicture->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (work->mPickedKind == ROLL_SUSHI_KIND_NONE) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAnim(work->mRollPictures[2]);
    FreePictureAnim(work->mRollPictures[3]);
    SetPictureCell(work->mRollPictures[2], 1);
    SetPictureCell(work->mRollPictures[3], 2);
    work->mRollPictures[2]->mAlpha = 0x1f;
    work->mRollPictures[3]->mAlpha = 0x1f;
    work->mStateFrames = 0;
    work->mPickedKind = ROLL_SUSHI_KIND_NONE;
    work->mWantedKind = work->mPickedKind;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiAddRice(void) {
    struct RollSushiWork *work;
    struct TouchPoint *pressed;
    struct Rect touchRect;
    struct Rect riceRect;

    work = GetCurrentTask();
    pressed = GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mTapGuidePicture->mX = 0x30;
        work->mTapGuidePicture->mY = 0x60;
        work->mStateFrames = 1;
    }
    if (pressed->mPressed != 1) {
        return;
    }
    touchRect.mLeft = touchRect.mRight = pressed->mX;
    touchRect.mTop = touchRect.mBottom = pressed->mY;
    riceRect.mLeft = -0x10;
    riceRect.mRight = 0x70;
    riceRect.mTop = 0x20;
    riceRect.mBottom = 0xa0;
    if (DoRectsOverlap(&touchRect, &riceRect) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mRollPictures[4]->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiPickFilling(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mWantedKind = ROLL_SUSHI_KIND_FIRST_FILLING;
        work->mTapGuidePicture->mX = 0xe0;
        work->mTapGuidePicture->mY = 0x90;
        work->mSecondTapGuidePicture->mX = 0xa0;
        work->mSecondTapGuidePicture->mY = 0x90;
        work->mSecondTapGuidePicture->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (work->mPickedKind == ROLL_SUSHI_KIND_NONE) {
        return;
    }
    PlaySoundEffect(0xb);
    if (work->mPickedKind == ROLL_SUSHI_KIND_FIRST_FILLING) {
        SetPictureCell(work->mRollPictures[5], 4);
    } else {
        SetPictureCell(work->mRollPictures[5], 1);
    }
    work->mRollPictures[5]->mAlpha = 0x1f;
    work->mSecondTapGuidePicture->mAlpha = 0;
    work->mTapGuidePicture->mAlpha = work->mSecondTapGuidePicture->mAlpha;
    work->mStateFrames = 0;
    work->mPickedKind = ROLL_SUSHI_KIND_NONE;
    work->mWantedKind = work->mPickedKind;
    work->mGuideTask->mState = 4;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiFoldLeft(void) {
    struct RollSushiWork *work;
    s32 foldState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 dragX;
    u32 dragY;

    work = GetCurrentTask();
    touch = GetTouch();
    foldState = work->mFoldState;
    if (foldState == ROLL_SUSHI_FOLD_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX > 0x50) {
            return;
        }
        if (startX < 0x40) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x30) {
            return;
        }
        if (startY > 0x60) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mFoldState = ROLL_SUSHI_FOLD_DRAGGING;
        work->mLastTouchX = touch->mX;
        return;
    }
    if (foldState == ROLL_SUSHI_FOLD_DRAGGING) {
        if (touch->mTouch != 1) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        dragX = touch->mX;
        if (dragX < work->mLastTouchX) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        dragY = touch->mY;
        if (dragY >= 0x30 && dragY <= 0x60) {
            if (dragX >= 0x78) {
                SetPictureAnim(work->mRollPictures[0], 0);
                SetPictureAnim(work->mRollPictures[2], 1);
                PlaySoundEffect(0x21);
                work->mRollPictures[0]->mAlpha = 0x1f;
                work->mFoldState = ROLL_SUSHI_FOLD_FOLDING;
            }
            work->mLastTouchX = touch->mX;
            return;
        }
        work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(work->mRollPictures[0]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
    work->mGuideTask->mState = 5;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiFoldRight(void) {
    struct RollSushiWork *work;
    s32 foldState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 dragX;
    u32 dragY;

    work = GetCurrentTask();
    touch = GetTouch();
    foldState = work->mFoldState;
    if (foldState == ROLL_SUSHI_FOLD_IDLE) {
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
        if (startY < 0x30) {
            return;
        }
        if (startY > 0x60) {
            return;
        }
        work->mGuideTask->mState = 1;
        work->mFoldState = ROLL_SUSHI_FOLD_DRAGGING;
        work->mLastTouchX = touch->mX;
        return;
    }
    if (foldState == ROLL_SUSHI_FOLD_DRAGGING) {
        if (touch->mTouch != 1) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        dragX = touch->mX;
        if (dragX > work->mLastTouchX) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        dragY = touch->mY;
        if (dragY >= 0x30 && dragY <= 0x60) {
            if (dragX <= 0x88) {
                SetPictureAnim(work->mRollPictures[1], 2);
                SetPictureAnim(work->mRollPictures[3], 3);
                PlaySoundEffect(0x21);
                work->mRollPictures[1]->mAlpha = 0x1f;
                work->mFoldState = ROLL_SUSHI_FOLD_FOLDING;
            }
            work->mLastTouchX = touch->mX;
            return;
        }
        work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(work->mRollPictures[1]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiSlideOut(void) {
    struct RollSushiWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    for (i = 0; i <= 5; i++) {
        work->mRollPictures[i]->mY = 0x48 - work->mStateFrames * 0x88 / 0x10;
    }
    work->mRollPictures[5]->mY -= 0x10;
    if (work->mStateFrames != 0x10) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    for (i = 0; i <= 5; i++) {
        work->mRollPictures[i]->mY = 0x48;
        work->mRollPictures[i]->mAlpha = 0;
    }
    work->mRollPictures[5]->mY -= 0x10;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount < 6) {
        work->mState = ROLL_SUSHI_STATE_SEAWEED;
    } else {
        work->mState = work->mState + 1;
    }
}

void NopRollSushiDone(void) {
    GetCurrentTask();
}

void RollSushiGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp00Files, 1, -1, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x48;
    work->mPicture->mAlpha = 0;
    work->mState = 2;
    work->mExitCallback = RollSushiGuideExit;
    work->mUpdateCallback = AdvanceRollSushiGuide;
}

void AdvanceRollSushiGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 phase;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state != 0) {
        if (state == 1) {
            work->mPicture->mAlpha = 0;
            work->mState = 2;
            return;
        }
        if (state == 3) {
            work->mBlinkFrames = 0;
            work->mState = 0;
            return;
        }
        if (state == 4) {
            SetPictureCell(work->mPicture, 1);
            work->mPicture->mX = 0x60;
            work->mPicture->mY = 0x48;
            work->mBlinkFrames = 0;
            work->mState = 0;
            return;
        }
        if (state != 5) {
            return;
        }
        SetPictureCell(work->mPicture, 2);
        work->mPicture->mX = 0xa0;
        work->mPicture->mY = 0x48;
        work->mBlinkFrames = 0;
        work->mState = 0;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    phase = work->mBlinkFrames << 0xf;
    alpha = FX_SinIdx(phase / 32) * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void RollSushiGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void SushiRiceInit(void) {
    struct Unk0202f834Z *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    gSushiRiceNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 5;
    }
    SushiRiceLoadScreen();
    SushiRiceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(SushiRiceStart, 0x10);
    work->mUpdateCallback = SushiRiceUpdate;
    work->mExitCallback = SushiRiceExit;
    SetDisplaysOn(1);
}

void SushiRiceUpdate(void) {
    struct Unk0202f834Z *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gSushiRiceNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gSushiRiceNextScene = NULL;
    }
}

void SushiRiceExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    SushiRiceRelease();
}

s32 SushiRiceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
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

void SushiRiceLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG065_sp00.NCBR", "data/yama/sp/MG065_sp00.NCER", 0, "data/yama/sp/MG065_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG065_sp01.NCBR", "data/yama/sp/MG065_sp01.NCER", "data/yama/sp/MG065_sp01.NANR",
          "data/yama/sp/MG065_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG065_sp10*.NCBR", "data/yama/sp/MG065_sp10.NCER", 0, "data/yama/sp/MG065_sp10.NCLR"}}};

    LoadPictureFiles(&names[0], &gSushiRiceSp00Files);
    LoadPictureFiles(&names[1], gSushiRiceSp01Files);
    LoadPictureFiles(&names[2], gSushiRiceSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, gSushiRiceFontFiles);
}

void SushiRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSushiRiceSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SushiRiceStart(void) {
    struct SushiRiceWork *work = GetCurrentTask();
    struct CookingState *cooking = GetCooking();
    s32 i;
    struct SushiRicePieceWork *piece;
    s16 clockSeconds[5] = {0x0032, 0x0028, 0x001e, 0x0014, 0x000f};

    PrintStepTitle(gSushiRiceFontFiles);
    AddTask(InitClock, 0x15);
    if (cooking->mCookMode == 4) {
        SetClockFrameCount((s16) (clockSeconds[cooking->mStage.mStageIndex] * 0x3c));
    } else {
        SetClockFrameCount(0xe10);
    }
    SushiRiceCreatePictures();
    for (i = 0; i < 0xc; i++) {
        piece = (struct SushiRicePieceWork *) AddTask(SushiRicePieceInit, 0x11);
        piece->mRiceWork = work;
        piece->mIndex = i;
    }
    work->mGuideTask = (struct SushiRiceGuideWork *) AddTask(SushiRiceGuideInit, 0x10);
    AddTask(StartMicTask, 0x15);
    work->mUpdateCallback = SushiRiceWaitStart;
}
