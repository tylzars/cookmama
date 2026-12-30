#include "steps/grate.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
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
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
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
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] sp00
// [1] font
struct PictureFiles gGrateFiles[2];

void GrateInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gGrateNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 3;
        gGrateVariant = 1;
    } else {
        gGrateVariant = cooking->mStepVariant;
    }
    GrateLoadScreen();
    GrateLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(GrateStart, 0x10);
    task->mUpdateCallback = GrateUpdate;
    task->mExitCallback = GrateExit;
    SetDisplaysOn(1);
}

void GrateUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gGrateNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gGrateNextScene = NULL;
    }
}

void GrateExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    GrateRelease();
}

s32 GrateLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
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

void GrateLoad(void) {
    struct PictureFileNames *fileNamesPointer;
    struct PictureFileNames fileNames = {{0,
                                          0,
                                          "data/yama/sp/MG008_sp00.NCBR",
                                          "data/yama/sp/MG008_sp00.NCER",
                                          "data/yama/sp/MG008_sp00.NANR",
                                          "data/yama/sp/MG008_sp00.NCLR",
                                          {0},
                                          97280}};

    fileNamesPointer = &fileNames;
    LoadPictureFiles(fileNamesPointer, &gGrateFiles[0]);
    CreateCookUPictures(0);
    LoadYaji();
    CreateSharedYaji(1);
    LoadFontFiles(FONT_SCREEN_SUB, &gGrateFiles[1]);
}

s32 gGrateVariant = 0;

void GrateRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gGrateFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 2);
}

void GrateStart(void) {
    struct GrateWork *work;

    work = GetCurrentTask();
    PrintStepTitle(&gGrateFiles[1]);
    AddTask(InitClock, 0x15);
    work->mGoalAmount = 0x800;
    SetClockFrameCount(0x708);
    GrateCreatePictures();
    ((struct GratePileWork *) AddTask(GratePileInit, 0x16))->mGrate = work;
    work->mUpdateCallback = GrateWaitStart;
}

void GrateCreatePictures(void) {
    struct GrateWork *work;
    s32 value;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gGrateFiles[0], 0, -1, 0);
    work->mFoodPicture->mPriority = 0x18;
    if (gGrateVariant == 1) {
        work->mFoodPicture->mX = 0x60;
        work->mFoodPicture->mY = 0x22;
        SetImagePictureRect(work->mFoodPicture, 0, 0, 0x40, 0x60);
        work->mFoodPicture->mQuad->mPaletteNumber = 2;
    } else {
        work->mFoodPicture->mX = 0x6c;
        work->mFoodPicture->mY = 0x52;
        SetImagePictureRect(work->mFoodPicture, 0x40, 0, 0x28, 0x30);
        work->mFoodPicture->mQuad->mPaletteNumber = 4;
    }
    work->mBoxPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateFiles[0], 0, -1, 0);
    work->mBoxPicture->mX = 0x80;
    work->mBoxPicture->mY = 0xa0;
    work->mBoxPicture->mPriority = 0x1e;
    work->mGraterPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateFiles[0], 1, -1, 0);
    work->mGraterPicture->mX = 0x80;
    work->mGraterPicture->mY = 0x60;
    value = 0x16;
    work->mGraterPicture->mPriority = value;
    value = gGrateVariant == 1 ? 2 : 0xb;
    work->mGratedAmountPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateFiles[0], value, -1, 0);
    work->mGratedAmountPicture->mX = 0x80;
    work->mGratedAmountPicture->mY = 0xd8;
    work->mGratedAmountPicture->mPriority = 0x18;
}

void (*gGrateNextScene)();

void GrateWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiEx(0x80, 0x70, 0, 7, 0);
    *update = GratePlay;
}

void GratePlay(void) {
    struct GrateWork *work;

    work = GetCurrentTask();
    GrateDragFood();
    if (work->mGratedAmount < work->mGoalAmount && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = GrateWaitEnd;
}

// The food follows the touch sideways; the distance moved sets the amount grated.
void GrateDragFood(void) {
    struct GrateWork *work;
    struct CookingState *cooking;
    s32 grabOffset;
    struct TouchState *touch;
    s32 foodX;
    s32 maxX;
    struct Picture *food;
    s32 prevX;
    s32 moveX;
    s32 stage;
    s32 i;
    s32 amount;
    s32 distance;
    s32 goal;
    struct RandomState *random;
    struct GrateShavingWork *shaving;
    s32 rise;
    s32 gratedRise;
    s32 smallRise;

    work = GetCurrentTask();
    cooking = GetCooking();
    touch = GetTouch();
    grabOffset = work->mGrabOffsetX;
    if (grabOffset == 0) {
        if (IsPictureDown(work->mFoodPicture, 0) == 0) {
            return;
        }
        SetYajiStateEx(2, 0);
        work->mGrabOffsetX = touch->mX - work->mFoodPicture->mX;
        work->mSoundDirection = GRATE_SOUND_NONE;
        return;
    }
    if (touch->mTouch == 1) {
        foodX = touch->mX - grabOffset;
        maxX = gGrateVariant == 1 ? 0x80 : 0x98;
        if (foodX < 0x40) {
            foodX = 0x40;
        } else if (foodX > maxX) {
            foodX = maxX;
        }
        food = work->mFoodPicture;
        prevX = food->mX;
        food->mX = foodX;
        moveX = foodX - prevX;
        if (work->mPileAmount != 0x200) {
            if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                stage = cooking->mStage.mStageIndex;
                amount = (moveX < 0 ? -moveX : moveX) / (stage + 4);
                work->mPileAmount = amount * (stage + 1) + work->mPileAmount;
            } else {
                distance = moveX < 0 ? -moveX : moveX;
                amount = distance / 4;
                work->mPileAmount = work->mPileAmount + amount;
            }
            if (work->mPileAmount >= 0x200) {
                ShowYajiAnimEx(0x80, 0x90, 1, 1);
                work->mPileAmount = 0x200;
            }
        } else {
            amount = (moveX < 0 ? -moveX : moveX) / 0x10;
        }
        work->mGratedAmount = work->mGratedAmount + amount;
        goal = work->mGoalAmount;
        if (work->mGratedAmount > goal) {
            work->mGratedAmount = goal;
        }
        if (amount != 0) {
            if (moveX > 0 && work->mSoundDirection != GRATE_SOUND_RIGHT) {
                PlaySoundEffect(0x4c);
                work->mSoundDirection = GRATE_SOUND_RIGHT;
            } else if (moveX < 0 && work->mSoundDirection != GRATE_SOUND_LEFT) {
                PlaySoundEffect(0x4d);
                work->mSoundDirection = GRATE_SOUND_LEFT;
            }
        }
        for (i = 0; i < amount; i++) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) == 0) {
                shaving = (struct GrateShavingWork *) AddTask(GrateShavingInit, 0x10);
                shaving->mX = work->mFoodPicture->mX + 0x20;
                shaving->mX = shaving->mX + (moveX > 0 ? i * -4 : i * 4);
                shaving->mY = 0xa0;
            }
        }
        if (gGrateVariant == 1) {
            rise = work->mGratedAmount * 0x38 / work->mGoalAmount;
            work->mFoodPicture->mY = rise + 0x22;
            SetImagePictureRect(work->mFoodPicture, 0, 0, 0x40, (u16) (0x60 - rise));
            gratedRise = (work->mGratedAmount << 5) / work->mGoalAmount;
        } else {
            smallRise = (work->mGratedAmount << 5) / work->mGoalAmount;
            work->mFoodPicture->mY = smallRise + 0x52;
            SetImagePictureRect(work->mFoodPicture, 0x40, 0, 0x28, (u16) (0x30 - smallRise));
            gratedRise = (work->mGratedAmount << 4) / work->mGoalAmount;
        }
        work->mGratedAmountPicture->mY = 0xd8 - gratedRise;
        return;
    }
    SetYajiStateEx(-1, 0);
    work->mGrabOffsetX = 0;
}

void GrateWaitEnd(void) {
    struct GrateWork *work;
    struct CookingState *cooking;
    s32 goal;
    s32 grated;
    s32 scaledGoal;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mEndFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mGratedAmount >= work->mGoalAmount) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            goal = work->mGoalAmount;
            grated = work->mGratedAmount;
            if (grated == goal) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scaledGoal = goal << 3;
                if (grated >= scaledGoal / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mEndFrames = work->mEndFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gGrateNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void GrateShavingInit(void) {
    struct GrateShavingWork *work;
    s32 imageBase;
    struct RandomState *random;

    work = GetCurrentTask();
    imageBase = gGrateVariant == 1 ? 0 : 3;
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateFiles[0], 0,
                                   imageBase + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10), 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0x1c;
    work->mUpdateCallback = AdvanceGrateShaving;
}

void AdvanceGrateShaving(void) {
    struct GrateShavingWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void GratePileInit(void) {
    struct GratePileWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gGrateFiles[0], gGrateVariant == 1 ? 3 : 0xc, -1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x58;
    work->mPicture->mPriority = 0x1c;
    work->mUpdateCallback = AdvanceGratePile;
}

void AdvanceGratePile(void) {
    struct GratePileWork *work;
    struct GrateWork *grate;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    work->mPicture->mY = (work->mGrate->mPileAmount << 3) / 0x200 + 0x58;
    grate = work->mGrate;
    if (grate->mPileAmount != 0x200) {
        return;
    }
    if (IsPicturePressed(grate->mBoxPicture, 0) == 0) {
        return;
    }
    SetYajiStateEx(4, 1);
    PlaySoundEffect(0x4e);
    SetPictureCell(work->mPicture, gGrateVariant == 1 ? 4 : 0xd);
    work->mUpdateCallback = AdvanceGratePileDrop;
    work->mGrate->mPileAmount = 0;
}

void AdvanceGratePileDrop(void) {
    struct GratePileWork *work;
    s32 frames;

    work = GetCurrentTask();
    work->mDropFrames = work->mDropFrames + 1;
    frames = work->mDropFrames;
    if (frames <= 0x10) {
        work->mPicture->mY = frames * 0x38 / 0x10 + 0x60;
        return;
    }
    work->mDropFrames = 0;
    work->mPicture->mY = 0x58;
    SetPictureCell(work->mPicture, gGrateVariant == 1 ? 3 : 0xc);
    work->mUpdateCallback = AdvanceGratePile;
}
