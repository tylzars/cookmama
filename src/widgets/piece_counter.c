#include "fixed_arctangent.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "formatted_print_and_word_locking.h"
#include "terminate_by_endless_halt.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/roll_dough.h"

// ButtonWork.mStatus while the picture shrinks away
#define BUTTON_CLOSING 1

#define BUTTON_KEPT 2

#define PIECE_COUNTER_VANISH 0
#define PIECE_COUNTER_APPEAR 1
#define PIECE_COUNTER_HIDDEN 2

struct PieceCounterWork *gPieceCounterWork;
struct PictureFiles gPieceCounterFiles;

void ShowPieceCounter(s32 stepNumber, s32 max) {
    s32 mode;

    mode = PIECE_COUNTER_VANISH;
    if (stepNumber == 0x3e || stepNumber == 0x24) {
        mode = PIECE_COUNTER_HIDDEN;
    } else if (stepNumber == 0x36) {
        mode = PIECE_COUNTER_APPEAR;
    }
    ShowPieceCounterEx(stepNumber, max, mode);
}

void ShowPieceCounterEx(s32 stepNumber, s32 max, s32 mode) {
    struct PieceCounterWork *work;

    if (max > 0x14) {
        OS_Terminate();
    }
    LoadPieceCounter(stepNumber);
    work = (struct PieceCounterWork *) AddTask(PieceCounterStart, 0x10);
    gPieceCounterWork = work;
    work->mMax = max;
    gPieceCounterWork->mMode = mode;
    gPieceCounterWork->mExitCallback = PieceCounterExit;
}

void PieceCounterExit(void) {
    gPieceCounterWork = NULL;
    FreeAllPictures();
    ReleasePieceCounter();
}

void LoadPieceCounter(s32 stepNumber) {
    struct PictureFileNames names[2] = {{{2, "data/yama/obj/MG000_ic00.NCGR", 0, "data/yama/obj/MG000_ic00.NCER"}},
                                        {{2, "data/yama/obj/MG002_ic00.NCGR", 0, "data/yama/obj/MG002_ic00.NCER"}}};
    struct CookingState *cooking;

    cooking = GetCooking();
    if (stepNumber != 0) {
        OS_SPrintf(names[0].mSource.mCharsName + 0x11, "%02d_ic%02d.NCGR", stepNumber, cooking->mStepVariant);
        OS_SPrintf(names[0].mSource.mCellsName + 0x11, "%02d_ic%02d.NCER", stepNumber, cooking->mStepVariant);
        OS_SPrintf(gPieceCounterPaletteName + 0x11, "%02d_ic%02d.NCLR", stepNumber, cooking->mStepVariant);
        LoadPictureFiles(&names[0], &gPieceCounterFiles);
        LoadPaletteRange(1, 2, 8, 1, gPieceCounterPaletteName);
        return;
    }
    LoadPictureFiles(&names[1], &gPieceCounterFiles);
    LoadPaletteRange(1, 2, 8, 1, gPieceCounterPaletteName);
}

char *gPieceCounterPaletteName = "data/yama/obj/MG002_ic00.NCLR";

void ReleasePieceCounter(void) {
    ReleasePictureFiles(&gPieceCounterFiles);
}

void PieceCounterStart(void) {
    CreatePieceCounterPictures();
    gPieceCounterWork->mUpdateCallback = NopPieceCounterUpdate;
}

void CreatePieceCounterPictures(void) {
    struct Picture *picture;
    s32 i;
    s32 upperRowCount;
    s32 x;
    s32 y;

    if (gPieceCounterWork->mMode == PIECE_COUNTER_HIDDEN) {
        return;
    }
    picture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 5, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 1;
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        picture = CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
        picture->mX = 0x28;
        picture->mY = 0x8c;
        picture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0x10, -1, 0);
        picture->mX = 0x48;
        picture->mY = 0x8c;
        gPieceCounterWork->mPictures[0] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 6, -1, 0);
        gPieceCounterWork->mPictures[0]->mX = 0x6c;
        gPieceCounterWork->mPictures[0]->mY = 0x8c;
        gPieceCounterWork->mPictures[1] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 6, -1, 0);
        gPieceCounterWork->mPictures[1]->mX = 0x60;
        gPieceCounterWork->mPictures[1]->mY = 0x8c;
        gPieceCounterWork->mPictures[1]->mAlpha = 0;
        return;
    }
    if (gPieceCounterWork->mMode != PIECE_COUNTER_VANISH) {
        return;
    }
    for (i = 0; i < gPieceCounterWork->mMax; i++) {
        gPieceCounterWork->mPictures[i] = CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
        if (gPieceCounterWork->mMax <= 5) {
            x = 0x80 / (gPieceCounterWork->mMax + 1) * (i + 1) + 8;
            y = 0x8c;
        } else {
            upperRowCount = ((gPieceCounterWork->mMax + 1) & ~1) / 2;
            if (i < upperRowCount) {
                x = (i + 1) * 0x70 / (upperRowCount + 1) + 0x10;
                y = 0x80;
            } else {
                x = (i - upperRowCount + 1) * 0x70 / (gPieceCounterWork->mMax / 2 + 1) + 0x10;
                y = 0x94;
            }
        }
        gPieceCounterWork->mPictures[i]->mX = x;
        gPieceCounterWork->mPictures[i]->mY = y;
        gPieceCounterWork->mPictures[i]->mPriority = 0;
    }
}

void NopPieceCounterUpdate(void) {}

// Counts one more finished piece on screen; a hidden counter ignores it.
void IncrementPieceCounter(void) {
    s32 upperRowCount;
    s32 x;
    s32 y;

    if (gPieceCounterWork->mMode == PIECE_COUNTER_HIDDEN) {
        return;
    }
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        if (gPieceCounterWork->mCount < 0x63) {
            gPieceCounterWork->mCount++;
        }
        if (gPieceCounterWork->mCount == 0xa) {
            gPieceCounterWork->mPictures[1]->mAlpha = 0x1f;
        }
        SetPictureCell(gPieceCounterWork->mPictures[0], gPieceCounterWork->mCount % 0xa + 6);
        SetPictureCell(gPieceCounterWork->mPictures[1], gPieceCounterWork->mCount / 0xa + 6);
        return;
    }
    if (gPieceCounterWork->mMode == PIECE_COUNTER_VANISH) {
        gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mAlpha = 0;
        gPieceCounterWork->mCount++;
        return;
    }
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount] =
        CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
    if (gPieceCounterWork->mMax <= 5) {
        x = 0x80 / (gPieceCounterWork->mMax + 1) * (gPieceCounterWork->mCount + 1) + 8;
        y = 0x8c;
    } else {
        upperRowCount = ((gPieceCounterWork->mMax + 1) & ~1) / 2;
        if (gPieceCounterWork->mCount < upperRowCount) {
            x = (gPieceCounterWork->mCount + 1) * 0x70 / (upperRowCount + 1) + 0x10;
            y = 0x80;
        } else {
            x = (gPieceCounterWork->mCount - upperRowCount + 1) * 0x70 / (gPieceCounterWork->mMax / 2 + 1) + 0x10;
            y = 0x94;
        }
    }
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mX = x;
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mY = y;
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mPriority = 0;
    gPieceCounterWork->mCount++;
}
