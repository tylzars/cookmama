#include "steps/tear_leaf.h"
#include "fixed_arctangent.h"
#include "steps/rice_timer.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/knead.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "steps/draw_sauce.h"
#include "wireless/wireless_session.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

void (*gTearLeafNextScene)();
// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Font
struct PictureFiles gTearLeafFiles[3];

// How far a leaf must be pulled to come off.
#define TEAR_LEAF_PULL_DISTANCE 0x20
// A pull this far rips the leaf.
#define TEAR_LEAF_RIP_DISTANCE 0x28

void TearLeafInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gTearLeafNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 3;
    }
    TearLeafLoadScreen();
    TearLeafLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(TearLeafStart, 0x10);
    task->mUpdateCallback = TearLeafUpdate;
    task->mExitCallback = TearLeafExit;
    SetDisplaysOn(1);
}

void TearLeafUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gTearLeafNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gTearLeafNextScene = NULL;
    }
}

void TearLeafExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    TearLeafRelease();
}

s32 TearLeafLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", NULL, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 5, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void TearLeafLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG015_sp00.NCBR", "data/yama/sp/MG015_sp00.NCER", "data/yama/sp/MG015_sp00.NANR",
          "data/yama/sp/MG015_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG015_sp10.NCBR", "data/yama/sp/MG015_sp10.NCER", "data/yama/sp/MG015_sp10.NANR",
          "data/yama/sp/MG015_sp10.NCLR"}},
    };
    struct CookingState *cooking;
    s32 variant;
    s8 digit;

    cooking = GetCooking();
    variant = cooking->mStepVariant;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        variant = 0;
    } else if (variant >= 2) {
        variant = 0;
    }
    digit = variant + 0x30;
    (names[1].mSource.mNcbrName)[0x16] = digit;
    ((s8 *) names[1].mSource.mCellsName)[0x16] = digit;
    ((s8 *) names[1].mSource.mPaletteName)[0x16] = digit;
    LoadPictureFiles(&names[0], &gTearLeafFiles[0]);
    LoadPictureFiles(&names[1], &gTearLeafFiles[1]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gTearLeafFiles[2]);
}

void TearLeafRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gTearLeafFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void TearLeafStart(void) {
    void (**update)();
    struct CookingState *cooking;

    update = GetCurrentTask();
    cooking = GetCooking();
    PrintStepTitle(&gTearLeafFiles[2]);
    AddTask(InitClock, 0x15);
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount((s16) ((0xf - cooking->mStage.mStageIndex * 5) * 0x3c));
    } else {
        SetClockFrameCount(0x384);
    }
    ShowPieceCounter(0xf, 0xc);
    TearLeafCreatePictures();
    *update = TearLeafWaitStart;
}

void TearLeafCreatePictures(void) {
    struct TearLeafWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTearLeafFiles[1], 0, -1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x78;
    work->mPicture->mPriority = 0x20;
    for (i = 0; i < 0xc; i++) {
        work->mPieces[i] = (struct TearLeafPieceWork *) AddTask(TearLeafPieceInit, 0x10);
        work->mPieces[i]->mX = 0x80;
        work->mPieces[i]->mY = 0x78;
        work->mPieces[i]->mPieceIndex = i;
    }
}

void TearLeafWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0xa0, 0x58, 3, -1);
    *update = TearLeafPlay;
}

void TearLeafPlay(void) {
    struct TearLeafWork *work;
    s32 prevX;
    struct TouchState *touch;
    s32 top;
    struct TearLeafPieceWork *piece;
    s32 touchX;
    s32 currentX;
    s32 distance;
    s32 torn;

    work = GetCurrentTask();
    touch = GetTouch();
    top = 0xb - work->mTornCount;
    prevX = work->mPrevTouchX;
    if (prevX == 0) {
        if (IsPicturePressed(work->mPieces[top]->mPicture, 0) != 0) {
            SetYajiState(YAJI_STATE_HIDE2);
            work->mPrevTouchX = touch->mX;
        }
    } else if (touch->mTouch == 1) {
        piece = work->mPieces[top];
        if ((piece->mPieceIndex & 1) != 0) {
            touchX = touch->mX;
            if (prevX < touchX) {
                piece->mPullDistance = piece->mPullDistance + (touchX - prevX);
            }
        } else {
            currentX = touch->mX;
            if (prevX > currentX) {
                piece->mPullDistance = piece->mPullDistance + (prevX - currentX);
            }
        }
        distance = work->mPieces[top]->mPullDistance;
        if (distance >= TEAR_LEAF_PULL_DISTANCE) {
            if (distance < TEAR_LEAF_RIP_DISTANCE) {
                PlaySoundEffect(0x5b);
                work->mGoodCount = work->mGoodCount + 1;
                IncrementPieceCounter();
            } else {
                PlaySoundEffect(0x5c);
                if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
                    work->mRippedCount = work->mRippedCount + 1;
                }
            }
            work->mTornCount = work->mTornCount + 1;
            torn = work->mTornCount;
            if (torn < 0xc) {
                if ((torn & 1) != 0) {
                    ShowYaji(0x60, 0x58, -2, -1);
                } else {
                    ShowYaji(0xa0, 0x58, -3, -1);
                }
            }
            work->mPrevTouchX = 0;
        } else {
            work->mPrevTouchX = touch->mX;
        }
    } else {
        SetYajiState(YAJI_STATE_BLINK_LATER);
        work->mPrevTouchX = 0;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mTornCount != 0xc && work->mRippedCount == 0) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = TearLeafWaitEnd;
}

void TearLeafWaitEnd(void) {
    struct TearLeafWork *work;
    struct CookingState *cooking;
    s32 good;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0x3c) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mGoodCount == 0xc) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            good = work->mGoodCount;
            if (good == 0xc) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (good >= 9) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gTearLeafNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void TearLeafPieceInit(void) {
    struct TearLeafPieceWork *piece;
    s32 index;
    s32 pieceIndex;
    struct Picture *picture;

    piece = GetCurrentTask();
    index = piece->mPieceIndex;
    piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTearLeafFiles[1], index % 2 + (index / 4 << 1) + 1, -1,
                                    PICTURE_SCALED | PICTURE_ROTATED | PICTURE_CELL_BOUNDS);
    piece->mPicture->mX = piece->mX;
    piece->mPicture->mY = piece->mY;
    piece->mPicture->mPriority = 0x16 - piece->mPieceIndex;
    pieceIndex = piece->mPieceIndex;
    if (pieceIndex % 4 < 2) {
        piece->mPicture->mScaleY = 0xeaa;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
    }
    piece->mUpdateCallback = AdvanceTearLeafPiecePull;
}

void AdvanceTearLeafPiecePull(void) {
    struct TearLeafPieceWork *piece;
    s32 distanceOrAnim;
    s32 pulled;
    struct Picture *rippedMark;
    s32 index;
    struct Picture *leaf;
    struct Picture *goodMark;
    s32 goodIndex;

    piece = GetCurrentTask();
    distanceOrAnim = piece->mPullDistance;
    if (distanceOrAnim == 0) {
        return;
    }
    if (distanceOrAnim > TEAR_LEAF_PULL_DISTANCE) {
        distanceOrAnim = TEAR_LEAF_PULL_DISTANCE;
    }
    if ((piece->mPieceIndex & 1) != 0) {
        piece->mPicture->mAngle = distanceOrAnim * 0x1fff / TEAR_LEAF_PULL_DISTANCE;
    } else {
        piece->mPicture->mAngle = 0xffff - distanceOrAnim * 0x1fff / TEAR_LEAF_PULL_DISTANCE;
    }
    pulled = piece->mPullDistance;
    if (pulled < TEAR_LEAF_PULL_DISTANCE) {
        return;
    }
    if (pulled >= TEAR_LEAF_RIP_DISTANCE) {
        distanceOrAnim = (piece->mPieceIndex & 1) != 0 ? 3 : 2;
        rippedMark = CreatePicture(PICTURE_KIND_3D_CELL, &gTearLeafFiles[0], 0, distanceOrAnim, PICTURE_FREE_AT_END);
        index = piece->mPieceIndex;
        if ((index & 1) != 0) {
            rippedMark->mX = piece->mPicture->mX + 0x40 - ((0xb - index) / 2 << 3);
        } else {
            rippedMark->mX = piece->mPicture->mX - 0x40 + ((0xb - index) / 2 << 3);
        }
        rippedMark->mY = piece->mPicture->mY - 0x18 - (piece->mPieceIndex / 2 << 3);
        leaf = piece->mPicture;
        SetPictureAnim(leaf, leaf->mImageIndex - 1);
        piece->mIsRipped = TRUE;
    } else {
        distanceOrAnim = (piece->mPieceIndex & 1) == 0;
        goodMark = CreatePicture(PICTURE_KIND_3D_CELL, &gTearLeafFiles[0], 0, distanceOrAnim, PICTURE_FREE_AT_END);
        goodIndex = piece->mPieceIndex;
        if ((goodIndex & 1) != 0) {
            goodMark->mX = piece->mPicture->mX + 0x10 - ((0xb - goodIndex) / 2 << 3);
        } else {
            goodMark->mX = piece->mPicture->mX - 0x10 + ((0xb - goodIndex) / 2 << 3);
        }
        goodMark->mY = piece->mPicture->mY - 0x18 - (piece->mPieceIndex / 2 << 3);
    }
    piece->mUpdateCallback = AdvanceTearLeafPieceWait;
    piece->mPullDistance = 0;
}

void AdvanceTearLeafPieceWait(void) {
    struct TearLeafPieceWork *piece;

    piece = GetCurrentTask();
    piece->mStateFrames = piece->mStateFrames + 1;
    if (piece->mStateFrames != 8) {
        return;
    }
    piece->mStateFrames = 0;
    if (piece->mIsRipped == TRUE) {
        piece->mUpdateCallback = AdvanceTearLeafPieceFadeOut;
    } else {
        piece->mUpdateCallback = AdvanceTearLeafPieceSlideOff;
    }
}

void AdvanceTearLeafPieceSlideOff(void) {
    struct TearLeafPieceWork *piece;
    s32 frames;
    s32 angle;
    s32 offsetX;
    s32 leftAngle;
    s32 leftOffsetX;
    s32 scaled;

    piece = GetCurrentTask();
    frames = piece->mStateFrames;
    if (frames == 0x20) {
        return;
    }
    piece->mStateFrames = frames + 1;
    if ((piece->mPieceIndex & 1) != 0) {
        angle = piece->mStateFrames << 0xe;
        offsetX = FX_SinIdx(angle / 32) << 6;
        piece->mPicture->mX = offsetX / 0x1000 + 0x80;
    } else {
        leftAngle = piece->mStateFrames << 0xe;
        leftOffsetX = FX_SinIdx(leftAngle / 32) << 6;
        piece->mPicture->mX = 0x80 - leftOffsetX / 0x1000;
    }
    scaled = piece->mStateFrames * 0x1f;
    piece->mPicture->mAlpha = 0x1f - scaled / 0x20;
}

#define KNEAD_DRAG_IDLE 0
#define KNEAD_DRAG_ACTIVE 1
#define KNEAD_DRAG_DONE 2

void AdvanceTearLeafPieceFadeOut(void) {
    struct TearLeafPieceWork *piece;
    s32 frames;
    s32 scaled;

    piece = GetCurrentTask();
    frames = piece->mStateFrames;
    if (frames == 0x20) {
        return;
    }
    piece->mStateFrames = frames + 1;
    scaled = piece->mStateFrames * 0x1f;
    piece->mPicture->mAlpha = 0x1f - scaled / 0x20;
}
