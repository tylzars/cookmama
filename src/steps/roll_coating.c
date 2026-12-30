#include "steps/roll_coating.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] sp00
// [1] sp10
// [2] main font
// [3] font
struct PictureFiles gRollCoatingFiles[4];

struct Picture *gRollCoatingPictures[0xb];

void RollCoatingInit(void) {
    struct SceneTask *work;
    struct CookingState *cooking;
    s32 variant;
    struct StageProgress *stage;

    work = GetCurrentTask();
    cooking = GetCooking();
    gRollCoatingCooking = cooking;
    variant = cooking->mStepVariant;
    if (variant >= 6) {
        variant = 5;
    }
    gRollCoatingVariant = variant;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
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
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(RollCoatingStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = RollCoatingExit;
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
struct RollCoatingVariant gRollCoatingVariants[6] = {{1, 4, 10, 20, 2880}, {1, 8, 11, 10, 3360}, {1, 5, 12, 15, 2700},
                                                     {1, 6, 13, 10, 2520}, {1, 5, 14, 15, 2700}, {1, 8, 15, 10, 3360}};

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
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg00_a01b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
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
    LoadPictureFiles(&pictureNames[0], &gRollCoatingFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gRollCoatingFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gRollCoatingFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gRollCoatingFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RollCoatingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRollCoatingFiles;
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
    struct RollCoatingWork *work;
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
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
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
    return PrintStepTitle(&gRollCoatingFiles[3]);
}

void RollCoatingCreatePictures(void) {
    s32 i;
    s16 baseY;

    GetCurrentTask();
    baseY = 0x60 - (gRollCoatingVariants[gRollCoatingVariant].mPieceCount - 1) * 0x19;
    for (i = 0; i < gRollCoatingVariants[gRollCoatingVariant].mPieceCount; i++) {
        gRollCoatingPictures[i + 8] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[1], 0, -1, 0);
        PlacePicture(gRollCoatingPictures[i + 8], 0x80, baseY + i * 0x28, 0x14 - i * 2);
        gRollCoatingPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[1], 0x10, -1, 0);
        PlacePicture(gRollCoatingPictures[i], 0x80, baseY + i * 0x28, 0x13 - i * 2);
    }
    gRollCoatingPictures[0xa] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[0], 0, -1, 0);
    PlacePicture(gRollCoatingPictures[0xa], 0x80, 0x60, 0x1e);
    for (i = 0; i < 6; i++) {
        gRollCoatingPictures[i + 2] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[0], 1, -1, i % 2 == 0 ? (u16) 0 : (u16) 0x10);
        PlacePicture(gRollCoatingPictures[i + 2], -0x64, 0x60, 0x1e);
    }
}

struct RollCoatingPiece gRollCoatingPieces[2];
s32 gRollCoatingVariant;
struct StageProgress *gRollCoatingStage;

struct CookingState *gRollCoatingCooking;

void RollCoatingPlay(void) {
    struct RollCoatingWork *work;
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
    struct RollCoatingRollWork *rollWork;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mDoneCount >= gRollCoatingVariants[gRollCoatingVariant].mGoal &&
        gRollCoatingCooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        RecordStepResultWrapper(STEP_RESULT_GOOD);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = RollCoatingWaitEnd;
        return;
    }
    if (work->mRollingCount == 0 && GetClockState() == CLOCK_TIME_UP) {
        cooking = gRollCoatingCooking;
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mDoneCount;
            gRollCoatingCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
            RecordStepResultWrapper(STEP_RESULT_GOOD);
        } else {
            goal = gRollCoatingVariants[gRollCoatingVariant].mGoal;
            if (work->mDoneCount >= goal / 2) {
                RecordStepResultWrapper(STEP_RESULT_FAIR);
            } else {
                RecordStepResultWrapper(STEP_RESULT_POOR);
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
        work->mFlags = flags & (0xffff & ~ROLL_COATING_PRESSED);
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
    work->mFlags = work->mFlags & (0xffff & ~ROLL_COATING_PRESSED);
    gRollCoatingPieces[(s16) work->mPieceIndex].mFlags |= ROLL_COATING_PIECE_ROLLING;
    endX = touch->mX;
    rightLimit = work->mPressX + 0xa;
    if (rightLimit < endX) {
        gRollCoatingPieces[(s16) work->mPieceIndex].mRollDirection = ROLL_COATING_ROLL_RIGHT;
    } else {
        gRollCoatingPieces[(s16) work->mPieceIndex].mRollDirection = ROLL_COATING_ROLL_LEFT;
    }
    pressedIndex = work->mPieceIndex;
    if (gRollCoatingPieces[(s16) pressedIndex].mRollDirection == ROLL_COATING_ROLL_RIGHT) {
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
    coatAnim = gRollCoatingPieces[rolledIndex].mRollDirection == ROLL_COATING_ROLL_LEFT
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
    rollWork = (struct RollCoatingRollWork *) AddTask(RollCoatingRollPiece, 0x15);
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
    gRollCoatingPieces[(s16) work->mPieceIndex].mRollFrames++;
    gRollCoatingPictures[work->mPieceIndex + 8]->mX +=
        gRollCoatingPieces[(s16) work->mPieceIndex].mRollDirection == ROLL_COATING_ROLL_RIGHT ? 2 : -2;
    gRollCoatingPictures[work->mPieceIndex]->mX = gRollCoatingPictures[work->mPieceIndex + 8]->mX;
    index = work->mPieceIndex;
    if (gRollCoatingPieces[index].mRollFrames == 0xc) {
        SetPictureAnim(gRollCoatingPictures[index],
                       gRollCoatingPieces[index].mRollDirection == ROLL_COATING_ROLL_LEFT
                           ? (gRollCoatingPieces[index].mCoats[gRollCoatingPieces[index].mCoatSide ^ 1] /
                                  gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                              << 2) +
                                 7
                           : (gRollCoatingPieces[index].mCoats[gRollCoatingPieces[index].mCoatSide ^ 1] /
                                  gRollCoatingVariants[gRollCoatingVariant].mCoatPerLevel
                              << 2) +
                                 5);
    }
    if (gRollCoatingPieces[(s16) work->mPieceIndex].mRollFrames <= 0x1e) {
        return;
    }
    gRollCoatingPieces[(s16) work->mPieceIndex].mRollFrames = 0;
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
    gRollCoatingPieces[(s16) work->mPieceIndex].mFlags &= (0xffff & ~ROLL_COATING_PIECE_ROLLING);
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
    if (*work->mDoneCount < gRollCoatingVariants[gRollCoatingVariant].mGoal ||
        gRollCoatingCooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        gRollCoatingPictures[work->mPieceIndex + 8] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[1], 0, -1, 0);
        newIndex = work->mPieceIndex;
        PlacePicture(gRollCoatingPictures[newIndex + 8], 0x80, (s16) (baseY + newIndex * 0x28),
                     (s16) (0x14 - (newIndex << 1)));
        gRollCoatingPictures[work->mPieceIndex] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRollCoatingFiles[1], 0x10, -1, 0);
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
    struct RollCoatingWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
