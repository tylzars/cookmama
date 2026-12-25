#include "main/code_0204c744.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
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
#include "main/code_0204ba60.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct CookingState *gRollCoatingCooking;
s32 gRollCoatingVariant;
struct Picture *gRollCoatingPictures[0xb];

struct SliceOnionLayout gSliceOnionLayoutData[21] = {
    {2, {1}, {{0, -20}, {0, 25}}},
    {1, {0}, {0}},
    {1, {1}, {0}},
    {3, {1, 1}, {{0, -12}, {0, 12}}},
    {4, {1, 1, 1}, {{0, -24}, {0}, {0, 24}}},
    {2, {0, 1}, {0}},
    {3, {2, 3, 1}, {0}},
    {8, {0, 0, 0, 0, 0, 0, 4, 4}, {{40}, {24}, {8}, {-8}, {-24}, {-40}, {0, -16}}},
    {2, {0, 1}, {0}},
    {1, {0}, {0}},
    {2, {1, 1}, {{0}, {0, 24}}},
    {2, {1, 1}, {{0}, {0, 12}}},
    {1, {0}, {{-64}}},
    {6, {0}, {{72}, {48}, {24}, {0}, {-24}, {-48}}},
    {7, {2, 2, 2, 2, 2, 2, 2}, {{48}, {32}, {16}, {0}, {-16}, {-32}, {-48}}},
    {9, {0}, {{66}, {50}, {35}, {20}, {3}, {-10}, {-28}, {-44}, {-60}}},
    {2, {1, 1}, {{0, -24}, {0, 8}}},
    {10, {0}, {{-16, -16}, {16, -8}, {-20}, {20}, {-25, -8}, {23, 8}, {-20, 20}, {20, 20}, {-16, 24}, {12, 24}}},
    {4, {0, 0, 0, 4}, {{40}, {0}, {-40}}},
    {4, {0}, {{32}, {8}, {-16}, {-40}}},
    {5, {0, 0, 0, 0, 4}, {{48}, {16}, {-16}, {-48}}},
};
u8 gSliceOnionBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct RollCoatingVariant gRollCoatingVariants[6] = {{1, 4, 10, 20, 2880}, {1, 8, 11, 10, 3360}, {1, 5, 12, 15, 2700},
                                                     {1, 6, 13, 10, 2520}, {1, 5, 14, 15, 2700}, {1, 8, 15, 10, 3360}};
struct PictureFiles gSliceOnionMainFontFiles;
struct PictureFiles gSliceOnionFontFiles;
struct RollCoatingPiece gRollCoatingPieces[2];

void RollCoatingPlay(void) {
    struct RollCoatingPlayWork *work;
    struct TouchState *touch;
    struct CookingState *cooking;
    s32 goal;
    s32 i;
    struct RollCoatingPiece *piece;
    s32 maxCoat;
    s32 j;
    s32 flags;
    s32 pressX;
    s32 touchX;
    s32 endX;
    s32 rightLimit;
    s32 pressedIndex;
    struct Picture *rightPicture;
    struct Picture *leftPicture;
    s32 rolledIndex;
    s32 coatAnim;
    struct RollCoatingNewRollWork *rollWork;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mDoneCount >= gRollCoatingVariants[gRollCoatingVariant].mGoal && gRollCoatingCooking->mCookMode != 4) {
        RecordStepResultWrapper(0);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = RollCoatingWaitEnd;
        return;
    }
    if (work->mRollingCount == 0 && GetClockState() == CLOCK_TIME_UP) {
        cooking = gRollCoatingCooking;
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mDoneCount;
            gRollCoatingCooking->mStage.mOutcome = 1;
            RecordStepResultWrapper(0);
        } else {
            goal = gRollCoatingVariants[gRollCoatingVariant].mGoal;
            if (work->mDoneCount >= goal / 2) {
                RecordStepResultWrapper(1);
            } else {
                RecordStepResultWrapper(2);
            }
        }
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = RollCoatingWaitEnd;
        return;
    }
    for (i = 0; i < gRollCoatingVariants[gRollCoatingVariant].mPieceCount; i++) {
        piece = &gRollCoatingPieces[i];
        if ((piece->mFlags & ROLL_COATING_PIECE_ROLLING) != 0) {
            break;
        }
        if (IsPicturePressed(gRollCoatingPictures[i + 8], 0) != 0) {
            work->mPieceIndex = i;
            PlaySoundEffect(0x77);
            work->mPressX = touch->mX;
            work->mFlags = work->mFlags | ROLL_COATING_PRESSED;
            piece->mCoats[piece->mCoatSide ^ 1] = piece->mCoats[piece->mCoatSide ^ 1] + 2;
            maxCoat = gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel << 1;
            if (piece->mCoats[piece->mCoatSide ^ 1] > maxCoat) {
                piece->mCoats[gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide ^ 1] = maxCoat;
            }
            for (j = 0; j < 2; j++) {
                SetPictureAnim(gRollCoatingPictures[piece->mNextEffect + 2], 0);
                PlacePicture(gRollCoatingPictures[piece->mNextEffect + 2], gRollCoatingPictures[i + 8]->mX,
                             gRollCoatingPictures[i + 8]->mY, 0x15);
                piece->mNextEffect = (piece->mNextEffect + 1) % 6;
            }
        }
    }
    flags = work->mFlags;
    if ((flags & ROLL_COATING_PRESSED) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags = flags & 0xfffe;
        return;
    }
    pressX = work->mPressX;
    touchX = touch->mX;
    if (pressX + 0xa >= touchX || gRollCoatingPictures[work->mPieceIndex + 8]->mX > 0x80) {
        if (touchX >= pressX - 0xa) {
            return;
        }
        if (gRollCoatingPictures[work->mPieceIndex + 8]->mX < 0x80) {
            return;
        }
    }
    PlaySoundEffect(0x34);
    work->mFlags = work->mFlags & 0xfffe;
    gRollCoatingPieces[(s16) work->mPieceIndex].mFlags |= ROLL_COATING_PIECE_ROLLING;
    endX = touch->mX;
    rightLimit = work->mPressX + 0xa;
    if (rightLimit < endX) {
        gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_08 = ROLL_COATING_ROLL_RIGHT;
    } else {
        gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_08 = ROLL_COATING_ROLL_LEFT;
    }
    pressedIndex = work->mPieceIndex;
    if (gRollCoatingPieces[(s16) pressedIndex].mUnk_08 == ROLL_COATING_ROLL_RIGHT) {
        rightPicture = gRollCoatingPictures[pressedIndex + 8];
        if (rightPicture->mX == 0x80) {
            SetPictureAnim(rightPicture, 0);
        } else {
            SetPictureAnim(rightPicture, 3);
        }
    } else {
        leftPicture = gRollCoatingPictures[pressedIndex + 8];
        if (leftPicture->mX == 0x80) {
            SetPictureAnim(leftPicture, 2);
        } else {
            SetPictureAnim(leftPicture, 1);
        }
    }
    rolledIndex = work->mPieceIndex;
    coatAnim = gRollCoatingPieces[rolledIndex].mUnk_08 == ROLL_COATING_ROLL_LEFT
                   ? (gRollCoatingPieces[rolledIndex].mCoats[gRollCoatingPieces[rolledIndex].mCoatSide] /
                          gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                      << 2) +
                         6
                   : (gRollCoatingPieces[rolledIndex].mCoats[gRollCoatingPieces[rolledIndex].mCoatSide] /
                          gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                      << 2) +
                         4;
    SetPictureAnim(gRollCoatingPictures[rolledIndex], coatAnim);
    work->mRollingCount = work->mRollingCount + 1;
    rollWork = (struct RollCoatingNewRollWork *) AddTask(RollCoatingRollPiece, 0x15);
    rollWork->mPieceIndex = work->mPieceIndex;
    rollWork->mFlags = &work->mFlags;
    rollWork->mDoneCount = &work->mDoneCount;
    rollWork->mRollingCount = &work->mRollingCount;
}

void RollCoatingRollPiece(void) {
    struct RollCoatingRollWork *work;
    s32 index;
    s32 maxCoat;

    work = GetCurrentTask();
    gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_04++;
    gRollCoatingPictures[work->mPieceIndex + 8]->mX +=
        gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_08 == ROLL_COATING_ROLL_RIGHT ? 2 : -2;
    gRollCoatingPictures[work->mPieceIndex]->mX = gRollCoatingPictures[work->mPieceIndex + 8]->mX;
    index = work->mPieceIndex;
    if (gRollCoatingPieces[index].mUnk_04 == 0xc) {
        SetPictureAnim(gRollCoatingPictures[index],
                       gRollCoatingPieces[index].mUnk_08 == ROLL_COATING_ROLL_LEFT
                           ? (gRollCoatingPieces[index].mCoats[gRollCoatingPieces[index].mCoatSide ^ 1] /
                                  gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                              << 2) +
                                 7
                           : (gRollCoatingPieces[index].mCoats[gRollCoatingPieces[index].mCoatSide ^ 1] /
                                  gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                              << 2) +
                                 5);
    }
    if (gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_04 <= 0x1e) {
        return;
    }
    gRollCoatingPieces[(s16) work->mPieceIndex].mUnk_04 = 0;
    gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide ^= 1;
    gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide ^ 1]++;
    maxCoat = gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel * 2;
    if (gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide ^ 1] >
        maxCoat) {
        gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide ^ 1] =
            maxCoat;
    }
    if (gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[0] >= maxCoat &&
        gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[1] >= maxCoat) {
        work->mUpdateCallback = RollCoatingLiftPiece;
        return;
    }
    *work->mRollingCount = *work->mRollingCount - 1;
    gRollCoatingPieces[(s16) work->mPieceIndex].mFlags &= 0xfff7;
    work->mRemoveRequested = TRUE;
}

void RollCoatingLiftPiece(void) {
    struct RollCoatingRollWork *work;
    s32 lastIndex;
    struct Picture *piecePicture;
    struct Picture *coatPicture;
    s16 baseY;
    s32 pictureIndex;
    s16 *doneCount;
    s32 newIndex;
    s32 newCoatIndex;
    s16 *rollingCount;

    work = GetCurrentTask();
    lastIndex = gRollCoatingVariants[gRollCoatingVariant].mPieceCount - 1;
    piecePicture = gRollCoatingPictures[work->mPieceIndex + 8];
    piecePicture->mY = piecePicture->mY - 5;
    coatPicture = gRollCoatingPictures[work->mPieceIndex];
    coatPicture->mY = coatPicture->mY - 5;
    baseY = 0x60 - lastIndex * 0x19;
    pictureIndex = work->mPieceIndex + 8;
    if (gRollCoatingPictures[pictureIndex]->mY >= -0x32) {
        return;
    }
    FreePictureAndClearPointer(&gRollCoatingPictures[pictureIndex]);
    FreePictureAndClearPointer(&gRollCoatingPictures[work->mPieceIndex]);
    doneCount = work->mDoneCount;
    *doneCount = *doneCount + 1;
    if (*work->mDoneCount < gRollCoatingVariants[gRollCoatingVariant].mGoal || gRollCoatingCooking->mCookMode == 4) {
        gRollCoatingPictures[work->mPieceIndex + 8] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp10Files, 0, -1, 0);
        newIndex = work->mPieceIndex;
        PlacePicture(gRollCoatingPictures[newIndex + 8], 0x80, (s16) (baseY + newIndex * 0x28),
                     (s16) (0x14 - (newIndex << 1)));
        gRollCoatingPictures[work->mPieceIndex] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingSp10Files, 0x10, -1, 0);
        newCoatIndex = work->mPieceIndex;
        PlacePicture(gRollCoatingPictures[newCoatIndex], 0x80, (s16) (baseY + newCoatIndex * 0x28),
                     (s16) (0x13 - (newCoatIndex << 1)));
    }
    gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[0] = 0;
    gRollCoatingPieces[(s16) work->mPieceIndex].mCoats[1] = 0;
    gRollCoatingPieces[(s16) work->mPieceIndex].mNextEffect = 0;
    gRollCoatingPieces[(s16) work->mPieceIndex].mCoatSide = 0;
    gRollCoatingPieces[(s16) work->mPieceIndex].mFlags = 0;
    IncrementPieceCounter();
    rollingCount = work->mRollingCount;
    *rollingCount = *rollingCount - 1;
    work->mRemoveRequested = TRUE;
}

void RollCoatingWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SliceOnionInit(void) {
    struct SliceOnionInitWork *work;

    work = GetCurrentTask();
    SliceOnionLoadScreen();
    SliceOnionLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    PrintStepTitle(&gSliceOnionFontFiles);
    work->mUnk_30 = 0;
    work->mUnk_3c = 0;
    work->mUnk_3a = 0;
    gSliceOnionLayout = gSliceOnionLayoutData;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x190);
    RequestNextScene(NULL);
    AddTask(SliceOnionStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = SliceOnionExit;
    SetDisplaysOn(1);
}

void SliceOnionExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x16; i++) {
        gSliceOnionPictures[i] = NULL;
    }
    SliceOnionRelease();
}

s32 SliceOnionLoadScreen(void) {
    s32 powerControl;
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
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadPaletteRange(0, 1, 5, 8, gSliceOnionBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void SliceOnionLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG014_sp11.NCGR", 0, "data/tonaki/obj/MG014_sp11.NCER", "data/tonaki/obj/MG014_sp11.NANR",
          "data/tonaki/obj/MG014_sp11.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gSliceOnionSp00Files);
    LoadPictureFiles(&pictureNames[1], &gSliceOnionSp11Files);
    LoadPictureFiles(&pictureNames[2], &gSliceOnionMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gSliceOnionFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceOnionRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSliceOnionSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}
