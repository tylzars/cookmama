#include "steps/rice_timer.h"
#include "steps/chop.h"
#include "formatted_print_and_word_locking.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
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
#include "steps/tear_leaf.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "steps/knead.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp00
// 1: Font
struct PictureFiles gRiceTimerFiles[2];

void RiceTimerInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gRiceTimerNextScene = NULL;
    RiceTimerLoadScreen();
    RiceTimerLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(RiceTimerStart, 0x10);
    task->mUpdateCallback = RiceTimerUpdate;
    task->mExitCallback = RiceTimerExit;
    SetDisplaysOn(1);
}

void RiceTimerUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRiceTimerNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRiceTimerNextScene = NULL;
    }
}

void RiceTimerExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RiceTimerRelease();
}

s32 RiceTimerLoadScreen(void) {
    s32 variant;
    s8 digit;
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/yama/bg/MG_bg17_c00.NCGR", "data/yama/bg/MG_bg17_c00.NCLR", "data/yama/bg/MG_bg17_c00.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    variant = GetCooking()->mStepVariant >= 4;
    digit = variant + 0x30;
    background.mSource.mCharsName[0x17] = digit;
    background.mSource.mPaletteName[0x17] = digit;
    background.mSource.mScreenMapName[0x17] = digit;
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void RiceTimerLoad(void) {
    struct PictureFileNames names = {
        {0, 0, "data/yama/sp/MG017_sp00*.NCBR", "data/yama/sp/MG017_sp00.NCER", NULL, "data/yama/sp/MG017_sp00.NCLR"}};

    LoadPictureFiles(&names, &gRiceTimerFiles[0]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gRiceTimerFiles[1]);
    InitBubble(&gRiceTimerFiles[1]);
}

s32 gRiceTimerGoalMinutes[7] = {0x1e, 0x23, 0x28, 0x2d, 0xf, 0xc, 0xa};
char gRiceTimerText[32] = {0};

void RiceTimerRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRiceTimerFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 2);
}

void RiceTimerStart(void) {
    struct RiceTimerWork *work;
    s32 variant;

    work = GetCurrentTask();
    PrintStepTitle(&gRiceTimerFiles[1]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x12c);
    variant = GetCooking()->mStepVariant;
    if (variant > 6) {
        variant = 0;
    }
    work->mGoalMinutes = gRiceTimerGoalMinutes[variant];
    RiceTimerCreatePictures();
    work->mUpdateCallback = RiceTimerWaitStart;
}

void RiceTimerCreatePictures(void) {
    struct RiceTimerWork *work;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i <= 1; i++) {
        work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerFiles[0], 0, -1, 0);
        work->mPictures[i]->mX = i == 0 ? 0x36 : 0x66;
        work->mPictures[i]->mY = 0x50;
        work->mPictures[i]->mPriority = 0x32;
    }
    for (i = 0; i < 0xa; i++) {
        work->mPictures[i + 2] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerFiles[0], (i + 1) % 0xa * 2 + 0xb, -1, 0);
        work->mPictures[i + 2]->mX = i % 3 * 0x20 + 0xa0;
        work->mPictures[i + 2]->mY = i / 3 * 0x20 + 0x30;
        work->mPictures[i + 2]->mPriority = 0x32;
    }
    work->mConfirmPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerFiles[0], 0x1f, -1, 0);
    work->mConfirmPicture->mX = 0xd0;
    work->mConfirmPicture->mY = 0x90;
    work->mConfirmPicture->mPriority = 0x32;
}

void RiceTimerWaitStart(void) {
    struct RiceTimerWork *work = GetCurrentTask();
    s32 language;
    char *formats[5] = {"It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes",
                        "It takes$ %s minutes"};

    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    language = GetLanguage();
    OS_SPrintf(gRiceTimerText, formats[language], FormatPaddedNumber(work->mGoalMinutes, NUMBER_PAD_NONE));
    ShowBubble(gRiceTimerText);
    work->mUpdateCallback = RiceTimerPlay;
}

void RiceTimerPlay(void) {
    struct RiceTimerWork *work;
    s32 i;
    s32 slot;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        for (i = 0; i < 0xa; i++) {
            slot = i + 2;
            if (IsPicturePressed(work->mPictures[slot], 0) != 0) {
                PlaySoundEffect(0x60);
                SetPictureCell(work->mPictures[slot], work->mPictures[slot]->mImageIndex + 1);
                work->mMinutes = work->mMinutes % 0xa * 0xa;
                work->mMinutes += (i + 1) % 0xa;
                SetPictureCell(work->mPictures[0], work->mMinutes / 0xa);
                SetPictureCell(work->mPictures[1], work->mMinutes % 0xa);
                work->mStateFrames++;
                work->mPressedIndex = slot;
            }
        }
        if (work->mStateFrames == 0 && IsPicturePressed(work->mConfirmPicture, 0) != 0) {
            PlaySoundEffect(0x60);
            SetPictureCell(work->mConfirmPicture, work->mConfirmPicture->mImageIndex + 1);
            work->mIsConfirmed = TRUE;
        }
    } else {
        work->mStateFrames++;
        if (work->mStateFrames == 8) {
            work->mStateFrames = 0;
            SetPictureCell(work->mPictures[work->mPressedIndex], work->mPictures[work->mPressedIndex]->mImageIndex - 1);
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mIsConfirmed != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RiceTimerWaitEnd;
}

void (*gRiceTimerNextScene)();

// How far a leaf must be pulled to come off.
#define TEAR_LEAF_PULL_DISTANCE 0x20
// A pull this far rips the leaf.
#define TEAR_LEAF_RIP_DISTANCE 0x28
void RiceTimerWaitEnd(void) {
    struct RiceTimerWork *work;
    s32 goal;
    s32 minutes;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        goal = work->mGoalMinutes;
        minutes = work->mMinutes;
        if (minutes == goal && work->mIsConfirmed == TRUE) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (minutes == goal) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 8) {
        SetPictureCell(work->mConfirmPicture, 0x1f);
    }
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gRiceTimerNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}
