#include "fixed_arctangent.h"
#include "main/code_0205cc84.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0205b34c.h"
#include "main/code_0205bfd4.h"
#include "main/code_0205d8ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 gCutSquidBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct PictureFiles gCutSquidFontFiles;

void AdvanceStuffCabbageRollUp(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 y;
    u32 x;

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
        if (startY < 0xb0) {
            return;
        }
        if (startY > 0xc0) {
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
        y = touch->mY;
        if (y > work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        x = touch->mX;
        if (x >= 0x70 && x <= 0xa0) {
            if (y <= 0x88) {
                SetPictureAnim(work->mLeafPicture, 3);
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
    work->mGuideTask->mState = 7;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollLeft(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 x;
    u32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x90) {
            return;
        }
        if (startX > 0xa0) {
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
        x = touch->mX;
        if (x > work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        y = touch->mY;
        if (y >= 0x70 && y <= 0xa0) {
            if (x <= 0x68) {
                SetPictureAnim(work->mLeafPicture, 4);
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
    work->mGuideTask->mState = 8;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollRight(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 x;
    u32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX > 0x60) {
            return;
        }
        if (startX < 0x50) {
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
        x = touch->mX;
        if (x < work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        y = touch->mY;
        if (y >= 0x70 && y <= 0xa0) {
            if (x >= 0x88) {
                SetPictureAnim(work->mLeafPicture, 5);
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
    work->mGuideTask->mState = 9;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollDown(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 y;
    u32 x;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x66) {
            return;
        }
        if (startX > 0x96) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x78) {
            return;
        }
        if (startY < 0x68) {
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
        y = touch->mY;
        if (y < work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = 3;
            return;
        }
        x = touch->mX;
        if (x >= 0x66 && x <= 0x96) {
            if (y >= 0xa0) {
                SetPictureAnim(work->mLeafPicture, 7);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 0x18) {
        PlaySoundEffect(0x42);
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mRemoveRequested = TRUE;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageSlideOut(void) {
    struct StuffCabbageWork *work;
    s32 scaled;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mDragState == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mDragState = 1;
        }
        return;
    }
    scaled = work->mStateFrames * 0xa8;
    work->mLeafPicture->mX = 0x88 - scaled / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mDragState = 0;
    FreePictureAnim(work->mLeafPicture);
    SetPictureCell(work->mLeafPicture, 0);
    work->mLeafPicture->mAlpha = 0;
    work->mLeafPicture->mX = 0x88;
    FreePictureAnim(work->mStuffingPicture);
    SetPictureCell(work->mStuffingPicture, 4);
    work->mStuffingPicture->mAlpha = 0;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount < 5 || GetCooking()->mCookMode == 4) {
        work->mState = 0;
        return;
    }
    work->mState = work->mState + 1;
}

void NopStuffCabbageState(void) {
    GetCurrentTask();
}

void StuffCabbageGuideInit(void) {
    struct GuideWork *guide;

    guide = GetCurrentTask();
    guide->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageSp00Files, 2, -1, 0);
    guide->mPicture->mX = 0xa0;
    guide->mPicture->mY = 0x88;
    guide->mPicture->mAlpha = 0;
    guide->mState = 0;
    guide->mExitCallback = StuffCabbageGuideExit;
    guide->mUpdateCallback = AdvanceStuffCabbageGuide;
}

void AdvanceStuffCabbageGuide(void) {
    struct GuideWork *guide;
    s32 state;
    s32 angle;
    s32 scaled;

    guide = GetCurrentTask();
    state = guide->mState;
    if (state != 0) {
        if (state == 1) {
            guide->mPicture->mAlpha = 0;
            guide->mState = 2;
            return;
        }
        if (state == 3) {
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state == 5) {
            SetPictureCell(guide->mPicture, 0);
            guide->mPicture->mX = 0x88;
            guide->mPicture->mY = 0x70;
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state == 6) {
            SetPictureCell(guide->mPicture, 1);
            guide->mPicture->mX = 0x88;
            guide->mPicture->mY = 0xa0;
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state == 7) {
            SetPictureCell(guide->mPicture, 2);
            guide->mPicture->mX = 0x80;
            guide->mPicture->mY = 0x88;
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state == 8) {
            SetPictureCell(guide->mPicture, 3);
            guide->mPicture->mX = 0x70;
            guide->mPicture->mY = 0x88;
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state != 9) {
            return;
        }
        SetPictureCell(guide->mPicture, 0);
        guide->mPicture->mX = 0x7e;
        guide->mPicture->mY = 0x88;
        guide->mBlinkFrames = 0;
        guide->mState = 0;
        return;
    }
    guide->mBlinkFrames = guide->mBlinkFrames + 1;
    if (guide->mBlinkFrames >= 0x20) {
        guide->mBlinkFrames = 0;
    }
    angle = guide->mBlinkFrames << 0xf;
    scaled = FX_SinIdx(angle / 32) * 0x1f;
    guide->mPicture->mAlpha = scaled / 0x1000;
}

void StuffCabbageGuideExit(struct GuideWork *guide) {
    FreePictureAndClearPointer(&guide->mPicture);
}

void CutSquidInit(void) {
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    gCutSquidNextScene = NULL;
    CutSquidLoadScreen();
    CutSquidLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(CutSquidStart, 0x10);
    task->mUpdateCallback = CutSquidUpdate;
    task->mExitCallback = CutSquidExit;
    SetDisplaysOn(1);
}

void CutSquidUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gCutSquidNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gCutSquidNextScene = NULL;
    }
}

void CutSquidExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CutSquidRelease();
}

s32 CutSquidLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", NULL, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, gCutSquidBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CutSquidLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG024_sp10.NCBR", "data/yama/sp/MG024_sp10.NCER", "data/yama/sp/MG024_sp10.NANR",
          "data/yama/sp/MG024_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG024_sp00.NCBR", "data/yama/sp/MG024_sp00.NCER", "data/yama/sp/MG024_sp00.NANR",
          "data/yama/sp/MG024_sp00.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gCutSquidSp10Files);
    LoadPictureFiles(&names[1], &gCutSquidSp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gCutSquidFontFiles);
}

void CutSquidRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCutSquidSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void CutSquidStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gCutSquidFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x258);
    CutSquidCreatePictures();
    *update = CutSquidWaitStart;
}
