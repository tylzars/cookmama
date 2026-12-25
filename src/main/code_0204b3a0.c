#include "main/code_0204b3a0.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"

struct PictureFiles gPanFryEggKsp00Files;
struct PictureFiles gPanFryEggSp10Files;
struct PictureFiles gPanFryEggMg001Sp00Files;
struct PictureFiles gPanFryEggMainFontFiles;
struct PictureFiles gPanFryEggFontFiles;

struct PictureFiles gPanFryEggSp00Files;
struct PictureFiles gPanFryEggUp00Files;

void PanFryEggLoad(void) {
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG021_sp10.NCBR", "data/tonaki/obj/MG021_sp10.NCER", "data/tonaki/obj/MG021_sp10.NANR",
          "data/tonaki/obj/MG021_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&fileNames[1], 0x18, gPanFryEggVariant + 0xa);
    SetPictureFileNumber(&fileNames[3], 0x18, gPanFryEggVariant);
    LoadPictureFiles(&fileNames[0], &gPanFryEggKsp00Files);
    LoadPictureFiles(&fileNames[1], &gPanFryEggSp10Files);
    LoadPictureFiles(&fileNames[2], &gPanFryEggMg001Sp00Files);
    LoadPictureFiles(&fileNames[3], &gPanFryEggSp00Files);
    LoadPictureFiles(&fileNames[5], &gPanFryEggMainFontFiles);
    LoadPictureFiles(&fileNames[6], &gPanFryEggFontFiles);
    LoadPictureFiles(&fileNames[4], &gPanFryEggUp00Files);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPanFryEggKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

void PanFryEggStart(void) {
    struct Unk0204b8b4Z *work;
    s32 i;

    work = GetCurrentTask();
    PanFryEggPrintTitleAndPictures();
    PanFryEggCreatePictures();
    CreateCaption(&gPanFryEggKsp00Files, &gPanFryEggFontFiles);
    work->mFlags = 0;
    work->mNoteFrames = 0;
    work->mPressTimer = 0;
    work->mHeatLevel = 2;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = 0xb;
    work->mFirstNoteIndex = 0;
    work->mSpeed = 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryEggNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryEggWaitStart;
}

void PanFryEggWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *updateSlot = PanFryEggPlay;
    }
}

void PanFryEggPrintTitleAndPictures(void) {
    void *cookUFiles;
    struct Unk0210bc6c *upper;
    struct Unk0210bc6c *upperFront;
    struct Unk0210bc6c *target;
    struct Unk0210bc6c *judge;

    cookUFiles = GetCookUFiles();
    PrintStepTitle(&gPanFryEggFontFiles);
    upper = CreatePicture(4, &gPanFryEggUp00Files, 0, -1, 0);
    gPanFryEggPictures.mUnk_b0 = upper;
    PlacePicture(upper, 0x80, 0x60, 2);
    upperFront = CreatePicture(4, &gPanFryEggUp00Files, 1, -1, 0);
    gPanFryEggPictures.mUnk_b4 = upperFront;
    PlacePicture(upperFront, 0x80, 0x60, 0);
    target = CreatePicture(4, &gPanFryEggUp00Files, -1, 0, 0);
    gPanFryEggPictures.mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(4, cookUFiles, 0x11, -1, 0);
    gPanFryEggPictures.mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}

void PanFryEggCreatePictures(void) {
    struct Unk0210bc6c *food;
    struct Unk0210bc6c *handle;
    struct Unk0210bc6c *pan;
    struct Unk0210bc6c *dragPicture;
    s32 i;
    s32 priority;
    s32 slot;
    struct Unk0210bc6c *piece;
    struct Unk0210bc6c *foodPicture;
    struct Unk0210bc6c *track;
    struct Unk0210bc6c *knob;
    struct Unk0210bc6c *warning;
    struct Unk0210bc6c *lowerLeft;
    struct Unk0210bc6c *lowerRight;
    struct Unk0210bc6c *outerLeft;
    struct Unk0210bc6c *outerRight;
    struct Unk0210bc6c *upperLeft;
    struct Unk0210bc6c *upperRight;
    struct Unk0210bc6c *middleLeft;
    struct Unk0210bc6c *middleRight;
    struct Unk0210bc6c *tossGuide;

    food = CreatePicture(1, &gPanFryEggSp10Files, 1, -1, 1);
    gPanFryEggPictures.mPictures[0] = food;
    PlacePicture(food, 0x80, -0x32, 0xd);
    gPanFryEggPictures.mPictures[0]->mScaleX = 0x800;
    handle = CreatePicture(1, &gPanFryEggKsp00Files, 2, -1, 0);
    gPanFryEggPictures.mHandlePicture = handle;
    PlacePicture(handle, 0x81, 0x47, 0x14);
    pan = CreatePicture(1, &gPanFryEggKsp00Files, 5, -1, 0);
    gPanFryEggPictures.mPanPicture = pan;
    PlacePicture(pan, 0x80, 0x47, 0x13);
    dragPicture = CreatePicture(1, &gPanFryEggSp00Files, -1, 2, 2);
    i = 0;
    gPanFryEggPictures.mDragPicture = dragPicture;
    dragPicture->mX = -0x32;
    priority = 0xb;
    do {
        slot = i + 0x2e;
        gPanFryEggPictures.mPictures[slot] = CreatePicture(1, &gPanFryEggKsp00Files, -1, 6, 0);
        PlacePicture(gPanFryEggPictures.mPictures[slot], -0x32, 0x47, 0xb);
        i++;
    } while (i < 6);
    piece = CreatePicture(1, &gPanFryEggSp00Files, 3, -1, 0);
    foodPicture = gPanFryEggPictures.mPictures[0];
    gPanFryEggPictures.mDropPicture = piece;
    PlacePicture(piece, 0x80, -0x32, (s16) (foodPicture->mPriority - 1));
    track = CreatePicture(1, &gPanFryEggKsp00Files, 1, -1, 0);
    gPanFryEggPictures.mHeatTrackPicture = track;
    PlacePicture(track, 0xb4, 0xb3, 0xd);
    knob = CreatePicture(1, &gPanFryEggKsp00Files, 0, -1, 0);
    gPanFryEggPictures.mHeatKnobPicture = knob;
    PlacePicture(knob, 0x98, 0xb4, 0xc);
    warning = CreatePicture(1, &gPanFryEggKsp00Files, 9, -1, 0);
    gPanFryEggPictures.mWrongHeatPicture = warning;
    PlacePicture(warning, -0x32, 0x9f, 9);
    lowerLeft = CreatePicture(1, &gPanFryEggKsp00Files, -1, 8, 0x10);
    gPanFryEggPictures.mHeatLowerLeft = lowerLeft;
    PlacePicture(lowerLeft, 0x74, 0x77, 2);
    lowerRight = CreatePicture(1, &gPanFryEggKsp00Files, -1, 8, 0);
    gPanFryEggPictures.mHeatLowerRight = lowerRight;
    PlacePicture(lowerRight, 0x8e, 0x77, 2);
    outerLeft = CreatePicture(1, &gPanFryEggKsp00Files, -1, 0xb, 0x10);
    gPanFryEggPictures.mHeatOuterLeft = outerLeft;
    PlacePicture(outerLeft, 0x60, 0x63, 0x16);
    outerRight = CreatePicture(1, &gPanFryEggKsp00Files, -1, 0xb, 0);
    gPanFryEggPictures.mHeatOuterRight = outerRight;
    PlacePicture(outerRight, 0xa2, 0x63, 0x16);
    upperLeft = CreatePicture(1, &gPanFryEggKsp00Files, -1, 8, 0x10);
    gPanFryEggPictures.mHeatUpperLeft = upperLeft;
    PlacePicture(upperLeft, 0x74, 0x54, 0x16);
    upperRight = CreatePicture(1, &gPanFryEggKsp00Files, -1, 0xb, 0);
    gPanFryEggPictures.mHeatUpperRight = upperRight;
    PlacePicture(upperRight, 0x8e, 0x54, 0x16);
    middleLeft = CreatePicture(1, &gPanFryEggKsp00Files, -1, 0xd, 0x10);
    gPanFryEggPictures.mHeatMiddleLeft = middleLeft;
    PlacePicture(middleLeft, 0x74, 0x6c, 0x16);
    middleRight = CreatePicture(1, &gPanFryEggKsp00Files, -1, 0xd, 0);
    gPanFryEggPictures.mHeatMiddleRight = middleRight;
    PlacePicture(middleRight, 0x8e, 0x6c, 0x16);
    tossGuide = CreatePicture(1, &gPanFryEggMg001Sp00Files, 0, 0, 0);
    gPanFryEggPictures.mTossGuidePicture = tossGuide;
    tossGuide->mX = -0x32;
}
