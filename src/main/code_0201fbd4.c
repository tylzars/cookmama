#include "main/code_0201fbd4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201f504.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053788.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*gSeparateStockNextScene)();
s32 gSeparateStockRemaining;
s32 gSeparateStockScore;
s32 gSeparateStockPictureShown[10];
struct PictureFiles gSeparateStockFiles[1];

struct PictureFiles gSeparateStockSp00Files;
struct PictureFiles gSeparateStockYaji00Files;
struct PictureFiles gSeparateStockFontFiles;

void SeparateStockInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gSeparateStockRunning = TRUE;
    gSeparateStockNextScene = NULL;
    gSeparateStockRemaining = 0x2710;
    gSeparateStockScore = 0;
    SeparateStockInitDisplay();
    SeparateStockLoadBg();
    SeparateStockLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(AdvanceSeparateStock, 0x10);
    task->mUnk_00 = SeparateStockUpdate;
    task->mUnk_14 = SeparateStockExit;
    SetDisplaysOn(1);
}

void SeparateStockUpdate(void) {
    struct Unk02008cf8B *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSeparateStockNextScene;
    if (nextScene != NULL) {
        task->mUnk_1c = nextScene;
        task->mUnk_00 = FadeOutToNextScene;
    }
}

void SeparateStockExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gSeparateStockFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 5);
}

s32 SeparateStockInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SeparateStockLoadBg(void) {
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
}

void SeparateStockLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[5] = {
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", "data/com/obj/MG_c_ksp00.NANR",
          "data/com/obj/MG_c_ksp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp00.NCBR", "data/is/game/obj/MG028_sp00.NCER",
          "data/is/game/obj/MG028_sp00.NANR", "data/is/game/obj/MG028_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp10.NCBR", "data/is/game/obj/MG028_sp10.NCER",
          "data/is/game/obj/MG028_sp10.NANR", "data/is/game/obj/MG028_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER", "data/com/obj/MG_yaji00.NANR",
          "data/com/obj/MG_yaji00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    CreateCookUPictures(0);
    ShowMeter(&gSeparateStockScore, 0x2710);
    for (fileIndex = 0; fileIndex < 5; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gSeparateStockFiles[fileIndex]);
    }
    LoadFontPalette(3);
}

void AdvanceSeparateStock(void) {
    struct PourWork *work;
    s32 state;
    s32 grade;
    s32 score;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    switch (state) {
        case 0:
            MemsetWrapper(gSeparateStockPictureShown, 0, 0x28);
            CreateSeparateStockPictures(work);
            PrintStepTitle(&gSeparateStockFontFiles);
            StartSeparateStockControl();
            AddTask(InitClock, 0x15);
            SetClockFrameCount(0x474);
            work->mState = work->mState + 1;
            break;
        case 1:
            if (IsIntroPlaying() != FALSE) {
                return;
            }
            SetClockState(CLOCK_RUNNING);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (gSeparateStockRunning == FALSE) {
                work->mState = state + 1;
            }
            break;
        case 3:
            SetClockState(CLOCK_STOPPED);
            grade = 0;
            score = gSeparateStockScore;
            if (score < 7500.0) {
                grade = 2;
            } else if (score < 9500.0) {
                grade = 1;
            }
            RecordStepResult(grade);
            work->mState = work->mState + 1;
            break;
        case 4:
            if (GetStepStatus() == 3) {
                gSeparateStockNextScene = AdvanceCooking;
                work->mState = 0x63;
            }
            break;
    }
}

void CreateSeparateStockPictures(struct PourWork *work) {
    work->mKsp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, gSeparateStockFiles, 2, -1, 0);
    PlacePicture(work->mKsp00Picture, 0x80, 0x60, 0x1e);
    work->mSp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockSp00Files, 0, -1, 0);
    PlacePicture(work->mSp00Picture, 0x80, 0x60, 0x14);
    work->mYaji00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockYaji00Files, -1, 2, 0);
    PlacePicture(work->mYaji00Picture, 0xe0, 0x54, 0xa);
}

void StartSeparateStockControl(void) {
    GetCooking();
    AddTask(AdvanceSeparateStockControl, 0x10);
}
