#include "fixed_arctangent.h"
#include "main/code_0204d404.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204c744.h"
#include "main/code_0204de70.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct WashRiceVariant gWashRiceVariants[13] = {
    {0, 73, 36}, {0, 30, 37}, {0, 60, 36}, {0, 60, 37}, {0, 60, 36}, {1, 74, 37}, {0, 60, 36},
    {0, 74, 37}, {1, 30, 37}, {0, 30, 37}, {0, 30, 36}, {0, 30, 37}, {0, 74, 37},
};

struct PictureFiles gRollCoatingSp10Files;
s32 gWashRiceVariant;
struct WashRiceSwirlTable gWashRiceSwirlPieces;
struct WashRicePictures gWashRicePictures;

u8 gRollCoatingBgPaletteName[32] = "data/com/bg/MG_bg00_a01b.NCLR";
struct StageProgress *gRollCoatingStage;
struct PictureFiles gRollCoatingSp00Files;
struct PictureFiles gRollCoatingMainFontFiles;
struct PictureFiles gRollCoatingFontFiles;

void WashRiceFadeLayer(void) {
    struct WashRiceFadeWork *work;
    s32 frames;
    struct Picture *picture;
    struct Picture *secondPicture;

    work = GetCurrentTask();
    work->mFadeFrames = work->mFadeFrames + 1;
    frames = work->mFadeFrames;
    if (frames % 3 != 0) {
        return;
    }
    picture = gWashRicePictures.mLayerPictures[work->mLayerIndex];
    picture->mAlpha = picture->mAlpha - 1;
    if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
        secondPicture = gWashRicePictures.mLayerPictures[work->mLayerIndex + 3];
        secondPicture->mAlpha = secondPicture->mAlpha - 1;
    }
    if (gWashRicePictures.mLayerPictures[work->mLayerIndex]->mAlpha == 0) {
        work->mRemoveRequested = TRUE;
    }
}

void WashRiceScatter(void) {
    struct WashRiceScatterWork *work;
    s16 turn;
    s32 i;

    work = GetCurrentTask();
    turn = ABS(work->mStirSpeed) * 0x64;
    work->mScatterFrames++;
    if (work->mScatterFrames < 0x14) {
        for (i = 0; i < 0xa; i++) {
            gWashRiceSwirlPieces.mPieces[i].mRadius += 2;
            if (work->mAngleRises == FALSE) {
                gWashRiceSwirlPieces.mPieces[i].mAngle = gWashRiceSwirlPieces.mPieces[i].mAngle - turn >= 0
                                                             ? (u16) (gWashRiceSwirlPieces.mPieces[i].mAngle - turn)
                                                             : (u16) (0xffff - gWashRiceSwirlPieces.mPieces[i].mAngle);
                gWashRiceSwirlPieces.mPieces[i].mPicture->mX = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x80;
                gWashRiceSwirlPieces.mPieces[i].mPicture->mY = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x60;
            } else {
                gWashRiceSwirlPieces.mPieces[i].mAngle =
                    turn + gWashRiceSwirlPieces.mPieces[i].mAngle <= 0xffff
                        ? (u16) (turn + gWashRiceSwirlPieces.mPieces[i].mAngle)
                        : (u16) (turn + gWashRiceSwirlPieces.mPieces[i].mAngle - 0xffff);
                gWashRiceSwirlPieces.mPieces[i].mPicture->mX = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x80;
                gWashRiceSwirlPieces.mPieces[i].mPicture->mY = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x60;
            }
            if (work->mMode == 0) {
                PlacePicture(gWashRicePictures.mLayerPictures[i + 0x12], gWashRiceSwirlPieces.mPieces[i].mPicture->mX,
                             gWashRiceSwirlPieces.mPieces[i].mPicture->mY,
                             gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority + 1);
                gWashRicePictures.mLayerPictures[i + 0x12]->mAngle = gWashRiceSwirlPieces.mPieces[i].mAngle;
            }
        }
        return;
    }
    work->mRemoveRequested = TRUE;
}

static inline u16 WashRiceRespawnRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRiceRespawnSpots(void) {
    struct WashRicePlayWork *work;
    s32 i;
    u16 newX;
    u16 newY;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    for (i = 0; i <= work->mSpotCount; i++) {
        if (IsPictureAnimFinished(gWashRicePictures.mLayerPictures[i + 7]) != 0 && WashRiceRespawnRandom(0xa) == 0) {
            SetPictureAnim(gWashRicePictures.mLayerPictures[i + 7], WashRiceRespawnRandom(2));
            do {
                newX = WashRiceRespawnRandom(0x8c) + 0x3a;
                newY = WashRiceRespawnRandom(0x8c) + 0x1a;
                gWashRicePictures.mLayerPictures[i + 7]->mX = newX;
                gWashRicePictures.mLayerPictures[i + 7]->mY = newY;
                offsetX = gWashRicePictures.mLayerPictures[i + 7]->mX - 0x80;
                offsetY = gWashRicePictures.mLayerPictures[i + 7]->mY - 0x60;
            } while (offsetX * offsetX + offsetY * offsetY > 0x1081);
        }
    }
}

void WashRiceWaitEnd(void) {
    struct WashRiceEndWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (work->mMode == 0) {
        WashRiceRespawnSpots();
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void RollCoatingInit(void) {
    struct Unk02008cf8B *work;
    struct CookingState *cooking;
    s32 variant;
    struct StageProgress *stage;

    work = GetCurrentTask();
    cooking = GetCooking();
    gRollCoatingCooking = cooking;
    variant = cooking->mUnk_14;
    if (variant >= 6) {
        variant = 5;
    }
    gRollCoatingVariant = variant;
    if (cooking->mCookMode == 4) {
        gRollCoatingVariant = 3;
    }
    stage = &cooking->mStage;
    gRollCoatingStage = stage;
    stage->mStageCount = 7;
    RollCoatingLoadScreen();
    RollCoatingLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(RollCoatingStart, 0x10);
    work->mUnk_00 = UpdateSceneRequest;
    work->mUnk_14 = RollCoatingExit;
    SetDisplaysOn(1);
}

void RollCoatingExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xb; i++) {
        gRollCoatingPictures[i] = NULL;
    }
    RollCoatingRelease();
}

s32 RollCoatingLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg00_a01b.NCGR", 0, "data/com/bg/MG_bg00_a01b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadPaletteRange(0, 1, 5, 8, gRollCoatingBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void RollCoatingLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG045_sp00.NCBR", "data/tonaki/obj/MG045_sp00.NCER", "data/tonaki/obj/MG045_sp00.NANR",
          "data/tonaki/obj/MG045_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG045_sp10.NCBR", "data/tonaki/obj/MG045_sp10.NCER", "data/tonaki/obj/MG045_sp10.NANR",
          "data/tonaki/obj/MG045_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[1], 0x18, gRollCoatingVariants[gRollCoatingVariant].mPictureNumber);
    LoadPictureFiles(&pictureNames[0], &gRollCoatingSp00Files);
    LoadPictureFiles(&pictureNames[1], &gRollCoatingSp10Files);
    LoadPictureFiles(&pictureNames[2], &gRollCoatingMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gRollCoatingFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RollCoatingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRollCoatingSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void RollCoatingStart(void) {
    s32 i;
    struct RollCoatingPiece *piece;
    struct RollCoatingStartWork *work;
    s32 pieceCount;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    RollCoatingPrintTitle();
    RollCoatingCreatePictures();
    pieceCount = gRollCoatingVariants[gRollCoatingVariant].mPieceCount;
    i = 0;
    if (pieceCount > 0) {
        piece = gRollCoatingPieces;
        do {
            piece->mCoats[0] = 0;
            piece->mCoats[1] = 0;
            piece->mNextEffect = 0;
            piece->mFlags = 0;
            i++;
            piece->mCoatSide = 0;
            piece++;
        } while (i < pieceCount);
    }
    work->mPieceIndex = 0;
    work->mDoneCount = 0;
    work->mRollingCount = 0;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    if (cooking->mCookMode != 4) {
        SetClockFrameCount(gRollCoatingVariants[gRollCoatingVariant].mClockFrameCount);
    } else {
        SetClockFrameCount(0x1324);
    }
    ShowPieceCounter(0x2d, gRollCoatingVariants[gRollCoatingVariant].mGoal);
    work->mUpdateCallback = RollCoatingWaitStart;
}

void RollCoatingWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = RollCoatingPlay;
}

s32 RollCoatingPrintTitle(void) {
    return PrintStepTitle(&gRollCoatingFontFiles);
}

void RollCoatingCreatePictures(void) {
    s32 i;
    s16 baseY;

    GetCurrentTask();
    baseY = 0x60 - (gRollCoatingVariants[gRollCoatingVariant].mPieceCount - 1) * 0x19;
    for (i = 0; i < gRollCoatingVariants[gRollCoatingVariant].mPieceCount; i++) {
        gRollCoatingPictures[i + 8] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp10Files, 0, -1, 0);
        PlacePicture(gRollCoatingPictures[i + 8], 0x80, baseY + i * 0x28, 0x14 - i * 2);
        gRollCoatingPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp10Files, 0x10, -1, 0);
        PlacePicture(gRollCoatingPictures[i], 0x80, baseY + i * 0x28, 0x13 - i * 2);
    }
    gRollCoatingPictures[0xa] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp00Files, 0, -1, 0);
    PlacePicture(gRollCoatingPictures[0xa], 0x80, 0x60, 0x1e);
    for (i = 0; i < 6; i++) {
        gRollCoatingPictures[i + 2] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp00Files, 1, -1, i % 2 == 0 ? (u16) 0 : (u16) 0x10);
        PlacePicture(gRollCoatingPictures[i + 2], -0x64, 0x60, 0x1e);
    }
}
