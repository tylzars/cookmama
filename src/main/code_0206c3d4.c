#include "main/code_0206c3d4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0206b714.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gRollSushiSp00Files;

u8 gMeterPaletteName[32] = "data/com/obj/MG012_up00.NCLR";
struct PictureFiles gRollSushiSp10Files;
struct PictureFiles gRollSushiSp11Files;
struct PictureFiles gRollSushiKspFiles;
struct PictureFiles gRollSushiFontFiles;
struct MeterWork *gMeterWork;
struct PictureFiles gMeterFiles;

// A meter whose bar fills as the value nears the goal; it eases one pixel a frame.
void ShowMeter(void *value, s32 goal) {
    ShowMeterEx(value, goal, FALSE);
}

void ShowMeterEx(s32 *value, s32 goal, BOOL immediate) {
    struct MeterWork *work;

    LoadMeter();
    work = (struct MeterWork *) AddTask(MeterStart, 0x10);
    gMeterWork = work;
    work->mValuePtr = value;
    gMeterWork->mGoal = goal;
    gMeterWork->mImmediate = immediate;
    gMeterWork->mExitCallback = MeterExit;
}

void MeterExit(void) {
    gMeterWork = NULL;
    FreeAllPictures();
    ReleaseMeter();
}

void LoadMeter(void) {
    struct PictureFileNames names = {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER"}};

    LoadPictureFiles(&names, &gMeterFiles);
    LoadPaletteRange(1, 2, 0, 3, gMeterPaletteName);
}

void ReleaseMeter(void) {
    ReleasePictureFiles(&gMeterFiles);
}

void MeterStart(void) {
    CreateMeterPictures();
    gMeterWork->mUpdateCallback = AdvanceMeter;
}

struct Picture *CreateMeterPictures(void) {
    struct Picture *backPicture;
    struct Picture *frontPicture;
    s32 i;
    s32 noAnim;
    struct Picture *barPicture;

    backPicture = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 2;
    frontPicture = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 1, -1, 0);
    i = 0;
    frontPicture->mX = 0x80;
    frontPicture->mY = 0x60;
    frontPicture->mPriority = i;
    noAnim = -1;
    do {
        gMeterWork->mBarPictures[i] = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 7, noAnim, 0);
        gMeterWork->mBarPictures[i]->mX = 8;
        gMeterWork->mBarPictures[i]->mY = 0x60;
        barPicture = gMeterWork->mBarPictures[i];
        i++;
        barPicture->mPriority = 1;
    } while (i < 3);
    return barPicture;
}

void AdvanceMeter(void) {
    struct MeterWork *work;
    s32 width;
    s32 shown;
    s32 upperWidth;
    s32 i;
    struct MeterWork *current;
    s32 barWidth;
    struct Picture *bar;

    work = gMeterWork;
    width = *work->mValuePtr * 0xf0 / work->mGoal;
    if (width == 0) {
        return;
    }
    if (work->mImmediate != FALSE) {
        work->mShownWidth = width;
    } else {
        shown = work->mShownWidth;
        upperWidth = width + 1;
        if (shown < upperWidth) {
            work->mShownWidth = shown + 1;
        } else if (shown > upperWidth) {
            work->mShownWidth = shown - 1;
        } else {
            work->mShownWidth = width;
        }
    }
    for (i = 0; i < 3; i++) {
        current = gMeterWork;
        barWidth = current->mShownWidth - i * 0x60;
        if (barWidth <= 0) {
            return;
        }
        bar = current->mBarPictures[i];
        bar->mX = barWidth + 8;
    }
}

BOOL IsMeterCaughtUp(void) {
    struct MeterWork *work;

    work = gMeterWork;
    return work->mShownWidth == *work->mValuePtr * 0xf0 / work->mGoal;
}

void RollSushiInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gRollSushiNextScene = NULL;
    RollSushiLoadScreen();
    RollSushiLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(RollSushiStart, 0x10);
    task->mUnk_00 = RollSushiUpdate;
    task->mUnk_14 = RollSushiExit;
    SetDisplaysOn(1);
}

void RollSushiUpdate(void) {
    struct Unk0202f834Z *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gRollSushiNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gRollSushiNextScene = NULL;
    }
}

void RollSushiExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RollSushiRelease();
}

s32 RollSushiLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void RollSushiLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/yama/sp/MG069_sp10.NCBR", "data/yama/sp/MG069_sp10.NCER", 0, "data/yama/sp/MG069_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG069_sp11.NCBR", "data/yama/sp/MG069_sp11.NCER", "data/yama/sp/MG069_sp11.NANR",
          "data/yama/sp/MG069_sp11.NCLR"}},
        {{0, 0, "data/yama/sp/MG069_sp00.NCBR", "data/yama/sp/MG069_sp00.NCER", "data/yama/sp/MG069_sp00.NANR",
          "data/yama/sp/MG069_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}}};

    LoadPictureFiles(&names[0], &gRollSushiSp10Files);
    LoadPictureFiles(&names[1], &gRollSushiSp11Files);
    LoadPictureFiles(&names[2], &gRollSushiSp00Files);
    LoadPictureFiles(&names[3], &gRollSushiKspFiles);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gRollSushiFontFiles);
}

void RollSushiRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRollSushiSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void RollSushiStart(void) {
    struct RollSushiStartView *work;

    work = GetCurrentTask();
    PrintStepTitle(&gRollSushiFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    ShowPieceCounter(0x45, 6);
    RollSushiCreatePictures();
    work->mGuideTask = AddTask(RollSushiGuideInit, 0x11);
    work->mUpdateCallback = RollSushiWaitStart;
}

void RollSushiCreatePictures(void) {
    struct Unk0206c5e8W *work;
    struct Picture *picture;
    struct Task *item;
    s32 i;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp00Files, 0, -1, 0);
    picture->mX = 0x30;
    picture->mY = 0x60;
    picture->mPriority = 0x32;
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp10Files, 6, -1, 0);
    picture->mX = 0x38;
    picture->mY = 0x68;
    picture->mPriority = 0x28;
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiKspFiles, 0, -1, 0);
    picture->mX = 0xc0;
    picture->mY = 0x30;
    picture->mPriority = 0x32;
    for (i = 0; i < 2; i++) {
        picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiKspFiles, 3, -1, 0);
        picture->mX = 0xe0 - i * 0x40;
        picture->mY = 0x90;
        picture->mPriority = 0x32;
    }
    for (i = 0; i < 4; i++) {
        work->mUnk_20[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp11Files, 0, -1, 0);
        work->mUnk_20[i]->mX = 0x80;
        work->mUnk_20[i]->mY = 0x48;
        work->mUnk_20[i]->mPriority = i < 2 ? 0xb - i : 0x1e;
        work->mUnk_20[i]->mAlpha = 0;
    }
    work->mUnk_20[4] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp11Files, 0x20, -1, 0);
    work->mUnk_20[4]->mX = 0x80;
    work->mUnk_20[4]->mY = 0x48;
    work->mUnk_20[4]->mPriority = 0x15;
    work->mUnk_20[4]->mAlpha = 0;
    work->mUnk_20[5] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp10Files, 1, -1, 0);
    work->mUnk_20[5]->mX = 0x80;
    work->mUnk_20[5]->mY = 0x38;
    work->mUnk_20[5]->mPriority = 0x14;
    work->mUnk_20[5]->mAlpha = 0;
    for (i = 0; i < 2; i++) {
        work->mUnk_20[i + 6] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiSp00Files, 0, 2, 0);
        work->mUnk_20[i + 6]->mPriority = 0xa;
        work->mUnk_20[i + 6]->mAlpha = 0;
    }
    for (i = 0; i < 6; i++) {
        item = AddTask(RollSushiItemInit, 0x11);
        item->mUnk_20 = work;
        item->mUnk_24 = i;
        item->mUnk_28 = ROLL_SUSHI_KIND_SEAWEED;
        item = AddTask(RollSushiItemInit, 0x11);
        item->mUnk_20 = work;
        item->mUnk_24 = i;
        item->mUnk_28 = ROLL_SUSHI_KIND_FIRST_FILLING;
        item = AddTask(RollSushiItemInit, 0x11);
        item->mUnk_20 = work;
        item->mUnk_24 = i;
        item->mUnk_28 = ROLL_SUSHI_KIND_SECOND_FILLING;
    }
}

void RollSushiItemInit(void) {
    void *item = GetCurrentTask();
    s32 cells;
    s32 kind;
    s32 ringAngleX;
    s32 ringX;
    s32 ringAngleY;
    s32 ringY;
    s32 columnIndex;
    s32 rowIndex;
    s32 itemCells[3] = {0, 4, 1};

    cells = (s32) itemCells;
    *(s32 *) ((u8 *) item + 0x1c) =
        (s32) CreatePicture(PICTURE_KIND_3D_CELL, (void *) ((s32) &gRollSushiSp10Files),
                            *(s32 *) ((u8 *) cells + (*(s32 *) ((u8 *) item + 0x28) - 1 << 2)), -1, 0);
    kind = *(s32 *) ((u8 *) item + 0x28);
    switch (kind) {
        case ROLL_SUSHI_KIND_SEAWEED:
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 6) = (*(s32 *) ((u8 *) item + 0x24) << 1) + 0xc0;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 8) = 0x30;
            break;
        case ROLL_SUSHI_KIND_FIRST_FILLING:
            ringAngleX = *(s32 *) ((u8 *) item + 0x24) << 0x10;
            ringX = *(s16 *) ((u8 *) data_0207c53c + (ringAngleX / 6 >> 4 << 2)) << 3;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 6) = ringX / 0x1000 + 0xa0;
            ringAngleY = *(s32 *) ((u8 *) item + 0x24) << 0x10;
            ringY = *(s16 *) ((u8 *) data_0207c53c + ((ringAngleY / 6 >> 4 << 1) + 1 << 1)) << 3;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 8) = 0x90 - ringY / 0x1000;
            break;
        case ROLL_SUSHI_KIND_SECOND_FILLING:
            columnIndex = *(s32 *) ((u8 *) item + 0x24);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 6) = (columnIndex % 3 << 4) + 0xd0;
            rowIndex = *(s32 *) ((u8 *) item + 0x24);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 8) = (rowIndex / 3 << 5) + 0x80;
            break;
    }
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) item + 0x1c) + 0xa) = *(s32 *) ((u8 *) item + 0x24) + 0x28;
    *(s32 *) ((u8 *) item) = (s32) AdvanceRollSushiItem;
}

void AdvanceRollSushiItem(void) {
    struct RollSushiItemWork *work;
    s32 kind;
    struct RollSushiPickView *rollWork;

    work = GetCurrentTask();
    kind = work->mKind;
    if ((u32) (kind - ROLL_SUSHI_KIND_FIRST_FILLING) <= 1) {
        rollWork = work->mRollWork;
// Either filling kind may be pressed while the first one is due.
        if (rollWork->mWantedKind != ROLL_SUSHI_KIND_FIRST_FILLING) {
            return;
        }
    } else {
        rollWork = work->mRollWork;
        if (rollWork->mWantedKind != kind) {
            return;
        }
    }
    if (rollWork->mPickedKind != 0) {
        return;
    }
    if (IsPicturePressed(work->mPicture, 0) == 0) {
        return;
    }
    work->mRollWork->mPickedKind = work->mKind;
    FreePictureAndClearPointer((&work->mPicture));
    work->mRemoveRequested = 1;
}
