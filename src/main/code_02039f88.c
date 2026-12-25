#include "main/code_02039f88.h"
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
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02053788.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct SliceUpPosition gSliceUpButtonPositions[3] = {{0xf0, 0x10}, {0xf0, 0x2e}, {0xf0, 0x4c}};
struct SliceUpChoiceSet gSliceUpChoiceTable[17] = {
    {1, {6, 0, 0}},    {3, {0, 3, 7}},    {3, {3, 9, 7}},    {1, {0xb, 0, 0}},  {2, {0xd, 0xc, 0}}, {1, {7, 0, 0}},
    {1, {3, 0, 0}},    {1, {0xe, 0, 0}},  {3, {0, 9, 7}},    {3, {0, 9, 7}},    {1, {0xf, 0, 0}},   {1, {0x10, 0, 0}},
    {1, {0x11, 0, 0}}, {1, {0x13, 0, 0}}, {1, {0x12, 0, 0}}, {1, {0x14, 0, 0}}, {1, {0x15, 0, 0}}};
struct SliceUpItem gSliceUpItems[22] = {
    {0x2d0, 2, {1, 4}, {4, 4}, {1, 2}, 0x18, {0, 0}, 0x54},  {0x258, 2, {1, 3}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},  {0x294, 2, {1, 6}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},  {0x1a4, 2, {1, 2}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x21c, 1, {7, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},     {0xb4, 1, {8, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},
    {0x64, 1, {9, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},      {0x168, 2, {0, 0xa}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},
    {0x168, 2, {0, 0xb}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x58},
    {0x212, 2, {0xc, 0xd}, {4, 6}, {1, 1}, 0, {0, 0}, 0x63}, {0x64, 1, {2, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x1e0, 1, {0xe, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x56},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x258, 1, {0xf, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},   {0x12c, 1, {0x10, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x320, 1, {0x11, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x5a},  {0x1e0, 1, {0x12, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x168, 1, {0x13, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},  {0x1e0, 1, {0x14, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54}};
struct CookingState *gPeelEggCooking;
struct PeelEggCrumb gPeelEggCrumbs[0x10];
struct PeelEggSpriteList gPeelEggSprites;
struct PictureFiles gPeelEggSp00Files;

u8 gSliceUpBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct PeelEggPosition gPeelEggPiecePositions[8] = {{0, -53},    {-13, 0},    {-27, -19}, {5, -24},
                                                    {0x1d, -11}, {-11, 0x1f}, {8, 0x14},  {0x1d, 0x22}};
struct Unk0203aa48Y gPeelEggSpotPositions[9] = {{-14, -41},  {0xf, -37}, {-15, -22},   {-30, 0},   {3, -4},
                                                {-11, 0x19}, {0x13, -7}, {0x1f, 0x15}, {0xb, 0x2d}};
struct PeelEggPieceSpots gPeelEggPieceSpots[8] = {{{0, 1, -1, 0, 0}}, {{2, 3, 4, 5, -1}}, {{0, 2, 3, -1, 0}},
                                                  {{0, 1, 2, 4, 6}},  {{1, 6, 7, -1, 0}}, {{3, 5, 8, -1, 0}},
                                                  {{4, 5, 6, 7, 8}},  {{7, 8, -1, 0, 0}}};
struct PictureFiles gSliceUpIc00Files;
struct PictureFiles gSliceUpMainFontFiles;
struct PictureFiles gSliceUpFontFiles;

void PeelEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPeelEggSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelEggStartRound(void) {
    struct PeelEggWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    MemsetWrapper(work->mTapCounts, 0, 0x12);
    MemsetWrapper(work->mPeeled, 0, 0x10);
    work->mUpdateCallback = PeelEggPlay;
}

void NopPeelEggRound(void) {}

void PeelEggCreatePictures(void) {
    s32 i;

    GetCurrentTask();
    gPeelEggSprites.mBaseSprite = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggSp00Files, 0, -1, 0);
    PlacePicture(gPeelEggSprites.mBaseSprite, 0x80, 0x60, 0xa);
    for (i = 0; i < 8; i++) {
        gPeelEggSprites.mSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggSp00Files, i + 1, -1, 0);
        PlacePicture(gPeelEggSprites.mSprites[i], gPeelEggPiecePositions[i].mX + 0x80,
                     gPeelEggPiecePositions[i].mY + 0x60, 9);
    }
    for (i = 0; i < 9; i++) {
        gPeelEggSprites.mSprites[i + 8] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggSp00Files, i * 3 + 0xa, -1, 0);
        PlacePicture(gPeelEggSprites.mSprites[i + 8], gPeelEggSpotPositions[i].mX + 0x80,
                     gPeelEggSpotPositions[i].mY + 0x60, 8);
    }
}

static inline u16 SliceUpRandomBelow(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void PeelEggPlay(void) {
    struct PeelEggWork *work;
    s32 i;
    s32 j;
    BOOL allDone;
    struct Unk0203a624Z *task;

    work = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP ||
        (gPeelEggCooking->mCookMode != 4 && work->mDoneCount >= work->mRoundCount)) {
        PeelEggSetResult();
        return;
    }
    for (i = 0; i < 9; i++) {
        if (IsPicturePressed(gPeelEggSprites.mSprites[i + 8], 0) != 0 && work->mTapCounts[i] < 3) {
            work->mTapCounts[i]++;
            if (work->mTapCounts[i] < 3) {
                SetPictureCell(gPeelEggSprites.mSprites[i + 8], i * 3 + 0xa + work->mTapCounts[i]);
            } else {
                gPeelEggSprites.mSprites[i + 8]->mX = -0x32;
            }
            PlaySoundEffect(0x6e);
            return;
        }
    }
    if ((work->mFlags & 1) == 0) {
        for (i = 0; i < 8; i++) {
            if (IsPicturePressed(gPeelEggSprites.mSprites[i], 0) != 0 && work->mPeeled[i] == FALSE) {
                allDone = TRUE;
                for (j = 0; j < 5; j++) {
                    if (gPeelEggPieceSpots[i].mSpots[j] == -1) {
                        break;
                    }
                    if (work->mTapCounts[gPeelEggPieceSpots[i].mSpots[j]] < 3) {
                        allDone = FALSE;
                        break;
                    }
                }
                if (allDone == TRUE) {
                    gPeelEggSprites.mSprites[i]->mPriority = 6;
                    work->mPieceIndex = i;
                    work->mPeeled[work->mPieceIndex] = TRUE;
                    task = (struct Unk0203a624Z *) AddTask(PeelEggDropPiece, 0x15);
                    task->mSpeed = 6;
                    task->mPieceIndex = work->mPieceIndex;
                    PlaySoundEffect(0x6f);
                    for (j = 0; j < 2; j++) {
                        PlacePicture(gPeelEggSprites.mSprites[j + 0x11 + i * 2],
                                     gPeelEggPiecePositions[i].mX + 0x76 + SliceUpRandomBelow(0x14),
                                     gPeelEggPiecePositions[i].mY + 0x56 + SliceUpRandomBelow(0x14), 3);
                        gPeelEggCrumbs[i * 2 + j].mFalling = TRUE;
                        gPeelEggCrumbs[i * 2 + j].mSpeed = SliceUpRandomBelow(2) + 2;
                    }
                    break;
                }
            }
        }
    }
    PeelEggUpdateCrumbs();
    allDone = TRUE;
    for (j = 0; j < 8; j++) {
        if (work->mPeeled[j] == FALSE) {
            allDone = FALSE;
        }
    }
    if (allDone == TRUE) {
        work->mUpdateCallback = PeelEggNextRound;
    }
}

void PeelEggUpdateCrumbs(void) {
    s32 i;
    s32 slot;
    struct Picture *sprite;
    struct Picture *moved;

    GetCurrentTask();
    for (i = 0; i < 0x10; i++) {
        if (gPeelEggCrumbs[i].mFalling == TRUE) {
            slot = i + 0x11;
            sprite = gPeelEggSprites.mSprites[slot];
            sprite->mY = sprite->mY + gPeelEggCrumbs[i].mSpeed;
            moved = gPeelEggSprites.mSprites[slot];
            if (moved->mY >= 0xc0) {
                moved->mY = 0xfa;
                gPeelEggCrumbs[i].mFalling = FALSE;
            }
        }
    }
}

void PeelEggDropPiece(void) {
    struct Unk0203a624Z *work;
    struct Picture *sprite;
    struct Picture *moved;

    work = GetCurrentTask();
    sprite = gPeelEggSprites.mSprites[work->mPieceIndex];
    sprite->mY = sprite->mY + work->mSpeed;
    moved = gPeelEggSprites.mSprites[work->mPieceIndex];
    if (moved->mY >= 0xc0) {
        moved->mY = 0xfa;
        work->mRemoveRequested = TRUE;
    }
}

void PeelEggNextRound(void) {
    struct PeelEggWork *work;
    s32 i;

    work = GetCurrentTask();
    PeelEggUpdateCrumbs();
    gPeelEggSprites.mBaseSprite->mY -= 4;
    if (gPeelEggSprites.mBaseSprite->mY >= -0x3c) {
        return;
    }
    if (gPeelEggSprites.mBaseSprite != NULL) {
        FreePictureAndClearPointer(&gPeelEggSprites.mBaseSprite);
    }
    for (i = 0; i < 8; i++) {
        if (gPeelEggSprites.mSprites[i] != NULL) {
            FreePictureAndClearPointer(&gPeelEggSprites.mSprites[i]);
        }
    }
    for (i = 0; i < 9; i++) {
        if (gPeelEggSprites.mSprites[i + 8] != NULL) {
            FreePictureAndClearPointer(&gPeelEggSprites.mSprites[i + 8]);
        }
    }
    work->mDoneCount++;
    IncrementPieceCounter();
    NopPeelEggRound();
    if (gPeelEggCooking->mCookMode == 4 || work->mDoneCount < work->mRoundCount) {
        PeelEggCreatePictures();
    }
    work->mUpdateCallback = PeelEggStartRound;
}

void PeelEggSetResult(void) {
    struct PeelEggWork *work;
    s32 doneCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    doneCount = work->mDoneCount;
    result = doneCount >= work->mRoundCount ? 0 : doneCount > 1 ? 1 : 2;
    cooking = gPeelEggCooking;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mPoints = doneCount;
        gPeelEggCooking->mStage.mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelEggWaitEnd;
}

void PeelEggWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    PeelEggUpdateCrumbs();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SliceUpInit(void) {
    s32 variant;
    s32 i;
    s16 clockFrames;
    struct SliceUpWork *work;
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    clockFrames = 0;
    variant = GetCooking()->mUnk_14;
    if (variant >= 0x11) {
        variant = 0x10;
    }
    gSliceUpVariant = variant;
    gSliceUpChoices.mCount = gSliceUpChoiceTable[gSliceUpVariant].mCount;
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        gSliceUpChoices.mItemIndices[i] = gSliceUpChoiceTable[gSliceUpVariant].mItemIndices[i];
        if (gSliceUpChoices.mItemIndices[i] == 0 || gSliceUpChoices.mItemIndices[i] == 3) {
            gSliceUpChoices.mItemIndices[i] += SliceUpRandomBelow(3);
        }
        if (gSliceUpChoices.mItemIndices[i] == 7 || gSliceUpChoices.mItemIndices[i] == 9) {
            gSliceUpChoices.mItemIndices[i] += SliceUpRandomBelow(2);
        }
        clockFrames += gSliceUpItems[gSliceUpChoices.mItemIndices[i]].mClockFrameCount;
    }
    SliceUpLoadScreen();
    SliceUpLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(clockFrames);
    RequestNextScene(NULL);
    work = (struct SliceUpWork *) AddTask(SliceUpWaitStart, 0x10);
    work->mPatternIndex = 0;
    work->mDoneCount = 0;
    work->mChoiceIndex = -1;
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = SliceUpExit;
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        ShowButton(i, &gSliceUpIc00Files, gSliceUpButtonPositions[i].mX, gSliceUpButtonPositions[i].mY,
                   gSliceUpChoices.mItemIndices[i] + 0x1d);
    }
    PrintStepTitle(&gSliceUpFontFiles);
    SetDisplaysOn(TRUE);
}

void SliceUpWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SliceUpWaitChoice;
}

void SliceUpExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x1b; i++) {
        gSliceUpSprites[i] = NULL;
    }
    SliceUpRelease();
}

s32 SliceUpLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, gSliceUpBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SliceUpLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG014_ic00.NCBR", "data/tonaki/obj/MG014_ic00.NCER", "data/tonaki/obj/MG014_ic00.NANR",
          "data/tonaki/obj/MG014_ic00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gSliceUpSp00Files);
    LoadPictureFiles(&pictureNames[1], &gSliceUpIc00Files);
    LoadPictureFiles(&pictureNames[2], &gSliceUpMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gSliceUpFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceUpRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSliceUpSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void SliceUpWaitChoice(void) {
    struct SliceUpWork *work;
    s32 touched;
    s32 i;

    work = GetCurrentTask();
    GetTouch();
    touched = GetAndClosePressedButton();
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        if (i == touched) {
            work->mChoiceIndex = i;
            PlaySoundEffect(0xc);
            gSliceUpItem = &gSliceUpItems[gSliceUpChoices.mItemIndices[i]];
            SliceUpLoadItem();
            work->mUpdateCallback = SliceUpStartPattern;
            return;
        }
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SliceUpTimeUp();
}
