#include "main/code_02031cc4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206ba5c.h"
#include "main/code_0206cb6c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct TenderizePictures gTenderizePictures;
struct Picture *gStewPictures[0x53];

struct TenderizeGoal gTenderizeGoals[5] = {{800, 500}, {1200, 1000}, {1000, 1200}, {1000, 1500}, {1500, 2000}};
struct TenderizeVariantInfo gTenderizeVariants[3] = {{10, 0, 1}, {11, 1, 0}, {12, 1, 0}};
struct CookingState *gTenderizeCooking;
struct PictureFiles gTenderizeFiles[5];

s32 gTenderizeVariant;
s16 gTenderizeTimers[26];
s16 gStewRecipeIndex;
struct StewRecipe *gStewRecipe;

void AdvanceStewStir(void) {
    struct Unk020327f8Z *work;

    work = GetCurrentTask();
    work->mStirFrames = work->mStirFrames + 1;
    if (work->mStirFrames == 0x30) {
        (*(struct StewPictureSet *) gStewPictures).mStirPicture->mPriority = 0x26;
    }
    if (IsPictureAnimFinished((*(struct StewPictureSet *) gStewPictures).mStirPicture) == 0) {
        return;
    }
    (*(struct StewPictureSet *) gStewPictures).mStirPicture->mPriority = 0x22;
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDropSoup(void) {
    struct Unk0203270cZ *work;
    struct Picture *added;
    s32 recipeIndex;
    s32 i;
    struct RandomState *random;
    s32 *flags;

    work = GetCurrentTask();
    added = (*(struct Unk0203270cW *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct Unk0203270cW *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    recipeIndex = gStewRecipeIndex;
    if (recipeIndex != 1 && recipeIndex != 0x16) {
        for (i = 0; i < 6; i++) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            SetPictureAnim((*(struct Unk0203270cW *) gStewPictures).mPictures[i + 0x39],
                           (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) + 1);
        }
    }
    SetPictureCell((*(struct Unk0203270cW *) gStewPictures).mSurfacePicture, 0);
    flags = work->mFlags;
    *flags = *flags | STEW_FLAG_SOUP_CHANGED;
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDrop(void) {
    struct Unk02031a8cZ *work;
    struct Picture *added;

    work = GetCurrentTask();
    added = (*(struct StewPictureSet *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct StewPictureSet *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDropPieces(void) {
    struct StewDropPiecesWork *work;
    struct Picture *added;
    s32 i;
    s32 slot;

    work = GetCurrentTask();
    added = (*(struct Unk02032598V *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct Unk02032598V *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    for (i = *work->mShownSetCount * 3; i < (*work->mShownSetCount + 1) * 3; i++) {
        slot = i + 0x3f;
        (*(struct Unk02032598V *) gStewPictures).mPictures[slot] = CreatePicture(
            PICTURE_KIND_3D_CELL, &gStewSp10Files, -1, (i / 3 + gStewRecipe->mFirstIngredient) * 3 + 0xb, 0);
        (*(struct Unk02032598V *) gStewPictures).mPictures[slot]->mPriority = 5;
        StewScatterPiece(slot);
    }
    *work->mShownSetCount += 1;
    StewSortPieces((s16) *work->mShownSetCount * 3);
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    work->mRemoveRequested = TRUE;
}

void StewScatterPiece(s32 slot) {
    struct StewRecipe *recipe;
    s32 offsetY;
    s16 spread;
    struct RandomState *randomX;
    struct RandomState *randomY;
    u16 spreadU16;
    u16 jitter;

    recipe = gStewRecipe;
    if (recipe->mKind != 2) {
        offsetY = 0;
    } else {
        offsetY = 0x10;
    }
    spread = 0x20 - recipe->mSurfaceOffsetY;
    randomX = GetRandomState();
    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
    gStewPictures[slot]->mX = (u16) ((u32) ((randomX->mValue >> 0x10) * 0x3c) >> 0x10) + 0x63;
    randomY = GetRandomState();
    randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
    spreadU16 = spread;
    if (spreadU16 == 0) {
        jitter = randomY->mValue >> 0x10;
    } else {
        jitter = (u32) ((randomY->mValue >> 0x10) * spreadU16) >> 0x10;
    }
    offsetY = offsetY + 0x3f - spread;
    gStewPictures[slot]->mY = offsetY + jitter;
}

void StewStopHeatSound(void) {
    s32 level;

    level = ((struct Unk02032464Z *) GetCurrentTask())->mHeatLevel;
    if (level == 0) {
        StopSound(0x2c);
        return;
    }
    if (level == 1) {
        StopSound(0x2d);
        return;
    }
    StopSound(0x2e);
}

void StewWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void StewSortPieces(s32 count) {
    SetPicturePrioritiesByY(gStewPictures, count, 0x3f, 0xa);
}

BOOL IsStewAddNote(s32 kind) {
    return (u32) (kind - 5) <= 2;
}

void TenderizeInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gTenderizeCooking = cooking;
    variant = cooking->mUnk_14;
    if (variant >= 3) {
        variant = 2;
    }
    gTenderizeVariant = variant;
    cooking->mStage.mStageCount = 5;
    TenderizeLoadScreen();
    TenderizeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(TenderizeStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = TenderizeExit;
    SetDisplaysOn(1);
}

void TenderizeExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x3a; i++) {
        gTenderizePictures.mPictures[i] = NULL;
    }
    TenderizeRelease();
}

s32 TenderizeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_b00b.NCLR");
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void TenderizeLoad(void) {
    struct PictureFileNames names[5] = {
        {{0, 0, "data/tonaki/obj/MG043_sp00*.NCBR", "data/tonaki/obj/MG043_sp00.NCER",
          "data/tonaki/obj/MG043_sp00.NANR", "data/tonaki/obj/MG043_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG043_sp10.NCBR", "data/tonaki/obj/MG043_sp10.NCER", 0,
          "data/tonaki/obj/MG043_sp10.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&names[0], 0x18, gTenderizeVariants[gTenderizeVariant].mSp00Number);
    SetPictureFileNumber(&names[1], 0x18, gTenderizeVariants[gTenderizeVariant].mSp10Number);
    LoadPictureFiles(&names[0], &gTenderizeFiles[0]);
    LoadPictureFiles(&names[1], &gTenderizeFiles[1]);
    LoadPictureFiles(&names[2], &gTenderizeFiles[2]);
    LoadPictureFiles(&names[3], &gTenderizeFiles[3]);
    LoadPictureFiles(&names[4], &gTenderizeFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void TenderizeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gTenderizeFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void TenderizeStart(void) {
    struct TenderizeStartWork *work;
    s32 zero;
    s32 i;
    struct CookingState *cooking;

    work = GetCurrentTask();
    zero = 0;
    work->mFlags = zero;
    work->mUnk_28 = zero;
    work->mProgress = zero;
    work->mDropIndex = zero;
    for (i = 0; i < 0x1a; i++) {
        gTenderizeTimers[i] = 0;
    }
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    cooking = gTenderizeCooking;
    if (cooking->mCookMode != 4) {
        work->mGoal = 0x1f4;
        SetClockFrameCount(0x1f4);
    } else {
        work->mGoal = gTenderizeGoals[cooking->mStage.mStageIndex].mGoal;
        SetClockFrameCount(gTenderizeGoals[gTenderizeCooking->mStage.mStageIndex].mClockFrameCount);
    }
    TenderizePrintTitle();
    TenderizeCreatePictures();
    ShowMeter(&work->mProgress, work->mGoal);
    work->mUpdateCallback = TenderizeWaitStart;
}

void TenderizeWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = TenderizePlay;
}

s32 TenderizePrintTitle(void) {
    return PrintStepTitle(&gTenderizeFiles[4]);
}

void TenderizeCreatePictures(void) {
    s32 i;
    struct SpotOffset offsets[26] = {
        {-44, -27}, {-25, -27}, {-14, -27}, {-8, -27}, {16, 19},  {4, 13},   {-20, 13}, {-56, 12}, {-62, 6},
        {-62, -6},  {-16, -13}, {-44, -7},  {-38, 5},  {-26, -7}, {-8, -5},  {10, 7},   {4, -11},  {22, -11},
        {28, 7},    {34, -5},   {52, -5},   {46, 7},   {58, 1},   {16, -24}, {24, -20}, {44, -18},
    };

    gTenderizePictures.mMeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[1], 0, -1, PICTURE_SCALED);
    PlacePicture(gTenderizePictures.mMeatPicture, 0x80, 0x60, 0xc);
    for (i = 0; i < 0x1a; i++) {
        gTenderizePictures.mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[0], 3, -1, 9);
        PlacePicture(gTenderizePictures.mPictures[i], (s16) (offsets[i].mX + 0x80), (s16) (offsets[i].mY + 0x60), 0xa);
        gTenderizePictures.mPictures[i]->mAlpha = 0;
    }
    ShowYajiAnim0(0x80, 0x60);
}

void TenderizePlay(void) {
    struct TenderizeWork *work;
    struct TouchState *touch;
    s32 i;
    struct Task *task;
    struct CookingState *cooking;
    s32 stageIndex;
    s32 lastStage;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        if (work->mDropCount > 0) {
            return;
        }
        gTenderizeCooking->mStage.mOutcome = 1;
        RecordStepResultWrapper(2);
        work->mUpdateCallback = TenderizeWaitEnd;
        return;
    }
    for (i = 0; i < 0x1a; i++) {
        if (IsPicturePressed(gTenderizePictures.mPictures[i], 0) != 0 && work->mDropCount < 6) {
            if ((work->mFlags & 2) == 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mFlags = work->mFlags | 2;
            }
            gTenderizePictures.mPictures[work->mDropIndex + 0x32] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[0], -1, 0, 0);
            if (gTenderizeVariants[gTenderizeVariant].mSquashes == 1) {
                PlacePicture(gTenderizePictures.mPictures[work->mDropIndex + 0x32], touch->mX, (s16) (touch->mY + 0x34),
                             (s16) (work->mDropIndex + 1));
                PlaySoundEffect(0x76);
            } else {
                PlacePicture(gTenderizePictures.mPictures[work->mDropIndex + 0x32], (s16) ((u16) touch->mX + 0xa),
                             (s16) (touch->mY - 0x28), (s16) (work->mDropIndex + 1));
                PlaySoundEffect(0x33);
            }
            task = AddTask(AdvanceTenderizeHit, 0x15);
            task->mUnk_24 = 0;
            task->mUnk_28 = 0;
            task->mUnk_30 = work->mDropIndex;
            task->mUnk_2c = &work->mProgress;
            task->mUnk_32 = i;
            task->mUnk_34 = &work->mDropCount;
            task->mUnk_38 = work->mGoal;
            work->mDropIndex = (work->mDropIndex + 1) % 6;
            work->mDropCount = work->mDropCount + 1;
            break;
        }
    }
    if (work->mProgress != work->mGoal) {
        return;
    }
    cooking = gTenderizeCooking;
    stageIndex = cooking->mStage.mStageIndex;
    lastStage = cooking->mStage.mStageCount - 1;
    if (lastStage <= stageIndex) {
        cooking->mStage.mOutcome = 2;
    }
    RecordStepResultWrapper(0);
    work->mUpdateCallback = TenderizeWaitEnd;
}
