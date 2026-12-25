#include "main/code_020654ec.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_020552c0.h"
#include "main/code_02062f34.h"
#include "main/code_02064878.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gSpringRollSp00Files;

void (*gPeelShrimpStateFuncs[6])(void) = {AdvancePeelShrimpWiggleOff, AdvancePeelShrimpPullPiece,
                                          AdvancePeelShrimpPullPiece, AdvancePeelShrimpPullPiece,
                                          AdvancePeelShrimpPullPiece, AdvancePeelShrimpPullRight};
u8 gPeelShrimpBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct PictureFiles gPeelShrimpFontFiles;

void AdvanceSpringRollFoldOver(void) {
    struct Unk02065e78Z *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x70, 0x88, 2, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x80) {
            return;
        }
        if (startX > 0x90) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x58) {
                SetPictureAnim(work->mWrapPicture, 6);
                PlaySoundEffect(0x21);
                work->mStep = 2;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollSlideOut(void) {
    struct Unk02065d74X *work;
    s32 slide;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStep == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mStep = 1;
        }
        return;
    }
    slide = work->mStateFrames * 0x98;
    work->mWrapPicture->mX = 0x88 - slide / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mStep = 0;
    FreePictureAnim(work->mWrapPicture);
    SetPictureCell(work->mWrapPicture, 0);
    work->mWrapPicture->mAlpha = 0;
    work->mWrapPicture->mX = 0x88;
    FreePictureAnim(work->mFillingPicture);
    SetPictureCell(work->mFillingPicture, 4);
    work->mFillingPicture->mAlpha = 0;
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < 5) {
        work->mState = 0;
    } else {
        work->mState = work->mState + 1;
    }
}

void NopSpringRollState(void) {
    GetCurrentTask();
}

void SpringRollTrailInit(void) {
    struct SpringRollTrailWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollSp00Files, 5, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xf;
    work->mUpdateCallback = AdvanceSpringRollTrail;
}

void AdvanceSpringRollTrail(void) {
    struct Unk02063b84Y *work;
    s32 fade;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    fade = work->mStateFrames << 4;
    work->mPicture->mAlpha = 0x10 - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void PeelShrimpInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPeelShrimpNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 0xa;
        gPeelShrimpVariant = 0;
    } else {
        gPeelShrimpVariant = cooking->mUnk_14;
    }
    PeelShrimpLoadScreen();
    PeelShrimpLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(PeelShrimpStart, 0x10);
    task->mUnk_00 = PeelShrimpUpdate;
    task->mUnk_14 = PeelShrimpExit;
    SetDisplaysOn(1);
}

void PeelShrimpUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelShrimpNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPeelShrimpNextScene = NULL;
    }
}

void PeelShrimpExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelShrimpRelease();
}

s32 PeelShrimpLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, (void *) ((s32) gPeelShrimpBgPaletteName));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PeelShrimpLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG040_sp10.NCBR", "data/yama/sp/MG040_sp10.NCER", "data/yama/sp/MG040_sp10.NANR",
          "data/yama/sp/MG040_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG040_sp00.NCBR", "data/yama/sp/MG040_sp00.NCER", "data/yama/sp/MG040_sp00.NANR",
          "data/yama/sp/MG040_sp00.NCLR"}},
    };

    names[0].mSource.mNcbrName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mCellsName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mCellAnimsName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mPaletteName[0x16] = gPeelShrimpVariant + 0x30;
    LoadPictureFiles(&names[0], &gPeelShrimpSp10Files);
    LoadPictureFiles(&names[1], &gPeelShrimpSp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelShrimpFontFiles);
}

void PeelShrimpRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPeelShrimpSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelShrimpStart(void) {
    struct Unk020654ecW *work;
    s32 roundCount;

    work = GetCurrentTask();
    PrintStepTitle(&gPeelShrimpFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x834);
    }
    roundCount = gPeelShrimpVariant == 0 ? 5 : 0xa;
    work->mRoundCount = roundCount;
    ShowPieceCounter(0x28, work->mRoundCount);
    PeelShrimpCreatePictures();
    work->mUpdateCallback = PeelShrimpWaitStart;
}

void PeelShrimpCreatePictures(void) {
    struct Unk02065864Z *work = GetCurrentTask();
    s16 i;
    s16 count;
    s16 priorities[7] = {0x1e, 0xa, 0x1a, 0x14, 0x1b, 0x19, 0x1a};

    FreePicturesWithFlags(0x1000);
    count = gPeelShrimpVariant == 0 ? 7 : 2;
    for (i = 0; i < count; i++) {
        work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpSp10Files, i, -1, 0x1082);
        work->mPictures[i]->mX = 0x80;
        work->mPictures[i]->mY = 0x60;
        work->mPictures[i]->mPriority = priorities[i];
    }
}

void PeelShrimpWaitStart(void) {
    struct Unk02065820Z *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mGuideTask = AddTask(PeelShrimpGuideInit, 0x15);
    work->mUpdateCallback = PeelShrimpPlay;
}

void AdvancePeelShrimpSlideIn(void) {
    struct Unk020656c4Y *work;
    s16 i;
    s16 count;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        PeelShrimpCreatePictures();
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        count = gPeelShrimpVariant == 0 ? 7 : 2;
        for (i = 0; i < count; i++) {
            work->mPictures[i]->mX =
                (((s16 *) data_0207c53c)[((work->mStateFrames << 0xe) / 0x1e >> 4) * 2 + 1] << 8) / 0x1000 + 0x80;
            work->mPictures[i]->mY =
                (-((s16 *) data_0207c53c)[((work->mStateFrames << 0xf) / 0x1e >> 4) * 2] << 6) / 0x1000 + 0x60;
        }
        return;
    }
    work->mGuideTask = AddTask(PeelShrimpGuideInit, 0x15);
    work->mStateFrames = 0;
    work->mUpdateCallback = PeelShrimpPlay;
}

void PeelShrimpPlay(void) {
    struct Unk0206565cZ *work;

    work = GetCurrentTask();
    gPeelShrimpStateFuncs[work->mState]();
    if (work->mState == 5) {
        work->mUpdateCallback = AdvancePeelShrimpSlideOut;
        return;
    }
    if (work->mStep >= 2) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelShrimpWaitEnd;
}

void AdvancePeelShrimpSlideOut(void) {
    struct Unk020654ecW *work;
    s32 frames;
    const struct Unk0207c53c *table;
    s32 offsetX;
    s32 waveFrames;
    s32 offsetY;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        table = data_0207c53c;
        offsetX = table->mUnk_00[((frames << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
        work->mFirstPicture->mX = offsetX / 0x1000 - 0x80;
        waveFrames = work->mStateFrames;
        offsetY = -*(s16 *) ((u8 *) table + ((waveFrames << 0xf) / 0x1e >> 4 << 2)) << 6;
        work->mFirstPicture->mY = offsetY / 0x1000 + 0x60;
        if (gPeelShrimpVariant != 0) {
            return;
        }
        work->mLastPicture->mX = work->mFirstPicture->mX;
        work->mLastPicture->mY = work->mFirstPicture->mY;
        return;
    }
    work->mStateFrames = 0;
    work->mGuideTask->mRemoveRequested = TRUE;
    IncrementPieceCounter();
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < work->mRoundCount || GetCooking()->mCookMode == 4) {
        work->mState = 0;
        work->mUpdateCallback = AdvancePeelShrimpSlideIn;
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelShrimpWaitEnd;
}
