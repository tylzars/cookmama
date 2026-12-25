#include "main/code_02048c94.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_02048438.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"
#include "main/code_02049618.h"

struct PictureFiles gFryDumplingMainFontFiles;
struct PictureFiles gFryDumplingFontFiles;

struct SandwichPictures gSandwichPictures;

void AdvanceSandwichDrop(void) {
    struct Unk02049594Z *drop;
    struct Picture *layer;
    s16 *droppingCount;
    s32 *flags;

    drop = GetCurrentTask();
    layer = gSandwichPictures.mLayerPictures[drop->mLayerIndex];
    layer->mY = layer->mY + 3;
    if (gSandwichPictures.mLayerPictures[drop->mLayerIndex]->mY < drop->mTargetY) {
        return;
    }
    droppingCount = drop->mDroppingCount;
    *droppingCount = *droppingCount - 1;
    flags = drop->mFlags;
    *flags = *flags | SANDWICH_FLAG_LANDED;
    gSandwichPictures.mLayerPictures[drop->mLayerIndex]->mY = drop->mTargetY;
    drop->mRemoveRequested = TRUE;
}

void SandwichWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void SandwichReleaseFixings(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&gSandwichSp10Files);
}

void FryDumplingInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    FryDumplingLoadScreen();
    FryDumplingLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(FryDumplingStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = FryDumplingExit;
    SetDisplaysOn(1);
}

void FryDumplingExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x40; i++) {
        gFryDumplingPictures[i] = NULL;
    }
    FryDumplingRelease();
}

s32 FryDumplingLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void FryDumplingLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/tonaki/obj/MG062_sp00.NCBR", "data/tonaki/obj/MG062_sp00.NCER", "data/tonaki/obj/MG062_sp00.NANR",
          "data/tonaki/obj/MG062_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG062_sp10.NCBR", "data/tonaki/obj/MG062_sp10.NCER", "data/tonaki/obj/MG062_sp10.NANR",
          "data/tonaki/obj/MG062_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gFryDumplingSp00Files);
    LoadPictureFiles(&fileNames[1], &gFryDumplingSp10Files);
    LoadPictureFiles(&fileNames[2], &gFryDumplingMainFontFiles);
    LoadPictureFiles(&fileNames[3], &gFryDumplingFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void FryDumplingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gFryDumplingSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void FryDumplingStart(void) {
    struct Unk020492e4Z *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mSoundTimer = 0;
    work->mPourIndex = 0;
    work->mTakenCount = 0;
    work->mTurnedCount = 0;
    FryDumplingPrintTitle();
    FryDumplingCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0xa8c);
    ShowPieceCounter(0x3e, 0xe);
    work->mUpdateCallback = FryDumplingWaitStart;
}

void FryDumplingWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x27);
    AddTask(AdvanceFryDumplingEffects, 0x15);
    *updateSlot = FryDumplingPlayStartPour;
}

s32 FryDumplingPrintTitle(void) {
    return PrintStepTitle(&gFryDumplingFontFiles);
}

void FryDumplingCreatePictures(void) {
    s32 i;
    struct RandomState *random;
    u16 randomX;
    struct RandomState *randomY;

    GetCurrentTask();
    gFryDumplingPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp00Files, 0, -1, 0);
    PlacePicture(gFryDumplingPictures[0], 0x80, 0x60, 0x14);
    for (i = 0; i < 6; i++) {
        gFryDumplingPictures[i + 0x3a] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp00Files, -1, 1, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        randomX = (u32) ((random->mValue >> 0x10) * 0xa0) >> 0x10;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        PlacePicture(gFryDumplingPictures[i + 0x3a], (s16) (randomX + 0x30),
                     (s16) ((u16) ((u32) ((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
    }
    for (i = 0; i < 3; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xa3 - i * 0x23), 0x38,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xa3 - i * 0x23), 0x38,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 3; i < 7; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xb4 - (i - 3) * 0x23), 0x48,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xb4 - (i - 3) * 0x23), 0x48,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 7; i < 0xb; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xb4 - (i - 7) * 0x23), 0x60,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xb4 - (i - 7) * 0x23), 0x60,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 0xb; i < 0xe; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xa3 - (i - 0xb) * 0x23), 0x70,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xa3 - (i - 0xb) * 0x23), 0x70,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    gFryDumplingPictures[0x39] =
        CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 8, -1, PICTURE_CELL_BOUNDS);
    PlacePicture(gFryDumplingPictures[0x39], 0xbc, 0x51, 2);
    for (i = 0; i < 0xe; i++) {
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], gFryDumplingPictures[i + 0x2b]->mX,
                     gFryDumplingPictures[i + 0x2b]->mY, (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
        gFryDumplingPictures[i + 0xf] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp10Files, 0xe, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX, -0x32,
                     (s16) (gFryDumplingPictures[0x1d]->mPriority - 2));
    }
    gFryDumplingPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingSp00Files, -1, 0, PICTURE_ROTATED);
    PlacePicture(gFryDumplingPictures[1], gFryDumplingPictures[0x39]->mX, (s16) (gFryDumplingPictures[0x39]->mY - 0x28),
                 1);
    gFryDumplingPictures[1]->mAngle = 0xbfff;
}
