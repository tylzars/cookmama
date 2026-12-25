#include "fixed_arctangent.h"
#include "main/code_0203b950.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203ac18.h"
#include "main/code_0203b054.h"
#include "main/code_0203c170.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct Picture *gSeparateYolkSprites[4];

struct StageProgress *gSeparateYolkStage;

u8 gBeatEggBgPaletteName[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles gBeatEggSp00Files;
struct PictureFiles gBeatEggKsp01Files;
struct PictureFiles gBeatEggMainFontFiles;
struct PictureFiles gBeatEggFontFiles;

void SeparateYolkWaitPour(void) {
    struct SeparateYolkWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gSeparateYolkSprites[2]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    FreePictureAndClearPointer(&gSeparateYolkSprites[2]);
    FreePictureAndClearPointer(&gSeparateYolkSprites[3]);
    if ((work->mFlags & SEPARATE_YOLK_DROPPED) == 0) {
        work->mUpdateCallback = SeparateYolkTiltBack;
        return;
    }
    SeparateYolkSetResult();
}

void SeparateYolkTiltBack(void) {
    struct SeparateYolkWork *work;
    s32 side;

    work = GetCurrentTask();
    side = work->mSide;
    if (work->mStateFrames <= 0x10) {
        if (work->mStateFrames % 4 == 0) {
            gSeparateYolkSprites[side]->mAngle -= side == 0 ? 0xccc : -0xccc;
            gSeparateYolkSprites[side]->mY += 4;
        }
    } else {
        work->mStateFrames = 0;
        gSeparateYolkSprites[side]->mAngle = 0;
        gSeparateYolkSprites[side]->mY = 0x60;
        work->mUpdateCallback = SeparateYolkSlideBack;
        return;
    }
    work->mStateFrames++;
}

void SeparateYolkSlideBack(void) {
    struct SeparateYolkWork *work;
    s32 side;
    s32 step;

    work = GetCurrentTask();
    side = work->mSide;
    step = side == 0 ? -4 : 4;
    if ((side == 0 && gSeparateYolkSprites[side]->mX > 0x5a) || (side == 1 && gSeparateYolkSprites[side]->mX < 0x96)) {
        gSeparateYolkSprites[side]->mX += step;
        return;
    }
    gSeparateYolkSprites[side]->mX = side * 0x3c + 0x5a;
    work->mSide = work->mSide ^ 1;
    if (work->mSide == 0) {
        ShowYaji((s16) (gSeparateYolkSprites[0]->mX - 0x32), 0x7d, 0, 5);
    } else {
        ShowYaji((s16) (gSeparateYolkSprites[1]->mX + 0x32), 0x7d, 0, 4);
    }
    SetYajiState(YAJI_STATE_START_BLINK);
    work->mUpdateCallback = SeparateYolkPlay;
}

void SeparateYolkWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SeparateYolkSetResult(void) {
    struct SeparateYolkWork *work;
    s32 result;
    s32 goal;
    s32 amount;
    struct StageProgress *progress;
    s32 stageIndex;
    s32 lastStage;

    work = GetCurrentTask();
    if ((work->mFlags & SEPARATE_YOLK_DROPPED) != 0) {
        result = 2;
    } else {
        goal = work->mGoal;
        amount = work->mAmount;
        result = amount >= goal ? 0 : amount >= goal / 2 ? 1 : 2;
    }
    if (result == 0) {
        progress = gSeparateYolkStage;
        stageIndex = progress->mStageIndex;
        lastStage = progress->mStageCount - 1;
        if (lastStage <= stageIndex) {
            progress->mOutcome = 2;
        }
    } else {
        gSeparateYolkStage->mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SeparateYolkWaitEnd;
}

void BeatEggInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    BeatEggLoadScreen();
    BeatEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(BeatEggStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = BeatEggExit;
    SetDisplaysOn(TRUE);
}

void BeatEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x2b; i++) {
        gBeatEggSprites[i] = NULL;
    }
    BeatEggRelease();
}

s32 BeatEggLoadScreen(void) {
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
    LoadPaletteRange(0, 1, 5, 8, gBeatEggBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void BeatEggLoad(void) {
    void *work = GetCurrentTask();
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG022_sp00.NCBR", "data/tonaki/obj/MG022_sp00.NCER", "data/tonaki/obj/MG022_sp00.NANR",
          "data/tonaki/obj/MG022_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gBeatEggSp00Files);
    LoadPictureFiles(&pictureNames[1], &gBeatEggKsp01Files);
    LoadPictureFiles(&pictureNames[2], &gBeatEggMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gBeatEggFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void BeatEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gBeatEggSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void BeatEggStart(void) {
    struct BeatEggWork *work;

    work = GetCurrentTask();
    work->mSplashCount = 0;
    work->mSplashRadius = 0x28;
    BeatEggPrintTitle();
    BeatEggCreatePictures();
    work->mClockFrameCount = 0x2bc;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(work->mClockFrameCount);
    work->mDirection = -1;
    work->mPlayFrames = 0;
    work->mTurnCount = 0;
    work->mFlags = 0;
    work->mTurnSpeed = 0;
    work->mWrapped = FALSE;
    work->mUpdateCallback = BeatEggWaitStart;
}

void BeatEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = BeatEggPlay;
}

s32 BeatEggPrintTitle(void) {
    return PrintStepTitle(&gBeatEggFontFiles);
}

static inline u16 BeatEggRandomBelow(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void BeatEggCreatePictures(void) {
    s32 i;

    GetCurrentTask();
    gBeatEggSprites[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggSp00Files, 3, -1, 0xa);
    PlacePicture(gBeatEggSprites[0], 0x82, 0x50, 0xc);
    gBeatEggSprites[0]->mAlpha = 0;
    gBeatEggSprites[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggSp00Files, 4, -1, PICTURE_ROTATED);
    PlacePicture(gBeatEggSprites[1], 0x82, 0x50, 0x23);
    for (i = 0; i <= 0x28; i++) {
        gBeatEggSprites[i + 2] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggSp00Files, -1, 0, 0);
        gBeatEggSprites[i + 2]->mPriority = 0xb;
        SetPictureAnim(gBeatEggSprites[i + 2], BeatEggRandomBelow(2));
        gBeatEggSprites[i + 2]->mX = -0x14;
    }
    gBeatEggSprites[0x2a] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggKsp01Files, 0, -1, 0);
    PlacePicture(gBeatEggSprites[0x2a], 0x82, 0x50, gBeatEggSprites[1]->mPriority + 1);
    for (i = 0; i < 4; i++) {
        gBeatEggPieces[i].mSprite = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggSp00Files, 0, -1, 0);
        gBeatEggPieces[i].mRadius = 0x14;
        gBeatEggPieces[i].mAngle = i * 0xffff / 4;
        gBeatEggPieces[i].mSprite->mX = gBeatEggPieces[i].mRadius * FX_CosIdx(gBeatEggPieces[i].mAngle) / 0x1000 + 0x82;
        gBeatEggPieces[i].mSprite->mY = gBeatEggPieces[i].mRadius * FX_SinIdx(gBeatEggPieces[i].mAngle) / 0x1000 + 0x50;
        gBeatEggPieces[i].mSprite->mPriority = i * 5 + 0xf;
    }
    ShowYaji(0x80, 0x51, 4, -1);
}
