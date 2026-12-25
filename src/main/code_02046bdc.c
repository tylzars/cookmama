#include "main/code_02046bdc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203b950.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_02047844.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct RiceBallPictures gRiceBallPictures;

struct PictureFiles gPourHotWaterSp00Files;
struct PictureFiles gPourHotWaterSp10Files;
struct PictureFiles gPourHotWaterMainFontFiles;
struct PictureFiles gPourHotWaterFontFiles;

#define RICE_BALL_FLAG_ABOVE 2
#define RICE_BALL_FLAG_BELOW 4
struct CookingState *gRiceBallCooking;

static inline u16 RiceBallRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void RiceBallPlayAddFilling(void) {
    struct RiceBallWork *work;

    work = GetCurrentTask();
    GetTouch();
    if (gRiceBallPictures.mFillingPicture->mY < 0x78) {
        gRiceBallPictures.mFillingPicture->mY += 5;
        return;
    }
    gRiceBallPictures.mUnk_04->mX -= 6;
    if (gRiceBallPictures.mUnk_04->mX > 0x78) {
        return;
    }
    SetPictureCell(gRiceBallPictures.mBallPicture, 6);
    gRiceBallPictures.mUnk_08->mX = -0x32;
    gRiceBallPictures.mFillingPicture->mX = -0x32;
    PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
    work->mArrowDirection = RiceBallRandom(4);
    SetPictureAnim(gRiceBallPictures.mArrowPicture, work->mArrowDirection);
    work->mShapeCount = 0;
    work->mUpdateCallback = RiceBallPlayShape;
}

void RiceBallPlayShape(void) {
    struct RiceBallWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 swiped;
    s32 prevX;
    s32 touchX;
    s32 quadrant;
    s32 angle;
    s32 quadrantStart;
    s32 quadrantEnd;
    s32 flagsAbove;
    s32 flagsBelow;
    s32 aboveEdge;
    s32 aboveY;
    s32 belowEdge;
    s32 belowY;
    s32 flags;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    swiped = FALSE;
    if (GetClockState() == CLOCK_TIME_UP) {
        RiceBallSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        return;
    }
    if (pressed->mPressed == 1) {
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (IsNearPictureDown(gRiceBallPictures.mBallPicture, 0x28, 0x28) != FALSE) {
        prevX = work->mPrevTouchX;
        touchX = touch->mX;
        if (touchX == prevX && touch->mY == work->mPrevTouchY) {
            swiped = TRUE;
        } else {
            quadrant = (u16) work->mArrowDirection;
            angle = FX_Atan2Idx((s16) (touchX - prevX), (s16) (touch->mY - work->mPrevTouchY));
            quadrantStart = quadrant * 0xffff;
            if (quadrantStart / 4 <= angle) {
                quadrantEnd = (quadrant + 1) * 0xffff;
                if (angle <= quadrantEnd / 4) {
                    swiped = TRUE;
                }
            }
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
    }
    if (swiped == FALSE) {
        flagsAbove = work->mFlags;
        if ((flagsAbove & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags = flagsAbove & 0xfffd;
        }
        flagsBelow = work->mFlags;
        if ((flagsBelow & RICE_BALL_FLAG_BELOW) != 0) {
            work->mFlags = flagsBelow & 0xfffb;
        }
    } else {
        aboveEdge = gRiceBallPictures.mBallPicture->mY - 4;
        aboveY = touch->mY;
        if (aboveY < aboveEdge) {
            work->mFlags = work->mFlags | RICE_BALL_FLAG_ABOVE;
        }
        belowEdge = gRiceBallPictures.mBallPicture->mY + 4;
        belowY = touch->mY;
        if (belowY > belowEdge) {
            work->mFlags = work->mFlags | RICE_BALL_FLAG_BELOW;
        }
    }
    flags = work->mFlags;
    if ((flags & RICE_BALL_FLAG_ABOVE) == 0) {
        return;
    }
    if ((flags & RICE_BALL_FLAG_BELOW) == 0) {
        return;
    }
    SetPictureAnim(gRiceBallPictures.mBallPicture, (work->mArrowDirection << 1) + 6);
    SetPictureAnim(gRiceBallPictures.mUnk_04, (work->mArrowDirection << 1) + 7);
    PlaySoundEffect(0x7c);
    work->mFlags = work->mFlags & 0xfffd;
    work->mFlags = work->mFlags & 0xfffb;
    gRiceBallPictures.mArrowPicture->mX = -0x32;
    work->mShapeCount = work->mShapeCount + 1;
    if (work->mShapeCount >= 3) {
        PlacePicture(gRiceBallPictures.mUnk_08, 0x78, 0x78, 6);
        SetPictureCell(gRiceBallPictures.mUnk_08, 3);
    }
    work->mStateFrames = 0;
    work->mUpdateCallback = RiceBallPlayWaitShape;
}

void RiceBallPlayWaitShape(void) {
    struct RiceBallWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gRiceBallPictures.mBallPicture) == 0) {
        return;
    }
    if (work->mShapeCount < 3) {
        PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
        work->mArrowDirection = RiceBallRandom(4);
        SetPictureAnim(gRiceBallPictures.mArrowPicture, work->mArrowDirection);
        work->mUpdateCallback = RiceBallPlayShape;
        return;
    }
    gRiceBallPictures.mUnk_04->mX += 5;
    if (gRiceBallPictures.mUnk_04->mX < 0xf0) {
        return;
    }
    PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
    SetPictureAnim(gRiceBallPictures.mArrowPicture, 4);
    work->mUpdateCallback = RiceBallPlayWrap;
}

void RiceBallPlayWrap(void) {
    struct RiceBallWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (pressed->mPressed == 1) {
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (touch->mTouch == 1 && gRiceBallPictures.mBallPicture->mX - 0x14 <= touch->mX &&
        touch->mX <= gRiceBallPictures.mBallPicture->mX + 0x14) {
        if (touch->mY < gRiceBallPictures.mBallPicture->mY - 0x10) {
            work->mFlags |= RICE_BALL_FLAG_ABOVE;
        }
        if (touch->mY > gRiceBallPictures.mBallPicture->mY + 0x10 && (work->mFlags & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags |= RICE_BALL_FLAG_BELOW;
        }
    } else {
        if ((work->mFlags & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags &= 0xfffd;
        }
        if ((work->mFlags & RICE_BALL_FLAG_BELOW) != 0) {
            work->mFlags &= 0xfffb;
        }
    }
    if ((work->mFlags & RICE_BALL_FLAG_ABOVE) == 0) {
        return;
    }
    if ((work->mFlags & RICE_BALL_FLAG_BELOW) == 0) {
        return;
    }
    gRiceBallPictures.mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 0x17, -1, 0);
    PlacePicture(gRiceBallPictures.mWrapPicture, 0x78, 0, 3);
    PlacePicture(gRiceBallPictures.mArrowPicture, -0x32, 0x78, 3);
    work->mUpdateCallback = RiceBallPlayFinishBall;
}

void RiceBallPlayFinishBall(void) {
    struct RiceBallWork *work;
    struct Picture *wrap;
    s32 wrapY;
    struct Picture *loweredWrap;
    s32 waited;
    struct Picture *ball;
    struct Picture *thirdPicture;
    struct Picture *sheet;
    struct Picture *returning;
    s32 ballX;

    work = GetCurrentTask();
    wrap = gRiceBallPictures.mWrapPicture;
    wrapY = wrap->mY;
    if (wrapY < 0x78) {
        wrap->mY = wrapY + 5;
        loweredWrap = gRiceBallPictures.mWrapPicture;
        if (loweredWrap->mY < 0x78) {
            return;
        }
        loweredWrap->mY = 0x78;
        SetPictureAnim(gRiceBallPictures.mWrapPicture, 5);
        PlaySoundEffect(0x21);
        return;
    }
    if (IsPictureAnimFinished(wrap) == 0) {
        return;
    }
    waited = work->mStateFrames;
    if (waited < 0x19) {
        work->mStateFrames = waited + 1;
        return;
    }
    if (gRiceBallPictures.mUnk_08->mX > -0x32) {
        ball = gRiceBallPictures.mBallPicture;
        ball->mX = ball->mX - 5;
        thirdPicture = gRiceBallPictures.mUnk_08;
        thirdPicture->mX = thirdPicture->mX - 5;
        sheet = gRiceBallPictures.mWrapPicture;
        sheet->mX = sheet->mX - 5;
        return;
    }
    returning = gRiceBallPictures.mBallPicture;
    ballX = returning->mX;
    if (ballX < 0x78) {
        returning->mX = ballX + 5;
        return;
    }
    returning->mX = 0x78;
    work->mStateFrames = 0;
    SetPictureCell(gRiceBallPictures.mUnk_08, 0);
    FreePictureAndClearPointer(&gRiceBallPictures.mWrapPicture);
    IncrementPieceCounter();
    work->mBallCount = work->mBallCount + 1;
    if (work->mBallCount >= 3 && gRiceBallCooking->mCookMode != 4) {
        work->mUpdateCallback = RiceBallSetResult;
        return;
    }
    work->mUpdateCallback = RiceBallPlayPrepare;
}

void RiceBallSetResult(void) {
    struct RiceBallWork *work;
    s32 ballCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    ballCount = work->mBallCount;
    result = ballCount >= 3 ? 0 : ballCount >= 1 ? 1 : 2;
    cooking = gRiceBallCooking;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mPoints = ballCount;
        gRiceBallCooking->mStage.mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RiceBallWaitEnd;
}

void RiceBallWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void PourHotWaterInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    PourHotWaterLoadScreen();
    PourHotWaterLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(PourHotWaterStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PourHotWaterExit;
    SetDisplaysOn(1);
}

void PourHotWaterExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x10; i++) {
        gPourHotWaterPictures.mPictures[i] = NULL;
    }
    PourHotWaterRelease();
}

s32 PourHotWaterLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void PourHotWaterLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/tonaki/obj/MG059_sp00.NCBR", "data/tonaki/obj/MG059_sp00.NCER", "data/tonaki/obj/MG059_sp00.NANR",
          "data/tonaki/obj/MG059_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG059_sp10.NCBR", "data/tonaki/obj/MG059_sp10.NCER", "data/tonaki/obj/MG059_sp10.NANR",
          "data/tonaki/obj/MG059_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&fileNames[0], &gPourHotWaterSp00Files);
    LoadPictureFiles(&fileNames[1], &gPourHotWaterSp10Files);
    LoadPictureFiles(&fileNames[2], &gPourHotWaterMainFontFiles);
    LoadPictureFiles(&fileNames[3], &gPourHotWaterFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PourHotWaterRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPourHotWaterSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void PourHotWaterStart(void) {
    struct PourHotWaterWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mLevel = 0;
    work->mGoalLevel = 5;
    PourHotWaterPrintTitle();
    PourHotWaterCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x12c);
    work->mUpdateCallback = PourHotWaterWaitStart;
}

void PourHotWaterWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateSlot = PourHotWaterPlay;
}

s32 PourHotWaterPrintTitle(void) {
    return PrintStepTitle(&gPourHotWaterFontFiles);
}

void PourHotWaterCreatePictures(void) {
    struct Picture *potBack;
    struct Picture *cupPart;
    struct Picture *cupPart2;
    struct Picture *cupPart3;
    struct Picture *hint;
    struct Picture *pot;
    struct Picture *stream;
    s32 i;
    s32 y;
    s32 slot;
    struct Picture *surface;
    struct Picture *overflow;

    GetCurrentTask();
    potBack = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, 0, -1, 0);
    gPourHotWaterPictures.mUnk_34 = potBack;
    PlacePicture(potBack, 0xbc, 0x59, 0xc);
    cupPart = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, 2, -1, 0);
    gPourHotWaterPictures.mPictures[0] = cupPart;
    PlacePicture(cupPart, 0x70, 0x78, 0xb);
    cupPart2 = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, 1, -1, 0);
    gPourHotWaterPictures.mPictures[1] = cupPart2;
    PlacePicture(cupPart2, 0x70, 0x78, 0xa);
    cupPart3 = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, 3, -1, 0);
    gPourHotWaterPictures.mPictures[2] = cupPart3;
    PlacePicture(cupPart3, 0x70, 0x78, 8);
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, -1, 0, 0);
    gPourHotWaterPictures.mUnk_38 = hint;
    PlacePicture(hint, 0x62, 0x19, 6);
    pot = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp00Files, 0xf, -1, PICTURE_CELL_BOUNDS);
    gPourHotWaterPictures.mPotPicture = pot;
    PlacePicture(pot, 0xbc, 0x59, 5);
    stream = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp10Files, 7, -1, PICTURE_SCALED);
    gPourHotWaterPictures.mStreamPicture = stream;
    PlacePicture(stream, 0x70, 0x190, 9);
    i = 0;
    y = 0x78;
    do {
        slot = i + 3;
        gPourHotWaterPictures.mPictures[slot] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp10Files, i, -1, PICTURE_SUB_OBJ_MODE);
        PlacePicture(gPourHotWaterPictures.mPictures[slot], 0x70, y, 8);
        i++;
        gPourHotWaterPictures.mPictures[slot]->mAlpha = 0;
    } while (i < 7);
    surface = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp10Files, -1, 0, 0);
    gPourHotWaterPictures.mSurfacePicture = surface;
    PlacePicture(surface, 0x70, 0x190, 8);
    overflow = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterSp10Files, -1, 1, 0);
    gPourHotWaterPictures.mOverflowPicture = overflow;
    PlacePicture(overflow, 0x70, 0x190, 7);
}
