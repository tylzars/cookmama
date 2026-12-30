#include "steps/deep_fry.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/slice.h"
#include "registers.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gDeepFryUnused = 0;

struct DeepFryParams gDeepFryParams[13] = {
    {10, 4, 1, {250, 100}}, {11, 8, 0, {200}},     {12, 5, 1, {250, 100}}, {13, 10, 0, {200}}, {14, 6, 1, {200, 50}},
    {15, 6, 1, {200, 50}},  {16, 6, 0, {200}},     {17, 10, 1, {200, 50}}, {18, 10, 0, {200}}, {12, 5, 1, {200, 50}},
    {20, 8, 1, {200, 50}},  {21, 8, 1, {200, 50}}, {22, 4, 1, {200, 50}},
};

// [0] ksp00
// [1] sp10
// [2] ksp01
// [3] sp00
// [4] sp01
// [5] main font
// [6] font
struct PictureFiles gDeepFryFiles[7];

struct DeepFryPictures gDeepFryPictures;
s32 gDeepFryVariant;
struct DeepFryPiece gDeepFryPieces[10];
struct Rect gDeepFryServeRect;

void DeepFryInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 0xd) {
        variant = 0xc;
    }
    gDeepFryVariant = variant;
    DeepFryLoadScreen();
    DeepFryLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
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
    reg_G2_BG2OFS = 0x1b5;
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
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
    LoadPictureFiles(&fileNames[0], &gDeepFryFiles[0]);
    LoadPictureFiles(&fileNames[1], &gDeepFryFiles[1]);
    LoadPictureFiles(&fileNames[2], &gDeepFryFiles[2]);
    LoadPictureFiles(&fileNames[3], &gDeepFryFiles[3]);
    LoadPictureFiles(&fileNames[4], &gDeepFryFiles[4]);
    LoadPictureFiles(&fileNames[5], &gDeepFryFiles[5]);
    LoadPictureFiles(&fileNames[6], &gDeepFryFiles[6]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void DeepFryRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gDeepFryFiles;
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
    return PrintStepTitle(&gDeepFryFiles[6]);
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
    topPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], 4, -1, 0);
    gDeepFryPictures.mPanFrontPicture = topPicture;
    PlacePicture(topPicture, 0xcd, 0x3c, 3);
    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], 3, -1, 0);
    gDeepFryPictures.mPanPicture = pan;
    PlacePicture(pan, 0xcd, 0x3c, 0x19);
    overPan = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[3], 1, -1, 0);
    gDeepFryPictures.mOilPicture = overPan;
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
            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[2], firstImage, -1, 0);
        PlacePicture(gDeepFryPictures.mPictures[firstIndex], 0x32, (s16) spotY, firstPriority);
        secondIndex = spot + 0x28;
        gDeepFryPictures.mPictures[secondIndex] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[2], secondImage, -1, secondFlags);
        PlacePicture(gDeepFryPictures.mPictures[secondIndex], 0x32, (s16) (s32) spotY, secondPriority);
        spotY += 0x32;
        spot++;
    } while (spot < 2);
    if (gDeepFryVariant == 0xc) {
        FreePictureAndClearPointer(&gDeepFryPictures.mSupplyPicture);
        FreePictureAndClearPointer(gDeepFryPictures.mRackPictures);
        supply = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[4], 0, -1, 0);
        gDeepFryPictures.mSupplyPicture = supply;
        PlacePicture(supply, 0x32, 0x3c, 0x19);
        supplyCount = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[4], 4, -1, 0);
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
            piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], (s16) piece->mKind * 9 + 1, -1, 0);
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
            gDeepFryPictures.mPictures[pieceIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 4, 0);
            PlacePicture(gDeepFryPictures.mPictures[pieceIndex], -0x32, 0x3c, bubblePriority);
            pieceIndex++;
            piece++;
        } while (pieceIndex < work->mPieceCount);
    }
    leftPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 0x12, 0);
    gDeepFryPictures.mLeftBubblesPicture = leftPicture;
    PlacePicture(leftPicture, 0xad, 0x1e, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    rightPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 0x13, 0);
    gDeepFryPictures.mRightBubblesPicture = rightPicture;
    PlacePicture(rightPicture, 0xed, 0x1e, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    middlePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 0x14, 0);
    gDeepFryPictures.mMiddleBubblesPicture = middlePicture;
    PlacePicture(middlePicture, 0xcd, 0x19, (s16) (gDeepFryPictures.mPanPicture->mPriority - 2));
    leftLower = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], -1, 8, PICTURE_FLIP_X);
    gDeepFryPictures.mHeatLowerLeft = leftLower;
    PlacePicture(leftLower, 0xbf, 0x77, 2);
    rightLower = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], -1, 8, 0);
    gDeepFryPictures.mHeatLowerRight = rightLower;
    PlacePicture(rightLower, 0xd9, 0x77, 2);
    leftUpper = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], -1, 0xb, PICTURE_FLIP_X);
    gDeepFryPictures.mHeatOuterLeft = leftUpper;
    PlacePicture(leftUpper, 0xab, 0x63, 0xc);
    rightUpper = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[0], -1, 0xb, 0);
    gDeepFryPictures.mHeatOuterRight = rightUpper;
    PlacePicture(rightUpper, 0xed, 0x63, 0xc);
    splash = CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[3], -1, 0, 0);
    gDeepFryPictures.mSplashPicture = splash;
    PlacePicture(splash, -0x32, 0, 1);
    servePicture = gDeepFryPictures.mServePicture;
    gDeepFryServeRect.mLeft = servePicture->mX - servePicture->mWidth / 3;
    gDeepFryServeRect.mRight = servePicture->mX + servePicture->mWidth / 3;
    gDeepFryServeRect.mTop = servePicture->mY - ((u32) servePicture->mHeight >> 1);
    gDeepFryServeRect.mBottom = servePicture->mY + ((u32) servePicture->mHeight >> 1);
}

// Pieces are dropped into the pan, fried, and dragged out to the serve rect.
void DeepFryPlay(void) {
    struct DeepFryWork *work;
    struct TouchState *touch;
    s16 i;
    s32 x;
    s32 y;
    s32 priority;
    BOOL allPerfect;
    s32 floatY;
    s32 result;

    work = GetCurrentTask();
    touch = GetTouch();
    allPerfect = TRUE;
    if (gDeepFryVariant == 0xc && work->mDragging == FALSE && IsPictureDown(gDeepFryPictures.mSupplyPicture, 0) != 0 &&
        work->mSuppliedCount < 4) {
        work->mDragging = TRUE;
        work->mHeldPieceIndex = work->mSuppliedCount;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mX = touch->mX;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mY = touch->mY;
        gDeepFryPieces[work->mSuppliedCount].mPicture->mPriority = 0;
        PlaySoundEffect(0xb);
        work->mSuppliedCount++;
        if (work->mSuppliedCount < 4) {
            SetPictureCell(gDeepFryPictures.mSupplyCountPicture, 4 - work->mSuppliedCount);
        } else {
            FreePictureAndClearPointer(&gDeepFryPictures.mSupplyCountPicture);
        }
    }
    for (i = 0; i < work->mPieceCount; i++) {
        if (gDeepFryPieces[i].mState == DEEP_FRY_PIECE_WAITING) {
            if (work->mDragging == FALSE) {
                if (IsPictureDown(gDeepFryPieces[i].mPicture, 0) != 0) {
                    work->mDragging = TRUE;
                    work->mHeldPieceIndex = i;
                    gDeepFryPieces[i].mPicture->mPriority = 0;
                    PlaySoundEffect(0xb);
                }
            } else if (work->mHeldPieceIndex == i) {
                if (touch->mTouch == 1) {
                    gDeepFryPieces[i].mPicture->mX = touch->mX;
                    gDeepFryPieces[i].mPicture->mY = touch->mY;
                } else {
                    work->mHeldPieceIndex = -1;
                    PlaySoundEffect(0x19);
                    if (gDeepFryPieces[i].mPicture->mX >= 0xb5 && gDeepFryPieces[i].mPicture->mX <= 0xed &&
                        gDeepFryPieces[i].mPicture->mY < 0x32) {
                        gDeepFryPieces[i].mPicture->mPriority = 0x15;
                        gDeepFryPieces[i].mFryFrames = 0;
                        gDeepFryPieces[i].mState = DEEP_FRY_PIECE_SINKING;
                        if (work->mInOilCount == 0) {
                            StopSound(0x47);
                            PlaySoundEffect(0x46);
                        }
                        work->mInOilCount++;
                    } else {
                        gDeepFryPieces[i].mState = DEEP_FRY_PIECE_LOST;
                        work->mDoneCount++;
                    }
                    work->mDragging = FALSE;
                }
            }
        } else if (gDeepFryPieces[i].mState == DEEP_FRY_PIECE_SINKING) {
            if (gDeepFryPieces[i].mPicture->mY == 0x4f) {
                gDeepFryPictures.mPictures[i]->mX = gDeepFryPieces[i].mPicture->mX;
            }
            if (gDeepFryPieces[i].mPicture->mY < 0x32) {
                gDeepFryPieces[i].mPicture->mY += 5;
            }
            if (gDeepFryPieces[i].mPicture->mY < 0x50) {
                gDeepFryPieces[i].mPicture->mY++;
            } else {
                gDeepFryPieces[i].mFryFrames++;
            }
            if (gDeepFryPieces[i].mPicture->mY >= 0x32 && gDeepFryPieces[i].mSplashed == FALSE) {
                SetPictureAnim(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind);
                SetPictureAnim(gDeepFryPictures.mSplashPicture, 0);
                PlacePicture(gDeepFryPictures.mSplashPicture, 0xcd, 0x3c,
                             (s16) (gDeepFryPieces[i].mPicture->mPriority + 1));
                gDeepFryPieces[i].mSplashed = TRUE;
            }
            if (gDeepFryPieces[i].mFryFrames >=
                    gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 2 &&
                work->mFryingCount < 2) {
                if ((work->mFrySlotMask & 1) == 0) {
                    gDeepFryPieces[i].mSlotBit = DEEP_FRY_SLOT_FIRST;
                } else {
                    gDeepFryPieces[i].mSlotBit = DEEP_FRY_SLOT_SECOND;
                }
                x = gDeepFryPieces[i].mPicture->mX;
                y = gDeepFryPieces[i].mPicture->mY;
                priority = gDeepFryPieces[i].mPicture->mPriority;
                FreePictureAndClearPointer(&gDeepFryPieces[i].mPicture);
                gDeepFryPieces[i].mPicture =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], gDeepFryPieces[i].mKind * 9 + 5, -1, 0);
                PlacePicture(gDeepFryPieces[i].mPicture, x, y, priority);
                gDeepFryPieces[i].mState = DEEP_FRY_PIECE_RISING;
                gDeepFryPictures.mPictures[i]->mX = -0x28;
                if (gDeepFryPieces[i].mSlotBit == DEEP_FRY_SLOT_FIRST) {
                    gDeepFryPieces[i].mPicture->mPriority = 0x15;
                } else {
                    gDeepFryPieces[i].mPicture->mPriority = 0x13;
                }
                work->mFrySlotMask |= gDeepFryPieces[i].mSlotBit;
                work->mFryingCount++;
            }
        } else if (gDeepFryPieces[i].mState == DEEP_FRY_PIECE_RISING) {
            floatY = gDeepFryPieces[i].mSlotBit == DEEP_FRY_SLOT_FIRST ? 0x23 : 0x32;
            if (gDeepFryPieces[i].mPicture->mY > floatY) {
                gDeepFryPieces[i].mPicture->mY--;
            } else {
                gDeepFryPieces[i].mFryFrames = 0;
                gDeepFryPieces[i].mState = DEEP_FRY_PIECE_FRYING;
                PlacePicture(gDeepFryPictures.mPictures[i], gDeepFryPieces[i].mPicture->mX,
                             gDeepFryPieces[i].mPicture->mY, (s16) (gDeepFryPieces[i].mPicture->mPriority - 1));
                SetPictureAnim(gDeepFryPictures.mPictures[i], 5);
                work->mFloatedCount++;
            }
        } else if (gDeepFryPieces[i].mState == DEEP_FRY_PIECE_FRYING) {
            if (work->mHeldPieceIndex != i) {
                gDeepFryPieces[i].mFryFrames++;
                if (gDeepFryPieces[i].mFryFrames ==
                    gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind]) {
                    SetPictureCell(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind * 9 + 6);
                } else if (gDeepFryPieces[i].mFryFrames ==
                           gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 2) {
                    SetPictureCell(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind * 9 + 7);
                } else if (gDeepFryPieces[i].mFryFrames ==
                           gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind] * 3) {
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i]);
                    gDeepFryPieces[i].mState = DEEP_FRY_PIECE_LOST;
                    gDeepFryPieces[i].mState |= DEEP_FRY_PIECE_SPLAT_DONE;
                    gDeepFryPieces[i].mState |= DEEP_FRY_PIECE_BURNT;
                    SetPictureAnim(gDeepFryPieces[i].mPicture, gDeepFryPieces[i].mKind + 0x10);
                    work->mDoneCount++;
                    work->mFryingCount--;
                    work->mFrySlotMask &= gDeepFryPieces[i].mSlotBit ^ 0xffff;
                    work->mInOilCount--;
                    if (work->mInOilCount == 0) {
                        StopSound(0x46);
                        PlaySoundEffect(0x47);
                    }
                    PlaySoundEffect(0x1b);
                    break;
                }
                if (work->mDragging == FALSE && IsPictureDown(gDeepFryPieces[i].mPicture, 0) != 0) {
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i]);
                    gDeepFryPieces[i].mFryFrames +=
                        gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind];
                    gDeepFryPieces[i].mDoneness =
                        gDeepFryPieces[i].mFryFrames /
                        gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind];
                    work->mDragging = TRUE;
                    work->mHeldPieceIndex = i;
                    work->mFryingCount--;
                    gDeepFryPieces[i].mPicture->mPriority = 0;
                    work->mFrySlotMask &= gDeepFryPieces[i].mSlotBit ^ 0xffff;
                    work->mInOilCount--;
                    PlaySoundEffect(0xb);
                    if (work->mInOilCount == 0) {
                        StopSound(0x46);
                        PlaySoundEffect(0x47);
                    }
                }
            } else if (work->mHeldPieceIndex == i) {
                if (touch->mTouch == 1) {
                    gDeepFryPieces[i].mPicture->mX = touch->mX;
                    gDeepFryPieces[i].mPicture->mY = touch->mY;
                } else {
                    work->mHeldPieceIndex = -1;
                    work->mDragging = FALSE;
                    gDeepFryPieces[i].mState = DEEP_FRY_PIECE_LET_GO;
                    if (!(gDeepFryServeRect.mLeft <= gDeepFryPieces[i].mPicture->mX &&
                          gDeepFryPieces[i].mPicture->mX <= gDeepFryServeRect.mRight &&
                          gDeepFryServeRect.mTop <= gDeepFryPieces[i].mPicture->mY &&
                          gDeepFryPieces[i].mPicture->mY <= gDeepFryServeRect.mBottom)) {
                        PlaySoundEffect(0x19);
                    }
                }
            }
        } else if (gDeepFryPieces[i].mState == DEEP_FRY_PIECE_LET_GO) {
            if (gDeepFryServeRect.mLeft <= gDeepFryPieces[i].mPicture->mX &&
                gDeepFryPieces[i].mPicture->mX <= gDeepFryServeRect.mRight &&
                gDeepFryServeRect.mTop <= gDeepFryPieces[i].mPicture->mY &&
                gDeepFryPieces[i].mPicture->mY <= gDeepFryServeRect.mBottom) {
                gDeepFryPieces[i].mState = DEEP_FRY_PIECE_SERVED;
                gDeepFryPieces[i].mPicture->mPriority = 0x15 - work->mServedCount;
                if ((work->mFlags & DEEP_FRY_SERVE_EFFECT) == 0) {
                    gDeepFryPictures.mServeEffectPicture =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[3], 2, -1, PICTURE_SCALED);
                    PlacePicture(gDeepFryPictures.mServeEffectPicture, 0x32, 0x78, 0x18);
                    work->mFlags |= DEEP_FRY_SERVE_EFFECT;
                }
                if (gDeepFryPieces[i].mDoneness == DEEP_FRY_DONENESS_PERFECT) {
                    IncrementPieceCounter();
                }
                work->mServedCount++;
                work->mDoneCount++;
            } else if (gDeepFryPieces[i].mPicture->mY < 0x8c) {
                gDeepFryPieces[i].mPicture->mY += 5;
            } else {
                gDeepFryPieces[i].mState = DEEP_FRY_PIECE_LOST;
                work->mDoneCount++;
            }
        } else if (gDeepFryPieces[i].mState != DEEP_FRY_PIECE_SERVED &&
                   (gDeepFryPieces[i].mState & DEEP_FRY_PIECE_LOST) != 0) {
            if ((gDeepFryPieces[i].mState & DEEP_FRY_PIECE_BURNT) != 0) {
                if ((gDeepFryPieces[i].mState & DEEP_FRY_PIECE_GONE) == 0) {
                    gDeepFryPieces[i].mPicture->mY++;
                    if (gDeepFryPieces[i].mPicture->mY >= 0x50) {
                        gDeepFryPieces[i].mState |= DEEP_FRY_PIECE_GONE;
                    }
                }
            } else if ((gDeepFryPieces[i].mState & DEEP_FRY_PIECE_SPLAT_DONE) == 0) {
                gDeepFryPieces[i].mPicture->mY += 5;
                if (gDeepFryPieces[i].mPicture->mY >= 0x8c) {
                    SetPictureAnim(
                        gDeepFryPieces[i].mPicture,
                        gDeepFryPieces[i].mKind * 4 + 6 +
                            gDeepFryPieces[i].mFryFrames /
                                gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[gDeepFryPieces[i].mKind]);
                    gDeepFryPieces[i].mPicture->mPriority = 1;
                    gDeepFryPictures.mPictures[i + 0x19] =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 0xf, 0);
                    PlacePicture(gDeepFryPictures.mPictures[i + 0x19], gDeepFryPieces[i].mPicture->mX,
                                 gDeepFryPieces[i].mPicture->mY, (s16) (gDeepFryPieces[i].mPicture->mPriority + 1));
                    gDeepFryPictures.mPictures[i + 0xf] =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, 0xe, 0);
                    PlacePicture(gDeepFryPictures.mPictures[i + 0xf], gDeepFryPieces[i].mPicture->mX,
                                 gDeepFryPieces[i].mPicture->mY, gDeepFryPieces[i].mPicture->mPriority);
                    gDeepFryPieces[i].mState |= DEEP_FRY_PIECE_SPLAT_DONE;
                }
            } else if ((gDeepFryPieces[i].mState & DEEP_FRY_PIECE_GONE) == 0 &&
                       IsPictureAnimFinished(gDeepFryPieces[i].mPicture) != 0) {
                FreePictureAndClearPointer(&gDeepFryPieces[i].mPicture);
                FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0x19]);
                FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0xf]);
                gDeepFryPieces[i].mState |= DEEP_FRY_PIECE_GONE;
            }
        }
    }
    if ((work->mFlags & DEEP_FRY_SERVE_EFFECT) != 0) {
        gDeepFryPictures.mServeEffectPicture->mScaleX += 0x46;
        gDeepFryPictures.mServeEffectPicture->mScaleY += 0x32;
        if (gDeepFryPictures.mServeEffectPicture->mScaleX >= 0x1fa0) {
            work->mFlags &= (0xffff & ~DEEP_FRY_SERVE_EFFECT);
        }
    }
    if (work->mDoneCount < work->mPieceCount) {
        return;
    }
    if (work->mServedCount >= work->mPieceCount) {
        for (i = 0; i < work->mPieceCount; i++) {
            if (gDeepFryPieces[i].mDoneness != DEEP_FRY_DONENESS_PERFECT) {
                allPerfect = FALSE;
            }
        }
        if (allPerfect == TRUE) {
            result = STEP_RESULT_GOOD;
        } else {
            result = STEP_RESULT_FAIR;
        }
    } else if (work->mPieceCount >= 2 && work->mServedCount >= work->mPieceCount / 2) {
        result = STEP_RESULT_FAIR;
    } else {
        result = STEP_RESULT_POOR;
    }
    RecordStepResultWrapper(result);
    work->mUpdateCallback = DeepFryWaitEnd;
}

// Keeps the serve effect and fallen pieces animating while it waits for the step to end.
void DeepFryWaitEnd(void) {
    struct DeepFryWork *work;
    struct Picture *effect;
    struct Picture *grownEffect;
    s32 i;
    s32 underImage;
    struct DeepFryPiece *piece;
    s32 underFlags;
    s32 overFlags;
    s32 overImage;
    s32 state;
    struct Picture *falling;
    struct Picture *fallen;
    s32 kind;
    s32 underIndex;
    struct Picture *underPiece;
    s32 overIndex;
    struct Picture *overPiece;
    struct Picture *sinking;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & DEEP_FRY_SERVE_EFFECT) != 0) {
        effect = gDeepFryPictures.mServeEffectPicture;
        effect->mScaleX = effect->mScaleX + 0x50;
        grownEffect = gDeepFryPictures.mServeEffectPicture;
        grownEffect->mScaleY = grownEffect->mScaleY + 0x28;
        if (gDeepFryPictures.mServeEffectPicture->mScaleX >= 0x1fa0) {
            work->mFlags = work->mFlags & (0xffff & ~DEEP_FRY_SERVE_EFFECT);
        }
    }
    i = 0;
    if (work->mPieceCount > 0) {
        underImage = 0xf;
        piece = gDeepFryPieces;
        underFlags = 0;
        overFlags = 0;
        overImage = 0xe;
        do {
            state = piece->mState;
            if ((state & DEEP_FRY_PIECE_LOST) != 0) {
                if ((state & DEEP_FRY_PIECE_BURNT) != 0) {
                    if ((state & DEEP_FRY_PIECE_GONE) == 0) {
                        sinking = piece->mPicture;
                        sinking->mY = sinking->mY + 1;
                        if (piece->mPicture->mY >= 0x50) {
                            piece->mState = piece->mState | DEEP_FRY_PIECE_GONE;
                        }
                    }
                } else if ((state & DEEP_FRY_PIECE_SPLAT_DONE) == 0) {
                    falling = piece->mPicture;
                    falling->mY = falling->mY + 5;
                    fallen = piece->mPicture;
                    if (fallen->mY >= 0x8c) {
                        kind = piece->mKind;
                        SetPictureAnim(fallen, (kind << 2) + 6 +
                                                   piece->mFryFrames /
                                                       gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[kind]);
                        piece->mPicture->mPriority = 1;
                        underIndex = i + 0x19;
                        gDeepFryPictures.mPictures[underIndex] =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, underImage, underFlags);
                        underPiece = piece->mPicture;
                        PlacePicture(gDeepFryPictures.mPictures[underIndex], underPiece->mX, underPiece->mY,
                                     (s16) (underPiece->mPriority + 1));
                        overIndex = i + 0xf;
                        gDeepFryPictures.mPictures[overIndex] =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFryFiles[1], -1, overImage, overFlags);
                        overPiece = piece->mPicture;
                        PlacePicture(gDeepFryPictures.mPictures[overIndex], overPiece->mX, overPiece->mY,
                                     (s16) (overPiece->mPriority - 1));
                        piece->mState = piece->mState | DEEP_FRY_PIECE_SPLAT_DONE;
                    }
                } else if ((state & DEEP_FRY_PIECE_GONE) == 0 && IsPictureAnimFinished(piece->mPicture) != 0) {
                    FreePictureAndClearPointer(&piece->mPicture);
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0x19]);
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0xf]);
                    piece->mState = piece->mState | DEEP_FRY_PIECE_GONE;
                }
            }
            piece++;
            i++;
        } while (i < work->mPieceCount);
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
