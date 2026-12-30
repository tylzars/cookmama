#include "steps/tenderize.h"
#include "steps/stew.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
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
#include "steps/pan_fry_roll_egg.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

struct TenderizeVariantInfo gTenderizeVariants[3] = {{10, 0, 1}, {11, 1, 0}, {12, 1, 0}};
struct TenderizeGoal gTenderizeGoals[5] = {{800, 500}, {1200, 1000}, {1000, 1200}, {1000, 1500}, {1500, 2000}};
struct CookingState *gTenderizeCooking;
struct TenderizePictures gTenderizePictures;
s16 gTenderizeTimers[26];
struct PictureFiles gTenderizeFiles[5];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gTenderizeUnused2;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gTenderizeUnused1;

s32 gTenderizeVariant;

void TenderizeInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gTenderizeCooking = cooking;
    variant = cooking->mStepVariant;
    if (variant >= 3) {
        variant = 2;
    }
    gTenderizeVariant = variant;
    cooking->mStage.mStageCount = 5;
    TenderizeLoadScreen();
    TenderizeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(TenderizeStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = TenderizeExit;
    SetDisplaysOn(1);
}

void TenderizeExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x3a; i++) {
        gTenderizePictures.mPictures[i] = NULL;
    }
    TenderizeRelease();
}

s32 TenderizeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void TenderizeLoad(void) {
    struct PictureFileNames names[5] = {
        {{0, 0, "data/tonaki/obj/MG043_sp00*.NCBR", "data/tonaki/obj/MG043_sp00.NCER",
          "data/tonaki/obj/MG043_sp00.NANR", "data/tonaki/obj/MG043_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG043_sp10.NCBR", "data/tonaki/obj/MG043_sp10.NCER", 0,
          "data/tonaki/obj/MG043_sp10.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&names[0], 0x18, gTenderizeVariants[gTenderizeVariant].mSp00Number);
    SetPictureFileNumber(&names[1], 0x18, gTenderizeVariants[gTenderizeVariant].mSp10Number);
    LoadPictureFiles(&names[0], &gTenderizeFiles[0]);
    LoadPictureFiles(&names[1], &gTenderizeFiles[1]);
    LoadPictureFiles(&names[2], &gTenderizeFiles[2]);
    LoadPictureFiles(&names[3], &gTenderizeFiles[3]);
    LoadPictureFiles(&names[4], &gTenderizeFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void TenderizeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gTenderizeFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void TenderizeStart(void) {
    struct TenderizeStartWork *work;
    s32 zero;
    s32 i;
    struct CookingState *cooking;

    work = GetCurrentTask();
    zero = 0;
    work->mFlags = zero;
    work->mUnk_28 = zero;
    work->mProgress = zero;
    work->mDropIndex = zero;
    for (i = 0; i < 0x1a; i++) {
        gTenderizeTimers[i] = 0;
    }
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    cooking = gTenderizeCooking;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        work->mGoal = 0x1f4;
        SetClockFrameCount(0x1f4);
    } else {
        work->mGoal = gTenderizeGoals[cooking->mStage.mStageIndex].mGoal;
        SetClockFrameCount(gTenderizeGoals[gTenderizeCooking->mStage.mStageIndex].mClockFrameCount);
    }
    TenderizePrintTitle();
    TenderizeCreatePictures();
    ShowMeter(&work->mProgress, work->mGoal);
    work->mUpdateCallback = TenderizeWaitStart;
}

void TenderizeWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = TenderizePlay;
}

s32 TenderizePrintTitle(void) {
    return PrintStepTitle(&gTenderizeFiles[4]);
}

void TenderizeCreatePictures(void) {
    s32 i;
    struct SpotOffset offsets[26] = {
        {-44, -27}, {-25, -27}, {-14, -27}, {-8, -27}, {16, 19},  {4, 13},   {-20, 13}, {-56, 12}, {-62, 6},
        {-62, -6},  {-16, -13}, {-44, -7},  {-38, 5},  {-26, -7}, {-8, -5},  {10, 7},   {4, -11},  {22, -11},
        {28, 7},    {34, -5},   {52, -5},   {46, 7},   {58, 1},   {16, -24}, {24, -20}, {44, -18},
    };

    gTenderizePictures.mMeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[1], 0, -1, PICTURE_SCALED);
    PlacePicture(gTenderizePictures.mMeatPicture, 0x80, 0x60, 0xc);
    for (i = 0; i < 0x1a; i++) {
        gTenderizePictures.mPictures[i] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[0], 3, -1, PICTURE_SCALED | PICTURE_SUB_OBJ_MODE);
        PlacePicture(gTenderizePictures.mPictures[i], (s16) (offsets[i].mX + 0x80), (s16) (offsets[i].mY + 0x60), 0xa);
        gTenderizePictures.mPictures[i]->mAlpha = 0;
    }
    ShowYajiAnim0(0x80, 0x60);
}

void TenderizePlay(void) {
    struct TenderizeWork *work;
    struct TouchState *touch;
    s32 i;
    struct TenderizeHitWork *task;
    struct CookingState *cooking;
    s32 stageIndex;
    s32 lastStage;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        if (work->mDropCount > 0) {
            return;
        }
        gTenderizeCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
        RecordStepResultWrapper(STEP_RESULT_POOR);
        work->mUpdateCallback = TenderizeWaitEnd;
        return;
    }
    for (i = 0; i < 0x1a; i++) {
        if (IsPicturePressed(gTenderizePictures.mPictures[i], 0) != 0 && work->mDropCount < 6) {
            if ((work->mFlags & TENDERIZE_FLAG_YAJI_HIDDEN) == 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mFlags = work->mFlags | TENDERIZE_FLAG_YAJI_HIDDEN;
            }
            gTenderizePictures.mPictures[work->mDropIndex + 0x32] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gTenderizeFiles[0], -1, 0, 0);
            if (gTenderizeVariants[gTenderizeVariant].mSquashes == 1) {
                PlacePicture(gTenderizePictures.mPictures[work->mDropIndex + 0x32], touch->mX, (s16) (touch->mY + 0x34),
                             (s16) (work->mDropIndex + 1));
                PlaySoundEffect(0x76);
            } else {
                PlacePicture(gTenderizePictures.mPictures[work->mDropIndex + 0x32], (s16) ((u16) touch->mX + 0xa),
                             (s16) (touch->mY - 0x28), (s16) (work->mDropIndex + 1));
                PlaySoundEffect(0x33);
            }
            task = (struct TenderizeHitWork *) AddTask(AdvanceTenderizeHit, 0x15);
            task->mUnk_24 = 0;
            task->mHitFrames = 0;
            task->mDropIndex = work->mDropIndex;
            task->mProgress = &work->mProgress;
            task->mSpotIndex = i;
            task->mDropCount = &work->mDropCount;
            task->mGoal = work->mGoal;
            work->mDropIndex = (work->mDropIndex + 1) % 6;
            work->mDropCount = work->mDropCount + 1;
            break;
        }
    }
    if (work->mProgress != work->mGoal) {
        return;
    }
    cooking = gTenderizeCooking;
    stageIndex = cooking->mStage.mStageIndex;
    lastStage = cooking->mStage.mStageCount - 1;
    if (lastStage <= stageIndex) {
        cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
    }
    RecordStepResultWrapper(STEP_RESULT_GOOD);
    work->mUpdateCallback = TenderizeWaitEnd;
}

void AdvanceTenderizeHit(void) {
    struct TenderizeHitWork *work;
    s32 frames;
    s32 dropSlot;
    s32 i;

    work = GetCurrentTask();
    dropSlot = work->mDropIndex + 0x32;
    work->mHitFrames = work->mHitFrames + 1;
    frames = work->mHitFrames;
    if (frames <= 8) {
        return;
    }
    if (gTenderizeVariants[gTenderizeVariant].mSquashes == 1) {
        if (frames < 0xd) {
            gTenderizePictures.mMeatPicture->mScaleX += 0x64;
            gTenderizePictures.mMeatPicture->mScaleY += 0x64;
            for (i = 0; i < 0x1a; i++) {
                gTenderizePictures.mPictures[i]->mScaleX += 0x190;
                gTenderizePictures.mPictures[i]->mScaleY += 0x190;
            }
        } else if (frames < 0x11) {
            gTenderizePictures.mMeatPicture->mScaleX -= 0x64;
            gTenderizePictures.mMeatPicture->mScaleY -= 0x64;
            for (i = 0; i < 0x1a; i++) {
                gTenderizePictures.mPictures[i]->mScaleX -= 0x190;
                gTenderizePictures.mPictures[i]->mScaleY -= 0x190;
            }
        }
    }
    if (work->mHitFrames < 0x11) {
        return;
    }
    if (gTenderizePictures.mPictures[work->mSpotIndex]->mAlpha == 0) {
        *work->mProgress += 0x19;
    } else {
        *work->mProgress += 1;
    }
    gTenderizePictures.mPictures[work->mSpotIndex]->mAlpha = 0x14;
    gTenderizeTimers[work->mSpotIndex] = 0x10;
    for (i = 0; i < 0x1a; i++) {
        if (gTenderizeTimers[i] > 0) {
            gTenderizeTimers[i]--;
            if (gTenderizeTimers[i] == 0) {
                gTenderizePictures.mPictures[i]->mAlpha = 0;
            }
        }
    }
    if (*work->mProgress > work->mGoal) {
        *work->mProgress = work->mGoal;
    }
    FreePictureAndClearPointer(&gTenderizePictures.mPictures[dropSlot]);
    *work->mDropCount -= 1;
    work->mRemoveRequested = TRUE;
}

void TenderizeWaitEnd(void) {
    struct TenderizeWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
