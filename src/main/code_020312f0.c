#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_0203089c.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct PictureFiles gPanFryRollEggSp10Files;
struct PictureFiles gPanFryRollEggSp00Files;
struct PictureFiles gPanFryRollEggUpFiles;

u8 gPanFryRollEggBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gPanFryRollEggKspFiles;
struct PictureFiles gPanFryRollEggMainFontFiles;
struct PictureFiles gPanFryRollEggFontFiles;

void AdvanceTenderizeHit(void) {
    struct TenderizeHitWork *work;
    s32 frames;
    s32 dropSlot;
    s32 i;

    work = GetCurrentTask();
    dropSlot = work->mDropIndex + 0x32;
    work->mHitFrames = work->mHitFrames + 1;
    frames = work->mHitFrames;
    if (frames <= 8) {
        return;
    }
    if (gTenderizeVariants[gTenderizeVariant].mSquashes == 1) {
        if (frames < 0xd) {
            gTenderizePictures.mMeatPicture->mScaleX += 0x64;
            gTenderizePictures.mMeatPicture->mScaleY += 0x64;
            for (i = 0; i < 0x1a; i++) {
                gTenderizePictures.mPictures[i]->mScaleX += 0x190;
                gTenderizePictures.mPictures[i]->mScaleY += 0x190;
            }
        } else if (frames < 0x11) {
            gTenderizePictures.mMeatPicture->mScaleX -= 0x64;
            gTenderizePictures.mMeatPicture->mScaleY -= 0x64;
            for (i = 0; i < 0x1a; i++) {
                gTenderizePictures.mPictures[i]->mScaleX -= 0x190;
                gTenderizePictures.mPictures[i]->mScaleY -= 0x190;
            }
        }
    }
    if (work->mHitFrames < 0x11) {
        return;
    }
    if (gTenderizePictures.mPictures[work->mSpotIndex]->mAlpha == 0) {
        *work->mProgress += 0x19;
    } else {
        *work->mProgress += 1;
    }
    gTenderizePictures.mPictures[work->mSpotIndex]->mAlpha = 0x14;
    gTenderizeTimers[work->mSpotIndex] = 0x10;
    for (i = 0; i < 0x1a; i++) {
        if (gTenderizeTimers[i] > 0) {
            gTenderizeTimers[i]--;
            if (gTenderizeTimers[i] == 0) {
                gTenderizePictures.mPictures[i]->mAlpha = 0;
            }
        }
    }
    if (*work->mProgress > work->mGoal) {
        *work->mProgress = work->mGoal;
    }
    FreePictureAndClearPointer(&gTenderizePictures.mPictures[dropSlot]);
    *work->mDropCount -= 1;
    work->mRemoveRequested = TRUE;
}

void TenderizeWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void PanFryRollEggInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    PanFryRollEggLoadScreen();
    PanFryRollEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(PanFryRollEggStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PanFryRollEggExit;
    SetDisplaysOn(1);
}

void PanFryRollEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x43; i++) {
        gPanFryRollEggPictures.mPictures[i] = NULL;
    }
    ReleaseCaption();
    PanFryRollEggRelease();
}

s32 PanFryRollEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, gPanFryRollEggBgPaletteName);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PanFryRollEggLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG023_sp10.NCBR", "data/tonaki/obj/MG023_sp10.NCER", "data/tonaki/obj/MG023_sp10.NANR",
          "data/tonaki/obj/MG023_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&names[0], &gPanFryRollEggKspFiles);
    LoadPictureFiles(&names[1], &gPanFryRollEggSp10Files);
    LoadPictureFiles(&names[2], &gPanFryRollEggSp00Files);
    LoadPictureFiles(&names[4], &gPanFryRollEggMainFontFiles);
    LoadPictureFiles(&names[5], &gPanFryRollEggFontFiles);
    LoadPictureFiles(&names[3], &gPanFryRollEggUpFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryRollEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPanFryRollEggKspFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void PanFryRollEggStart(void) {
    struct PanFryRollEggStartWork *work;
    s32 zero;
    s32 i;

    work = GetCurrentTask();
    PanFryRollEggPrintTitleAndPictures();
    PanFryRollEggCreatePictures();
    CreateCaption(&gPanFryRollEggKspFiles, &gPanFryRollEggFontFiles);
    zero = 0;
    work->mFlags = zero;
    work->mNoteFrames = zero;
    work->mHeatLevel = 2;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = zero;
    work->mNoteCount = 7;
    work->mFirstNoteIndex = zero;
    work->mSpeed = 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryRollEggNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryRollEggWaitStart;
}

void PanFryRollEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x35);
    *updateCallback = PanFryRollEggPlay;
}

void PanFryRollEggPrintTitleAndPictures(void) {
    void *cookFiles;
    struct Picture *backPicture;
    struct Picture *frontPicture;
    struct Picture *markPicture;
    struct Picture *judgePicture;

    cookFiles = GetCookUFiles();
    PrintStepTitle(&gPanFryRollEggFontFiles);
    backPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggUpFiles, 0, -1, 0);
    gPanFryRollEggPictures.mPictures[0x2c] = backPicture;
    PlacePicture(backPicture, 0x80, 0x60, 2);
    frontPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggUpFiles, 1, -1, 0);
    gPanFryRollEggPictures.mPictures[0x2d] = frontPicture;
    PlacePicture(frontPicture, 0x80, 0x60, 0);
    markPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggUpFiles, -1, 0, 0);
    gPanFryRollEggPictures.mPictures[3] = markPicture;
    PlacePicture(markPicture, 0x28, 0x91, 0);
    judgePicture = CreatePicture(PICTURE_KIND_SUB, cookFiles, 0x11, -1, 0);
    gPanFryRollEggPictures.mPictures[2] = judgePicture;
    PlacePicture(judgePicture, 0x14, 0xa8, 0);
}

void PanFryRollEggCreatePictures(void) {
    struct Picture *eggPicture;
    struct Picture *panBackPicture;
    struct Picture *panFrontPicture;
    s32 i;
    s32 slot;
    struct Picture *dropPicture;
    struct Picture *eggForPriority;
    struct Picture *trackPicture;
    struct Picture *knobPicture;
    struct Picture *wrongHeatPicture;
    struct Picture *heatLowerLeft;
    struct Picture *heatLowerRight;
    struct Picture *heatOuterLeft;
    struct Picture *heatOuterRight;
    struct Picture *heatUpperLeft;
    struct Picture *heatUpperRight;
    struct Picture *heatMiddleLeft;
    struct Picture *heatMiddleRight;

    eggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp10Files, 1, -1, PICTURE_SCALED);
    gPanFryRollEggPictures.mPictures[0] = eggPicture;
    PlacePicture(eggPicture, 0x80, -0x32, 3);
    gPanFryRollEggPictures.mPictures[0]->mScaleX = 0x800;
    panBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp00Files, 6, -1, 0);
    gPanFryRollEggPictures.mPictures[0x34] = panBackPicture;
    PlacePicture(panBackPicture, 0x81, 0x47, 0xa);
    panFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp00Files, 7, -1, 0);
    gPanFryRollEggPictures.mPictures[1] = panFrontPicture;
    PlacePicture(panFrontPicture, 0x81, 0x47, 9);
    for (i = 0; i < 6; i++) {
        slot = i + 0x2e;
        gPanFryRollEggPictures.mPictures[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 6, 0);
        PlacePicture(gPanFryRollEggPictures.mPictures[slot], -0x32, 0x47, 1);
    }
    dropPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp00Files, 3, -1, 0);
    eggForPriority = gPanFryRollEggPictures.mPictures[0];
    gPanFryRollEggPictures.mPictures[0x40] = dropPicture;
    PlacePicture(dropPicture, 0x80, -0x32, (s16) (eggForPriority->mPriority - 1));
    trackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, 1, -1, 0);
    gPanFryRollEggPictures.mPictures[0x3e] = trackPicture;
    PlacePicture(trackPicture, 0xb4, 0xb3, 3);
    knobPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, 0, -1, 0);
    gPanFryRollEggPictures.mPictures[0x3f] = knobPicture;
    PlacePicture(knobPicture, 0x98, 0xb4, 2);
    wrongHeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, 9, -1, 0);
    gPanFryRollEggPictures.mPictures[0x42] = wrongHeatPicture;
    PlacePicture(wrongHeatPicture, -0x32, 0x9f, 1);
    heatLowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 8, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x35] = heatLowerLeft;
    PlacePicture(heatLowerLeft, 0x74, 0x77, 2);
    heatLowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 8, 0);
    gPanFryRollEggPictures.mPictures[0x36] = heatLowerRight;
    PlacePicture(heatLowerRight, 0x8e, 0x77, 2);
    heatOuterLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 0xb, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x37] = heatOuterLeft;
    PlacePicture(heatOuterLeft, 0x60, 0x63, 0xc);
    heatOuterRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 0xb, 0);
    gPanFryRollEggPictures.mPictures[0x38] = heatOuterRight;
    PlacePicture(heatOuterRight, 0xa2, 0x63, 0xc);
    heatUpperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 8, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x39] = heatUpperLeft;
    PlacePicture(heatUpperLeft, 0x74, 0x54, 0xc);
    heatUpperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 0xb, 0);
    gPanFryRollEggPictures.mPictures[0x3a] = heatUpperRight;
    PlacePicture(heatUpperRight, 0x8e, 0x54, 0xc);
    heatMiddleLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 0xd, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x3b] = heatMiddleLeft;
    PlacePicture(heatMiddleLeft, 0x74, 0x6c, 0xc);
    heatMiddleRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggKspFiles, -1, 0xd, 0);
    gPanFryRollEggPictures.mPictures[0x3c] = heatMiddleRight;
    PlacePicture(heatMiddleRight, 0x8e, 0x6c, 0xc);
}
