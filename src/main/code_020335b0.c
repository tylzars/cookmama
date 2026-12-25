#include "main/code_020335b0.h"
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
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02032a5c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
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

struct PictureFiles gStewSp10Files;
struct PictureFiles gStewUp00Files;

u8 gStewBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gStewKsp00Files;
struct PictureFiles gStewKsp02Files;
struct PictureFiles gStewMainFontFiles;
struct PictureFiles gStewFontFiles;

void StewExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x53; i++) {
        ((s32 *) gStewPictures)[i] = 0;
    }
    ReleaseCaption();
    StewRelease();
}

s32 StewLoadScreen(void) {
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
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) gStewBgPaletteName));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void StewLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG004_sp10.NCBR", "data/tonaki/obj/MG004_sp10.NCER", "data/tonaki/obj/MG004_sp10.NANR",
          "data/tonaki/obj/MG004_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", "data/com/obj/MG_b_ksp02.NANR",
          "data/com/obj/MG_b_ksp02.NCLR"}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gStewRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gStewKsp00Files);
    LoadPictureFiles(&names[1], &gStewSp10Files);
    LoadPictureFiles(&names[2], &gStewKsp02Files);
    LoadPictureFiles(&names[4], &gStewMainFontFiles);
    LoadPictureFiles(&names[5], &gStewFontFiles);
    LoadPictureFiles(&names[3], &gStewUp00Files);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void StewRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gStewKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void StewStart(void) {
    struct StewWork *work;
    s32 i;

    work = GetCurrentTask();
    GetCooking();
    work->mFlags = 0;
    work->mNoteFrames = 0;
    work->mUnk_2c = 0;
    work->mUnk_30 = 0;
    work->mHeatLevel = 2;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = gStewRecipe->mNoteCount;
    work->mShownSetCount = gStewRecipe->mStartSetCount;
    work->mFirstNoteIndex = 0;
    work->mBoilStage = 0;
    work->mNextBoilStage = 0;
    work->mSpeed = gStewStage->mStageIndex + 1;
    work->mNextButtonIndex = gStewRecipe->mFirstIngredient;
    work->mIngredientIndex = gStewRecipe->mFirstIngredient;
    for (i = 0; i < 0x14; i++) {
        gStewNoteStates[i] = 0;
    }
    StewCreateNotePictures();
    StewCreatePictures();
    CreateCaption(&gStewKsp00Files, &gStewFontFiles);
    AddTask(StartMicTask, 0x15);
    work->mUpdateCallback = StewWaitStart;
}

void StewWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2e);
    *updateCallback = StewPlay;
}

void StewCreateNotePictures(void) {
    void *files;
    struct Picture *back;
    struct Picture *front;
    struct Picture *target;
    struct Picture *judge;

    files = GetCookUFiles();
    PrintStepTitle(&gStewFontFiles);
    back = CreatePicture(PICTURE_KIND_SUB, &gStewUp00Files, 0, -1, 0);
    (*(struct Unk02033b1cZ *) gStewPictures).mUnk_a8 = back;
    PlacePicture(back, 0x80, 0x60, 2);
    front = CreatePicture(PICTURE_KIND_SUB, &gStewUp00Files, 1, -1, 0);
    (*(struct Unk02033b1cZ *) gStewPictures).mUnk_ac = front;
    PlacePicture(front, 0x80, 0x60, 0);
    target = CreatePicture(PICTURE_KIND_SUB, &gStewUp00Files, -1, 0, 0);
    (*(struct Unk02033b1cZ *) gStewPictures).mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(PICTURE_KIND_SUB, files, 0x11, -1, 0);
    (*(struct Unk02033b1cZ *) gStewPictures).mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}

static inline u16 StewRandomBelow(struct RandomState *state, u16 range) {
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if (range == 0) {
        return state->mValue >> 0x10;
    }
    return ((state->mValue >> 0x10) * range) >> 0x10;
}

void StewCreatePictures(void) {
    s32 potKind;
    s32 offsetY;
    struct Picture *oneBack;
    struct Picture *twoFront;
    struct Picture *twoBack;
    struct Picture *zeroFront;
    struct Picture *zeroBack;
    struct Picture *track;
    struct Picture *knob;
    struct Picture *wrongHeat;
    struct Picture *lowerLeft;
    struct Picture *lowerRight;
    struct Picture *outerLeft;
    struct Picture *outerRight;
    struct Picture *upperLeft;
    struct Picture *upperRight;
    s32 recipeIndex;
    s32 i;
    s32 baseSlot;
    s32 slot;
    s32 set;
    s32 piece;

    potKind = gStewRecipe->mKind;
    offsetY = potKind != 2 ? 0 : 0x10;
    if (potKind == 0) {
        zeroFront = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 4, -1, 0);
        (*(struct Unk020335b0W *) gStewPictures).mUnk_b0 = zeroFront;
        PlacePicture(zeroFront, 0x81, 0x3f, 3);
        zeroBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 3, -1, 0);
        (*(struct Unk020335b0W *) gStewPictures).mUnk_b4 = zeroBack;
        PlacePicture(zeroBack, 0x81, 0x3f, 0x28);
    } else if (potKind == 1) {
        oneBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 2, -1, 0);
        (*(struct Unk020335b0W *) gStewPictures).mUnk_b0 = oneBack;
        PlacePicture(oneBack, 0x81, 0x47, 0x28);
    } else {
        twoFront = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp02Files, 2, -1, 0);
        (*(struct Unk020335b0W *) gStewPictures).mUnk_b0 = twoFront;
        PlacePicture(twoFront, 0x81, 0x3f, 3);
        twoBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp02Files, 1, -1, 0);
        (*(struct Unk020335b0W *) gStewPictures).mUnk_b4 = twoBack;
        PlacePicture(twoBack, 0x81, 0x3f, 0x28);
    }
    track = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 1, -1, 0);
    (*(struct Unk020335b0W *) gStewPictures).mHeatTrackPicture = track;
    PlacePicture(track, 0xb4, 0xb3, 3);
    knob = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 0, -1, 0);
    (*(struct Unk020335b0W *) gStewPictures).mHeatKnobPicture = knob;
    PlacePicture(knob, 0x98, 0xb4, 2);
    wrongHeat = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, 9, -1, 0);
    (*(struct Unk020335b0W *) gStewPictures).mWrongHeatPicture = wrongHeat;
    PlacePicture(wrongHeat, -0x32, 0x9f, 1);
    lowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 8, PICTURE_FLIP_X);
    (*(struct Unk020335b0W *) gStewPictures).mHeatLowerLeft = lowerLeft;
    PlacePicture(lowerLeft, 0x74, 0x77, 2);
    lowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 8, 0);
    (*(struct Unk020335b0W *) gStewPictures).mHeatLowerRight = lowerRight;
    PlacePicture(lowerRight, 0x8e, 0x77, 2);
    outerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 0xb, PICTURE_FLIP_X);
    (*(struct Unk020335b0W *) gStewPictures).mHeatOuterLeft = outerLeft;
    PlacePicture(outerLeft, 0x60, 0x63, 0x29);
    outerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 0xb, 0);
    (*(struct Unk020335b0W *) gStewPictures).mHeatOuterRight = outerRight;
    PlacePicture(outerRight, 0xa2, 0x63, 0x29);
    upperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 8, PICTURE_FLIP_X);
    (*(struct Unk020335b0W *) gStewPictures).mHeatUpperLeft = upperLeft;
    PlacePicture(upperLeft, 0x74, 0x54, 0x29);
    upperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewKsp00Files, -1, 0xb, 0);
    (*(struct Unk020335b0W *) gStewPictures).mHeatUpperRight = upperRight;
    PlacePicture(upperRight, 0x8e, 0x54, 0x29);
    (*(struct Unk020335b0W *) gStewPictures).mSurfacePicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, 3, -1, 0);
    if (gStewRecipe->mKind == 1) {
        PlacePicture((*(struct Unk020335b0W *) gStewPictures).mSurfacePicture, 0x81, 0x5b, 0x27);
    } else {
        PlacePicture((*(struct Unk020335b0W *) gStewPictures).mSurfacePicture, 0x81, (s16) (offsetY + 0x3f), 0x27);
    }
    (*(struct Unk020335b0W *) gStewPictures).mStirPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, 0x10, -1, 0);
    PlacePicture((*(struct Unk020335b0W *) gStewPictures).mStirPicture, 0x81,
                 (s16) (gStewRecipe->mSurfaceOffsetY + 0x2b + offsetY), 0x22);
    recipeIndex = gStewRecipeIndex;
    if (recipeIndex != 1 && recipeIndex != 0x16) {
        for (i = 0; i < 6; i++) {
            u16 random = StewRandomBelow(GetRandomState(), 3);
            baseSlot = i + 0x39;
            (*(struct Unk020335b0W *) gStewPictures).mPictures[baseSlot] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, -1, random + 4, 0);
            (*(struct Unk020335b0W *) gStewPictures).mPictures[baseSlot]->mPriority = 0x24;
            StewScatterPiece(baseSlot);
        }
        SetPicturePrioritiesByY(gStewPictures, 6, 0x39, 0x19);
    }
    for (piece = 0; piece < gStewRecipe->mSetCount * 3; piece++) {
        slot = piece + 0x3f;
        set = piece / 3;
        (*(struct Unk020335b0W *) gStewPictures).mPictures[slot] = CreatePicture(
            PICTURE_KIND_3D_CELL, &gStewSp10Files, -1, (set + gStewRecipe->mFirstIngredient) * 3 + 0xb, 0);
        (*(struct Unk020335b0W *) gStewPictures).mPictures[slot]->mPriority = 5;
        if (set >= gStewRecipe->mStartSetCount) {
            (*(struct Unk020335b0W *) gStewPictures).mPictures[slot]->mX = -0x64;
        } else {
            StewScatterPiece(slot);
        }
    }
    StewSortPieces(gStewRecipe->mStartSetCount * 3);
}
