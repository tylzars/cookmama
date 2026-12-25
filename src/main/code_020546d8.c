#include "main/code_020546d8.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_02053a78.h"
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gDeepFrySp10Files;
struct PictureFiles gDeepFrySp00Files;
void (*gMashPotatoNextScene)();

u8 gDeepFryBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gDeepFryKsp00Files;
struct PictureFiles gDeepFryKsp01Files;
struct PictureFiles gDeepFrySp01Files;
struct PictureFiles gDeepFryMainFontFiles;
struct PictureFiles gDeepFryFontFiles;

void NopMashPotatoPiece(void) {
    GetCurrentTask();
}

void MashPotatoWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiAnim0(0x80, 0x60);
    *update = MashPotatoPlay;
}

void MashPotatoPlay(void) {
    struct MashPotatoWork *work;

    work = GetCurrentTask();
    MashPotatoMashPiece();
    if (GetClockState() != CLOCK_TIME_UP && work->mMashCount != 0x30) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MashPotatoWaitEnd;
}

void MashPotatoWaitEnd(void) {
    struct MashPotatoWork *work;
    s32 mashCount;

    work = GetCurrentTask();
    if (work->mEndFrames == 0) {
        mashCount = work->mMashCount;
        if (mashCount >= 0x30) {
            RecordStepResult(0);
        } else if (mashCount >= 0x26) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    work->mEndFrames = work->mEndFrames + 1;
    if (GetStepStatus() == 3) {
        gMashPotatoNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

// Mashes one touched piece, the least mashed ones first.
void MashPotatoMashPiece(void) {
    struct MashPotatoWork *work;
    s32 j;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x10; j++) {
            if (i == work->mPieces[j]->mMashLevel && IsPicturePressed(work->mPieces[j]->mPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE4);
                PlaySoundEffect(0x4b);
                work->mPieces[j]->mMashLevel++;
                work->mMashCount++;
                SetPictureCell(work->mPieces[j]->mPicture, work->mPieces[j]->mBaseCell + work->mPieces[j]->mMashLevel);
                work->mPieces[j]->mPicture->mPriority += 0xa;
                if (work->mPieces[j]->mMashLevel == 3) {
                    work->mPieces[j]->mMashedPicture->mAlpha = 0x1f;
                }
                return;
            }
        }
    }
}

void DeepFryInit(void) {
    struct Unk0202f834Z *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 0xd) {
        variant = 0xc;
    }
    gDeepFryVariant = variant;
    DeepFryLoadScreen();
    DeepFryLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    ShowPieceCounter(2, gDeepFryParams[gDeepFryVariant].mPieceCount);
    RequestNextScene(NULL);
    AddTask(DeepFryStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = DeepFryExit;
    SetDisplaysOn(1);
}

void DeepFryExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x30; i++) {
        gDeepFryPictures.mPictures[i] = NULL;
    }
    DeepFryRelease();
}

s32 DeepFryLoadScreen(void) {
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
    *(volatile s32 *) 0x4000018 = 0x1b5;
    LoadPaletteRange(0, 1, 5, 8, gDeepFryBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void DeepFryLoad(void) {
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp10.NCBR", "data/tonaki/obj/MG002_sp10.NCER", "data/tonaki/obj/MG002_sp10.NANR",
          "data/tonaki/obj/MG002_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp00.NCBR", "data/tonaki/obj/MG002_sp00.NCER", "data/tonaki/obj/MG002_sp00.NANR",
          "data/tonaki/obj/MG002_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp01.NCBR", "data/tonaki/obj/MG002_sp01.NCER", 0,
          "data/tonaki/obj/MG002_sp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&fileNames[1], 0x18, gDeepFryParams[gDeepFryVariant].mSp10Number);
    LoadPictureFiles(&fileNames[0], &gDeepFryKsp00Files);
    LoadPictureFiles(&fileNames[1], &gDeepFrySp10Files);
    LoadPictureFiles(&fileNames[2], &gDeepFryKsp01Files);
    LoadPictureFiles(&fileNames[3], &gDeepFrySp00Files);
    LoadPictureFiles(&fileNames[4], &gDeepFrySp01Files);
    LoadPictureFiles(&fileNames[5], &gDeepFryMainFontFiles);
    LoadPictureFiles(&fileNames[6], &gDeepFryFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void DeepFryRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gDeepFryKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

void DeepFryStart(void) {
    struct DeepFryWork *work;
    s32 i;
    struct DeepFryPiece *piece;
    s16 kind;
    struct RandomState *random;

    work = GetCurrentTask();
    piece = gDeepFryPieces;
    i = 0;
    do {
        piece->mState = DEEP_FRY_PIECE_WAITING;
        piece->mFryFrames = 0;
        if (gDeepFryParams[gDeepFryVariant].mHasTwoKinds != 1) {
            kind = 0;
        } else {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            kind = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10);
        }
        piece->mKind = kind;
        piece->mSplashed = FALSE;
        piece->mSlotBit = 0;
        i++;
        piece->mDoneness = -1;
        piece++;
    } while (i < 0xa);
    work->mFlags = 0;
    work->mFrySlotMask = 0;
    work->mHeldPieceIndex = -1;
    work->mFloatedCount = 0;
    work->mPieceCount = gDeepFryParams[gDeepFryVariant].mPieceCount;
    work->mDoneCount = 0;
    work->mServedCount = 0;
    work->mInOilCount = 0;
    work->mDragging = FALSE;
    DeepFryPrintTitle();
    DeepFryCreatePictures();
    work->mUpdateCallback = DeepFryWaitStart;
}

void DeepFryWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x47);
    *update = DeepFryPlay;
}

s32 DeepFryPrintTitle(void) {
    return PrintStepTitle(&gDeepFryFontFiles);
}

void DeepFryCreatePictures(void) {
    struct DeepFryWork *work;
    struct Picture *topPicture;
    struct Picture *pan;
    struct Picture *overPan;
    s16 spot;
    s32 firstImage;
    s32 firstPriority;
    s32 secondImage;
    s32 spotY;
    s32 secondFlags;
    s32 secondPriority;
    s32 firstIndex;
    s32 secondIndex;
    struct Picture *supply;
    struct Picture *supplyCount;
    u16 randomX;
    s32 bubbleImage;
    s32 bubbleY;
    struct DeepFryPiece *piece;
    s32 bubblePriority;
    struct RandomState *randomForX;
    s16 pieceIndex;
    struct RandomState *randomForY;
    struct Picture *leftPicture;
    struct Picture *rightPicture;
    struct Picture *middlePicture;
    struct Picture *leftLower;
    struct Picture *rightLower;
    struct Picture *leftUpper;
    struct Picture *rightUpper;
    struct Picture *splash;
    struct Picture *servePicture;

    work = GetCurrentTask();
    topPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, 4, -1, 0);
    gDeepFryPictures.mUnk_28 = topPicture;
    PlacePicture(topPicture, 0xcd, 0x3c, 3);
    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, 3, -1, 0);
    gDeepFryPictures.mPanPicture = pan;
    PlacePicture(pan, 0xcd, 0x3c, 0x19);
    overPan = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp00Files, 1, -1, 0);
    gDeepFryPictures.mUnk_b8 = overPan;
    PlacePicture(overPan, 0xcd, 0x3c, (s16) (gDeepFryPictures.mPanPicture->mPriority - 1));
    spot = 0;
    firstImage = 3;
    firstPriority = 0x23;
    secondImage = 2;
    spotY = 0x46;
    secondFlags = 0;
    secondPriority = 0x21;
    do {
        firstIndex = spot + 0x2c;
        gDeepFryPictures.mPictures[firstIndex] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp01Files, firstImage, -1, 0);
        PlacePicture(gDeepFryPictures.mPictures[firstIndex], 0x32, (s16) spotY, firstPriority);
        secondIndex = spot + 0x28;
        gDeepFryPictures.mPictures[secondIndex] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp01Files, secondImage, -1, secondFlags);
        PlacePicture(gDeepFryPictures.mPictures[secondIndex], 0x32, (s16) (s32) spotY, secondPriority);
        spotY += 0x32;
        spot++;
    } while (spot < 2);
    if (gDeepFryVariant == 0xc) {
        FreePictureAndClearPointer(&gDeepFryPictures.mSupplyPicture);
        FreePictureAndClearPointer(gDeepFryPictures.mUnk_a0);
        supply = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp01Files, 0, -1, 0);
        gDeepFryPictures.mSupplyPicture = supply;
        PlacePicture(supply, 0x32, 0x3c, 0x19);
        supplyCount = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp01Files, 4, -1, 0);
        gDeepFryPictures.mSupplyCountPicture = supplyCount;
        PlacePicture(supplyCount, 0x32, 0x3c, 0x18);
    }
    pieceIndex = 0;
    if (work->mPieceCount > 0) {
        bubbleImage = 4;
        bubbleY = 0x3c;
        piece = gDeepFryPieces;
        bubblePriority = 0xb;
        do {
            piece->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, (s16) piece->mKind * 9 + 1, -1, 0);
            randomForX = GetRandomState();
            randomForX->mValue = randomForX->mMultiplier * randomForX->mValue + randomForX->mIncrement;
            randomX = (u32) ((randomForX->mValue >> 0x10) * 0x14) >> 0x10;
            randomForY = GetRandomState();
            randomForY->mValue = randomForY->mMultiplier * randomForY->mValue + randomForY->mIncrement;
            PlacePicture(piece->mPicture, (s16) (randomX + 0x28),
                         (s16) ((u16) ((u32) ((randomForY->mValue >> 0x10) * 0x14) >> 0x10) + 0x3c),
                         (s16) (pieceIndex + 0xc));
            if (gDeepFryVariant == 0xc) {
                piece->mPicture->mX = -0x32;
            }
            gDeepFryPictures.mPictures[pieceIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, 4, 0);
            PlacePicture(gDeepFryPictures.mPictures[pieceIndex], -0x32, 0x3c, bubblePriority);
            pieceIndex++;
            piece++;
        } while (pieceIndex < work->mPieceCount);
    }
    leftPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, 0x12, 0);
    gDeepFryPictures.mUnk_90 = leftPicture;
    PlacePicture(leftPicture, 0xad, 0x1e, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    rightPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, 0x13, 0);
    gDeepFryPictures.mUnk_94 = rightPicture;
    PlacePicture(rightPicture, 0xed, 0x1e, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    middlePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, 0x14, 0);
    gDeepFryPictures.mUnk_98 = middlePicture;
    PlacePicture(middlePicture, 0xcd, 0x19, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    leftLower = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, -1, 8, PICTURE_FLIP_X);
    gDeepFryPictures.mUnk_2c = leftLower;
    PlacePicture(leftLower, 0xbf, 0x77, 2);
    rightLower = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, -1, 8, 0);
    gDeepFryPictures.mUnk_30 = rightLower;
    PlacePicture(rightLower, 0xd9, 0x77, 2);
    leftUpper = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, -1, 0xb, PICTURE_FLIP_X);
    gDeepFryPictures.mUnk_34 = leftUpper;
    PlacePicture(leftUpper, 0xab, 0x63, 0xc);
    rightUpper = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryKsp00Files, -1, 0xb, 0);
    gDeepFryPictures.mUnk_38 = rightUpper;
    PlacePicture(rightUpper, 0xed, 0x63, 0xc);
    splash = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp00Files, -1, 0, 0);
    gDeepFryPictures.mSplashPicture = splash;
    PlacePicture(splash, -0x32, 0, 1);
    servePicture = gDeepFryPictures.mServePicture;
    gDeepFryServeRect.mLeft = servePicture->mX - servePicture->mWidth / 3;
    gDeepFryServeRect.mRight = servePicture->mX + servePicture->mWidth / 3;
    gDeepFryServeRect.mTop = servePicture->mY - ((u32) servePicture->mHeight >> 1);
    gDeepFryServeRect.mBottom = servePicture->mY + ((u32) servePicture->mHeight >> 1);
}
