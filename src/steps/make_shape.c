#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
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
#include "animation_controller_frame_playback.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "steps/slice.h"

#define DRAW_SAUCE_MAX_DOTS 0xb4

#pragma opt_strength_reduction off

// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Ksp01
// 3: Font
struct PictureFiles gMakeShapeFiles[4];

void MakeShapeInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gMakeShapeNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 0xf;
    }
    MakeShapeLoadScreen();
    MakeShapeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(MakeShapeStart, 0x10);
    task->mUpdateCallback = MakeShapeUpdate;
    task->mExitCallback = MakeShapeExit;
    SetDisplaysOn(1);
}

void MakeShapeUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gMakeShapeNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gMakeShapeNextScene = NULL;
    }
}

void MakeShapeExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    MakeShapeRelease();
}

s32 MakeShapeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void MakeShapeLoad(void) {
    struct PictureFileNames fileNames[3] = {
        {{0, 0, "data/yama/sp/MG010_sp00.NCBR", "data/yama/sp/MG010_sp00.NCER", "data/yama/sp/MG010_sp00.NANR",
          "data/yama/sp/MG010_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG010_sp10.NCBR", "data/yama/sp/MG010_sp10.NCER", 0, "data/yama/sp/MG010_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };
    s32 variant;
    s8 digit;

    variant = GetCooking()->mStepVariant;
    if (variant >= 2) {
        variant = 0;
    }
    digit = variant + 0x30;
    (fileNames[1].mSource.mNcbrName)[0x16] = digit;
    ((s8 *) fileNames[1].mSource.mCellsName)[0x16] = digit;
    ((s8 *) fileNames[1].mSource.mPaletteName)[0x16] = digit;
    LoadPictureFiles(&fileNames[0], &gMakeShapeFiles[0]);
    LoadPictureFiles(&fileNames[1], &gMakeShapeFiles[1]);
    LoadPictureFiles(&fileNames[2], &gMakeShapeFiles[2]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gMakeShapeFiles[3]);
}

void MakeShapeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gMakeShapeFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void MakeShapeStart(void) {
    struct MakeShapeWork *work;
    s32 i;
    struct MakeShapePieceWork *piece;

    work = GetCurrentTask();
    PrintStepTitle(&gMakeShapeFiles[3]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x5dc);
    }
    ShowPieceCounter(0xa, 5);
    MakeShapeCreatePictures();
    for (i = 1; i < 5; i++) {
        piece = (struct MakeShapePieceWork *) AddTask(MakeShapePieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    work->mUpdateCallback = MakeShapeWaitStart;
}

void MakeShapeCreatePictures(void) {
    struct MakeShapeWork *work;

    work = GetCurrentTask();
    work->mLeftHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[0], 2, -1, 0);
    work->mLeftHandPicture->mX = 0x38;
    work->mLeftHandPicture->mY = 0x78;
    work->mLeftHandPicture->mPriority = 0xf;
    work->mRightHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[0], 3, -1, 0);
    work->mRightHandPicture->mX = 0xc8;
    work->mRightHandPicture->mY = 0x78;
    work->mRightHandPicture->mPriority = 0xf;
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[1], 0, -1, 0);
    work->mFoodPicture->mX = 0xe0;
    work->mFoodPicture->mY = 0x60;
    work->mFoodPicture->mPriority = 0x14;
    work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[2], 0, -1, 0);
    work->mBackPicture->mX = 0x80;
    work->mBackPicture->mY = 0x60;
    work->mBackPicture->mPriority = 0x32;
}

void (*gMakeShapeNextScene)();

void MakeShapeWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0xc0, 0x60, 2, -1);
    *update = MakeShapePlay;
}

// Tosses the food from one hand to the other; thirteen tosses make one shape.
void MakeShapePlay(void) {
    struct MakeShapeWork *work;
    struct TouchState *touch;
    s32 state;
    BOOL done;
    s32 shown;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mState;
    done = FALSE;
    if (state == MAKE_SHAPE_WAIT_GRAB) {
        if ((work->mTossCount & 1) == 1) {
            if (IsPictureDown(work->mLeftHandPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        } else {
            if (IsPictureDown(work->mRightHandPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        }
    } else if (state == MAKE_SHAPE_SWIPE) {
        if (touch->mTouch == 0) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
            work->mState = MAKE_SHAPE_WAIT_GRAB;
        } else if ((work->mTossCount & 1) == 1) {
            if (touch->mX > work->mTouchStartX) {
                work->mState = state + 1;
            }
        } else {
            if (touch->mX < work->mTouchStartX) {
                work->mState = state + 1;
            }
        }
    } else if (state == MAKE_SHAPE_THROW) {
        if ((work->mTossCount & 1) == 1) {
            SetPictureAnim(work->mLeftHandPicture, 0);
            SetPictureAnim(work->mRightHandPicture, 3);
        } else {
            SetPictureAnim(work->mLeftHandPicture, 1);
            SetPictureAnim(work->mRightHandPicture, 2);
        }
        work->mState++;
    } else if (state == MAKE_SHAPE_IN_AIR) {
        work->mStateFrames++;
        if (work->mStateFrames == 5) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            if ((work->mTossCount & 1) == 1) {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 1);
            } else {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 2);
            }
            work->mFoodPicture->mX = 0x80;
            work->mStateFrames = 0;
            work->mState++;
        }
    } else if (state == MAKE_SHAPE_CATCH) {
        work->mStateFrames++;
        if (work->mStateFrames == 2) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            SetPictureCell(work->mFoodPicture, shown / 3 * 3);
            work->mFoodPicture->mX = (work->mTossCount & 1) == 1 ? 0xe0 : 0x20;
            work->mStateFrames = 0;
            PlaySoundEffect(0x4f);
            work->mTossCount++;
            if (work->mTossCount == 0xd) {
                work->mTossCount = 0;
                work->mState++;
            } else {
                if ((work->mTossCount & 1) == 1) {
                    ShowYaji(0x40, 0x60, -3, -1);
                } else {
                    ShowYaji(0xc0, 0x60, -2, -1);
                }
                work->mState = MAKE_SHAPE_WAIT_GRAB;
            }
        }
    } else if (state == MAKE_SHAPE_FINISH) {
        if (work->mStateFrames == 0) {
            if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            } else if (work->mShapeCount < 4) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            }
        }
        work->mStateFrames++;
        if (work->mStateFrames <= 0x18 && work->mTossCount != 0) {
            work->mRightHandPicture->mX = 0xc8 - FX_SinIdx((work->mStateFrames << 0xf) / 0x18) * 0x30 / 0x1000;
        }
        work->mLeftHandPicture->mX = 0x38 - FX_SinIdx((work->mStateFrames << 0xf) / 0x1e) * 0x40 / 0x1000;
        if (work->mStateFrames <= 0x10) {
            if (work->mStateFrames == 0x10) {
                SetPictureAnim(work->mLeftHandPicture, 0);
                work->mShapeCount++;
                IncrementPieceCounter();
            }
            work->mFoodPicture->mX = 0x20 - FX_SinIdx((work->mStateFrames << 0xf) / 0x1e) * 0x40 / 0x1000;
        } else if (work->mStateFrames == 0x19) {
            SetPictureCell(work->mFoodPicture, 0);
            work->mFoodPicture->mX = 0xe0;
        } else if (work->mStateFrames == 0x1e) {
            work->mTossCount = 0;
            work->mStateFrames = 0;
            work->mState = MAKE_SHAPE_WAIT_GRAB;
            ShowYaji(0xc0, 0x60, -2, -1);
        }
    }
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        if (GetClockState() == CLOCK_TIME_UP && work->mState < MAKE_SHAPE_THROW) {
            done = TRUE;
        }
    } else if ((GetClockState() == CLOCK_TIME_UP && work->mState < MAKE_SHAPE_THROW) || work->mShapeCount == 5) {
        done = TRUE;
    }
    if (done != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    if (IsPictureAnimFinished(work->mLeftHandPicture) == 0) {
        work->mLeftHandPicture->mCellAnim->mActive = 0;
    }
    if (IsPictureAnimFinished(work->mRightHandPicture) == 0) {
        work->mRightHandPicture->mCellAnim->mActive = 0;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MakeShapeWaitEnd;
}

void MakeShapeWaitEnd(void) {
    struct MakeShapeWork *work;
    struct CookingState *cooking;
    s32 shapes;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mShapeCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            shapes = work->mShapeCount;
            if (shapes == 5) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (shapes >= 4) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gMakeShapeNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

static inline u16 MakeShapeRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void MakeShapePieceInit(void) {
    struct MakeShapePieceWork *work;
    s32 angle;
    s32 radius;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[1], 0xd, -1, 0);
    work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeFiles[1], 0xe, -1, 0);
    angle = (u16) ((work->mIndex << 0x10) / 5);
    radius = MakeShapeRandom(8) + 0x10;
    work->mPicture->mX = radius * FX_SinIdx(angle) / 0x1000 + 0x80;
    radius = MakeShapeRandom(8) + 8;
    work->mPicture->mY = radius * FX_CosIdx(angle) / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x1e;
    work->mBackPicture->mX = work->mPicture->mX;
    work->mBackPicture->mY = work->mPicture->mY;
    work->mBackPicture->mPriority = 0x28;
    work->mUpdateCallback = AdvanceMakeShapePiece;
}

void AdvanceMakeShapePiece(void) {
    struct MakeShapePieceWork *work;

    work = GetCurrentTask();
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        return;
    }
    if (work->mWork->mShapeCount != work->mIndex) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAndClearPointer(&work->mPicture);
    FreePictureAndClearPointer(&work->mBackPicture);
    work->mRemoveRequested = TRUE;
}
