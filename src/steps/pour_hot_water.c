#include "steps/pour_hot_water.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/beat_egg.h"
#include "steps/separate_yolk.h"
#include "registers.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gPourHotWaterUnused = 0;

s16 gPourHotWaterHeights[8] = {0xc, 0x1a, 0x29, 0x35, 0x3c, 0x43, 0x45, 0};

// [0] sp00
// [1] sp10
// [2] main font
// [3] font
struct PictureFiles gPourHotWaterFiles[4];

struct PourHotWaterPictures gPourHotWaterPictures;

void PourHotWaterInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    PourHotWaterLoadScreen();
    PourHotWaterLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(PourHotWaterStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PourHotWaterExit;
    SetDisplaysOn(1);
}

void PourHotWaterExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x10; i++) {
        gPourHotWaterPictures.mPictures[i] = NULL;
    }
    PourHotWaterRelease();
}

s32 PourHotWaterLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void PourHotWaterLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/tonaki/obj/MG059_sp00.NCBR", "data/tonaki/obj/MG059_sp00.NCER", "data/tonaki/obj/MG059_sp00.NANR",
          "data/tonaki/obj/MG059_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG059_sp10.NCBR", "data/tonaki/obj/MG059_sp10.NCER", "data/tonaki/obj/MG059_sp10.NANR",
          "data/tonaki/obj/MG059_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&fileNames[0], &gPourHotWaterFiles[0]);
    LoadPictureFiles(&fileNames[1], &gPourHotWaterFiles[1]);
    LoadPictureFiles(&fileNames[2], &gPourHotWaterFiles[2]);
    LoadPictureFiles(&fileNames[3], &gPourHotWaterFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PourHotWaterRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPourHotWaterFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void PourHotWaterStart(void) {
    struct PourHotWaterWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mLevel = 0;
    work->mGoalLevel = 5;
    PourHotWaterPrintTitle();
    PourHotWaterCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x12c);
    work->mUpdateCallback = PourHotWaterWaitStart;
}

void PourHotWaterWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateSlot = PourHotWaterPlay;
}

s32 PourHotWaterPrintTitle(void) {
    return PrintStepTitle(&gPourHotWaterFiles[3]);
}

void PourHotWaterCreatePictures(void) {
    struct Picture *potBack;
    struct Picture *cupPart;
    struct Picture *cupPart2;
    struct Picture *cupPart3;
    struct Picture *hint;
    struct Picture *pot;
    struct Picture *stream;
    s32 i;
    s32 y;
    s32 slot;
    struct Picture *surface;
    struct Picture *overflow;

    GetCurrentTask();
    potBack = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], 0, -1, 0);
    gPourHotWaterPictures.mPotBodyPicture = potBack;
    PlacePicture(potBack, 0xbc, 0x59, 0xc);
    cupPart = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], 2, -1, 0);
    gPourHotWaterPictures.mPictures[0] = cupPart;
    PlacePicture(cupPart, 0x70, 0x78, 0xb);
    cupPart2 = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], 1, -1, 0);
    gPourHotWaterPictures.mPictures[1] = cupPart2;
    PlacePicture(cupPart2, 0x70, 0x78, 0xa);
    cupPart3 = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], 3, -1, 0);
    gPourHotWaterPictures.mPictures[2] = cupPart3;
    PlacePicture(cupPart3, 0x70, 0x78, 8);
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], -1, 0, 0);
    gPourHotWaterPictures.mHintPicture = hint;
    PlacePicture(hint, 0x62, 0x19, 6);
    pot = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[0], 0xf, -1, PICTURE_CELL_BOUNDS);
    gPourHotWaterPictures.mButtonPicture = pot;
    PlacePicture(pot, 0xbc, 0x59, 5);
    stream = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[1], 7, -1, PICTURE_SCALED);
    gPourHotWaterPictures.mStreamPicture = stream;
    PlacePicture(stream, 0x70, 0x190, 9);
    i = 0;
    y = 0x78;
    do {
        slot = i + 3;
        gPourHotWaterPictures.mPictures[slot] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[1], i, -1, PICTURE_SUB_OBJ_MODE);
        PlacePicture(gPourHotWaterPictures.mPictures[slot], 0x70, y, 8);
        i++;
        gPourHotWaterPictures.mPictures[slot]->mAlpha = 0;
    } while (i < 7);
    surface = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[1], -1, 0, 0);
    gPourHotWaterPictures.mSurfacePicture = surface;
    PlacePicture(surface, 0x70, 0x190, 8);
    overflow = CreatePicture(PICTURE_KIND_3D_CELL, &gPourHotWaterFiles[1], -1, 1, 0);
    gPourHotWaterPictures.mOverflowPicture = overflow;
    PlacePicture(overflow, 0x70, 0x190, 7);
}

void PourHotWaterPlay(void) {
    struct PourHotWaterWork *work;
    s32 level;
    s32 rise;
    s32 streamY;
    s32 frames;
    s32 scale;

    work = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        PourHotWaterSetResult();
        return;
    }
    if ((work->mFlags & POUR_HOT_WATER_FLAG_POURING) == 0) {
        if (IsNearPicturePressed(gPourHotWaterPictures.mButtonPicture, 0x10, 0x10) == FALSE) {
            return;
        }
        if (work->mPourFrames < 0xd2) {
            PlaySoundEffect(0x40);
        } else {
            PlaySoundEffect(0x41);
        }
        SetPictureCell(gPourHotWaterPictures.mButtonPicture, 0x10);
        level = work->mLevel;
        rise = level == 0 ? 0 : gPourHotWaterHeights[level - 1];
        streamY = 0xa0 - rise;
        PlacePicture(gPourHotWaterPictures.mStreamPicture, 0x70, (s16) streamY, 9);
        PlacePicture(gPourHotWaterPictures.mSurfacePicture, 0x70, (s16) streamY, 4);
        if (work->mPourFrames >= 0xd2) {
            PlacePicture(gPourHotWaterPictures.mOverflowPicture, 0x70, 0x54, 7);
        }
        gPourHotWaterPictures.mHintPicture->mX = -0x32;
        work->mFlags = work->mFlags | POUR_HOT_WATER_FLAG_POURING;
        return;
    }
    work->mPourFrames = work->mPourFrames + 1;
    frames = work->mPourFrames;
    if (frames % 0x1e == 0 && frames <= 0xd2) {
        gPourHotWaterPictures.mPictures[work->mLevel + 3]->mAlpha = 0x10;
        work->mLevel = work->mLevel + 1;
        scale = 0x65 - gPourHotWaterHeights[work->mLevel - 1] << 0xc;
        gPourHotWaterPictures.mStreamPicture->mScaleY = scale / 0x65;
        PlacePicture(gPourHotWaterPictures.mStreamPicture, 0x70, (s16) (0xa0 - gPourHotWaterHeights[work->mLevel - 1]),
                     4);
        PlacePicture(gPourHotWaterPictures.mSurfacePicture, 0x70, (s16) (0xa0 - gPourHotWaterHeights[work->mLevel - 1]),
                     4);
        if (work->mPourFrames >= 0xd2) {
            StopSound(0x40);
            PlaySoundEffect(0x41);
            PlacePicture(gPourHotWaterPictures.mOverflowPicture, 0x70, 0x54, 7);
        }
    }
    if (IsNearPicturePressed(gPourHotWaterPictures.mButtonPicture, 0x10, 0x10) == FALSE) {
        return;
    }
    if (work->mPourFrames < 0xd2) {
        StopSound(0x40);
    } else {
        StopSound(0x41);
    }
    gPourHotWaterPictures.mStreamPicture->mX = -0x32;
    SetPictureCell(gPourHotWaterPictures.mButtonPicture, 0xf);
    gPourHotWaterPictures.mSurfacePicture->mX = -0x64;
    gPourHotWaterPictures.mOverflowPicture->mX = -0x64;
    PlacePicture(gPourHotWaterPictures.mHintPicture, 0x62, 0x19, 6);
    work->mFlags = work->mFlags & (0xffff & ~POUR_HOT_WATER_FLAG_POURING);
}

void PourHotWaterSetResult(void) {
    struct PourHotWaterWork *work;
    s32 level;
    s32 result;
    s32 goal;

    work = GetCurrentTask();
    level = work->mLevel;
    if (level >= 7) {
        result = STEP_RESULT_POOR;
    } else {
        goal = work->mGoalLevel;
        result = level <= goal - 4 || goal + 4 <= level ? STEP_RESULT_POOR : level <= goal - 1 || goal + 1 <= level;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PourHotWaterWaitEnd;
}

void PourHotWaterWaitEnd(void) {
    struct PourHotWaterWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
