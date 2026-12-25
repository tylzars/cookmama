#include "main/code_0205781c.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02056b40.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gDrawSauceFontFiles;

// Knead stroke from the upper left down to the right.
BOOL AdvanceKneadStrokeDownRight(void) {
    struct Unk02057b18X *work;
    s32 state;
    struct TouchState *touch;
    s32 turn;
    u16 turnAngle;
    s32 wave;
    s32 swayX;
    s32 swayY;
    u16 ringAngle;
    s32 i;
    s32 ringX;
    s32 ringY;
    s32 pulledX;
    s32 pulledY;
    s32 wobbleX;
    s32 wobbleY;
    struct RandomState *random;
    s32 shrinkX;
    struct RandomState *otherRandom;
    s32 shrinkY;
    u16 moveAngle;
    s32 moveY;
    s32 moveX;
    u32 startAngle;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mDragState;
    if (state == 0) {
        if (touch->mTouch == 1 &&
            (u32) (startAngle = (u16) (0x10000 - (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000))) >=
                0x1000 &&
            startAngle <= 0x3000) {
            work->mDragState = 1;
            work->mPrevTouchX = touch->mX;
            work->mTouchStartX = work->mPrevTouchX;
            work->mPrevTouchY = touch->mY;
            work->mTouchStartY = work->mPrevTouchY;
            SetYajiState(YAJI_STATE_HIDE2);
        }
    } else if (state == 1) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mDragState = 0;
        } else {
            moveAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX - 2)) + 0x4000;
            if (moveAngle >= 0x5000 && moveAngle <= 0x7000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                moveY = touch->mY - work->mTouchStartY;
                moveX = touch->mX - work->mTouchStartX;
                if (moveX * moveX + moveY * moveY >= 0x1e40) {
                    work->mDragState = 2;
                }
            } else {
                SetYajiState(YAJI_STATE_START_BLINK);
                work->mDragState = 0;
            }
        }
    } else if (state == 2) {
        if (work->mStateFrames == 0) {
            PlaySoundEffect(0x1d);
            SetPictureAnim(work->mStrokePicture, 0);
            SetPictureAnimSpeed(work->mStrokePicture, 0x2000);
        }
        work->mStateFrames = work->mStateFrames + 1;
        turn = work->mStateFrames << 0x10;
        turnAngle = turn / 0x16;
        wave = -data_0207c53c->mUnk_00[(turnAngle >> 4 << 1) + 1];
        swayX = wave << 3;
        swayY = wave << 4;
        work->mStrokePicture->mX = swayX / 0x1000 + 0x88;
        work->mStrokePicture->mY = swayY / 0x1000 + 0x60;
        for (i = 0; i < 8; i++) {
            ringAngle = i * 0x10000 / 8;
            if (GetCooking()->mUnk_14 == 2) {
                ringX = data_0207c53c->mUnk_00[(ringAngle >> 4 << 1) + 1] << 4;
                work->mPictures[i + 3]->mX = ringX / 0x1000 + 0x80;
                ringY = -data_0207c53c->mUnk_00[ringAngle >> 4 << 1] << 4;
                work->mPictures[i + 3]->mY = ringY / 0x1000 + 0x60;
            } else {
                pulledX = (0x10 - work->mStrokeCount) * data_0207c53c->mUnk_00[(ringAngle >> 4 << 1) + 1];
                work->mPictures[i + 3]->mX = pulledX / 0x1000 + 0x80;
                pulledY = (0x10 - work->mStrokeCount) * -data_0207c53c->mUnk_00[ringAngle >> 4 << 1];
                work->mPictures[i + 3]->mY = pulledY / 0x1000 + 0x60;
            }
            wobbleX = data_0207c53c->mUnk_00[((u16) (turnAngle + ringAngle) >> 4 << 1) + 1] << 3;
            work->mPictures[i + 3]->mX += (s16) (wobbleX / 0x1000);
            wobbleY = -data_0207c53c->mUnk_00[(u16) (turnAngle + ringAngle) >> 4 << 1] << 3;
            work->mPictures[i + 3]->mY += (s16) (wobbleY / 0x1000);
            work->mPictures[i + 0xb]->mX = work->mPictures[i + 3]->mX;
            work->mPictures[i + 0xb]->mY = work->mPictures[i + 3]->mY;
            if (work->mStateFrames == 0xb) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                shrinkX = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleX = 0x1000 - shrinkX / 2;
                otherRandom = GetRandomState();
                otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
                shrinkY = (u16) ((u32) ((otherRandom->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleY = 0x1000 - shrinkY / 2;
                work->mPictures[i + 0xb]->mScaleX = work->mPictures[i + 3]->mScaleX;
                work->mPictures[i + 0xb]->mScaleY = work->mPictures[i + 3]->mScaleY;
            }
        }
        if (work->mStateFrames == 0x16) {
            work->mDragState = 0;
            work->mStateFrames = work->mDragState;
            return TRUE;
        }
    }
    return FALSE;
}

// Knead stroke from the upper right down to the left.
BOOL AdvanceKneadStrokeDownLeft(void) {
    struct Unk02057b18X *work;
    s32 state;
    struct TouchState *touch;
    s32 turn;
    u16 turnAngle;
    s32 wave;
    s32 swayX;
    s32 swayY;
    u16 ringAngle;
    s32 i;
    s32 ringX;
    s32 ringY;
    s32 pulledX;
    s32 pulledY;
    s32 wobbleX;
    s32 wobbleY;
    struct RandomState *random;
    s32 shrinkX;
    struct RandomState *otherRandom;
    s32 shrinkY;
    u16 moveAngle;
    s32 moveY;
    s32 moveX;
    u32 startAngle;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mDragState;
    if (state == 0) {
        if (touch->mTouch == 1 &&
            (u32) (startAngle = (u16) (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000)) >= 0x1000 &&
            startAngle <= 0x3000) {
            work->mDragState = 1;
            work->mPrevTouchX = touch->mX;
            work->mTouchStartX = work->mPrevTouchX;
            work->mPrevTouchY = touch->mY;
            work->mTouchStartY = work->mPrevTouchY;
            SetYajiState(YAJI_STATE_HIDE2);
        }
    } else if (state == 1) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mDragState = 0;
        } else {
            moveAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX + 2)) + 0x4000;
            if (moveAngle >= 0x9000 && moveAngle <= 0xb000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                moveY = touch->mY - work->mTouchStartY;
                moveX = touch->mX - work->mTouchStartX;
                if (moveX * moveX + moveY * moveY >= 0x1e40) {
                    work->mDragState = 2;
                }
            } else {
                SetYajiState(YAJI_STATE_START_BLINK);
                work->mDragState = 0;
            }
        }
    } else if (state == 2) {
        if (work->mStateFrames == 0) {
            PlaySoundEffect(0x1d);
            SetPictureAnim(work->mStrokePicture, 0);
            SetPictureAnimSpeed(work->mStrokePicture, 0x2000);
        }
        work->mStateFrames = work->mStateFrames + 1;
        turn = work->mStateFrames << 0x10;
        turnAngle = turn / 0x16;
        wave = data_0207c53c->mUnk_00[(turnAngle >> 4 << 1) + 1];
        swayX = wave << 3;
        swayY = -wave << 4;
        work->mStrokePicture->mX = swayX / 0x1000 + 0x78;
        work->mStrokePicture->mY = swayY / 0x1000 + 0x60;
        for (i = 0; i < 8; i++) {
            ringAngle = i * 0x10000 / 8;
            if (GetCooking()->mUnk_14 == 2) {
                ringX = data_0207c53c->mUnk_00[(ringAngle >> 4 << 1) + 1] << 4;
                work->mPictures[i + 3]->mX = ringX / 0x1000 + 0x80;
                ringY = -data_0207c53c->mUnk_00[ringAngle >> 4 << 1] << 4;
                work->mPictures[i + 3]->mY = ringY / 0x1000 + 0x60;
            } else {
                pulledX = (0x10 - work->mStrokeCount) * data_0207c53c->mUnk_00[(ringAngle >> 4 << 1) + 1];
                work->mPictures[i + 3]->mX = pulledX / 0x1000 + 0x80;
                pulledY = (0x10 - work->mStrokeCount) * -data_0207c53c->mUnk_00[ringAngle >> 4 << 1];
                work->mPictures[i + 3]->mY = pulledY / 0x1000 + 0x60;
            }
            wobbleX = data_0207c53c->mUnk_00[((u16) (turnAngle + ringAngle) >> 4 << 1) + 1] << 3;
            work->mPictures[i + 3]->mX += (s16) (wobbleX / 0x1000);
            wobbleY = -data_0207c53c->mUnk_00[(u16) (turnAngle + ringAngle) >> 4 << 1] << 3;
            work->mPictures[i + 3]->mY += (s16) (wobbleY / 0x1000);
            work->mPictures[i + 0xb]->mX = work->mPictures[i + 3]->mX;
            work->mPictures[i + 0xb]->mY = work->mPictures[i + 3]->mY;
            if (work->mStateFrames == 0xb) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                shrinkX = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleX = 0x1000 - shrinkX / 2;
                otherRandom = GetRandomState();
                otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
                shrinkY = (u16) ((u32) ((otherRandom->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleY = 0x1000 - shrinkY / 2;
                work->mPictures[i + 0xb]->mScaleX = work->mPictures[i + 3]->mScaleX;
                work->mPictures[i + 0xb]->mScaleY = work->mPictures[i + 3]->mScaleY;
            }
        }
        if (work->mStateFrames == 0x16) {
            work->mDragState = 0;
            work->mStateFrames = work->mDragState;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL AdvanceKneadLastStrokeWait(void) {
    struct Unk02057b18X *work;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 0x1e) {
        work->mStateFrames = 0;
        work->mDragState = 0;
    }
    return FALSE;
}

void DrawSauceInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gDrawSauceNextScene = NULL;
    DrawSauceLoadScreen();
    DrawSauceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(DrawSauceStart, 0x10);
    task->mUnk_00 = DrawSauceUpdate;
    task->mUnk_14 = DrawSauceExit;
    SetDisplaysOn(1);
    gDrawSauceDots = AllocMemory(0x2d0, 0, -0x10);
}

void DrawSauceUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gDrawSauceNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gDrawSauceNextScene = NULL;
    }
}

void DrawSauceExit(void) {
    struct CookingState *cooking;

    cooking = GetCooking();
    FreeMemoryAndClearPointer((s32 *) (&gDrawSauceDots));
    DeleteAllTexts();
    if (cooking->mCookMode == 1 && cooking->mUnk_14 != 3) {
        FreePicturesWithoutFlags(DRAW_SAUCE_DOT_FLAG);
    } else {
        FreeAllPictures();
        DrawSauceReleaseDrawing();
        cooking->mExitCallback = NULL;
    }
    DrawSauceRelease();
}

s32 DrawSauceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/is/food/bg/menu_040a.NCGR", "data/is/food/bg/menu_040a.NCLR", "data/is/food/bg/menu_040a.NSCR"},
         0,
         0,
         1},
        {{2, "data/is/food/bg/menu_041a.NCGR", "data/is/food/bg/menu_041a.NCLR", "data/is/food/bg/menu_041a.NSCR"},
         0,
         1,
         3},
        {{3, "data/yama/bg/MG_bg11_b00.NCGR", "data/yama/bg/MG_bg11_b00.NCLR", "data/yama/bg/MG_bg11_b00.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    if (GetCooking()->mUnk_14 == 3) {
        LoadBackground(&backgrounds[2], NULL);
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    } else {
        SetRecipeBgFileNumber(&backgrounds[0]);
        SetRecipeBgFileNumber(&backgrounds[1]);
        LoadBackground(&backgrounds[0], NULL);
        LoadBackground(&backgrounds[1], NULL);
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    }
    LoadCookUBackgrounds();
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void DrawSauceLoad(void) {
    struct PictureFileNames fileNames = {{0,
                                          0,
                                          "data/yama/sp/MG011_sp00*.NCBR",
                                          "data/yama/sp/MG011_sp00.NCER",
                                          "data/yama/sp/MG011_sp00.NANR",
                                          "data/yama/sp/MG011_sp00.NCLR",
                                          {0},
                                          97280}};

    LoadPictureFiles(&fileNames, &gDrawSauceSp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gDrawSauceFontFiles);
}

void DrawSauceRelease(void) {
    ReleasePictureFiles(&gDrawSauceFontFiles);
}

void DrawSauceStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gDrawSauceFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    DrawSauceCreatePictures();
    *update = DrawSauceWaitStart;
}
