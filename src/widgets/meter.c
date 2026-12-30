#include "widgets/meter.h"
#include "fixed_arctangent.h"
#include "steps/roll_sushi.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/recipes_and_cooking_progress.h"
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
#include "steps/sushi_rice.h"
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

struct MeterWork *gMeterWork;
struct PictureFiles gMeterFiles;

// A meter whose bar fills as the value nears the goal; it eases one pixel a frame.
void ShowMeter(void *value, s32 goal) {
    ShowMeterEx(value, goal, FALSE);
}

void ShowMeterEx(s32 *value, s32 goal, BOOL immediate) {
    struct MeterWork *work;

    LoadMeter();
    work = (struct MeterWork *) AddTask(MeterStart, 0x10);
    gMeterWork = work;
    work->mValuePtr = value;
    gMeterWork->mGoal = goal;
    gMeterWork->mImmediate = immediate;
    gMeterWork->mExitCallback = MeterExit;
}

void MeterExit(void) {
    gMeterWork = NULL;
    FreeAllPictures();
    ReleaseMeter();
}

void LoadMeter(void) {
    struct PictureFileNames names = {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER"}};

    LoadPictureFiles(&names, &gMeterFiles);
    LoadPaletteRange(1, 2, 0, 3, "data/com/obj/MG012_up00.NCLR");
}

void ReleaseMeter(void) {
    ReleasePictureFiles(&gMeterFiles);
}

void MeterStart(void) {
    CreateMeterPictures();
    gMeterWork->mUpdateCallback = AdvanceMeter;
}

struct Picture *CreateMeterPictures(void) {
    struct Picture *backPicture;
    struct Picture *frontPicture;
    s32 i;
    s32 noAnim;
    struct Picture *barPicture;

    backPicture = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 2;
    frontPicture = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 1, -1, 0);
    i = 0;
    frontPicture->mX = 0x80;
    frontPicture->mY = 0x60;
    frontPicture->mPriority = i;
    noAnim = -1;
    do {
        gMeterWork->mBarPictures[i] = CreatePicture(PICTURE_KIND_SUB, &gMeterFiles, 7, noAnim, 0);
        gMeterWork->mBarPictures[i]->mX = 8;
        gMeterWork->mBarPictures[i]->mY = 0x60;
        barPicture = gMeterWork->mBarPictures[i];
        i++;
        barPicture->mPriority = 1;
    } while (i < 3);
    return barPicture;
}

void AdvanceMeter(void) {
    struct MeterWork *work;
    s32 width;
    s32 shown;
    s32 upperWidth;
    s32 i;
    struct MeterWork *current;
    s32 barWidth;
    struct Picture *bar;

    work = gMeterWork;
    width = *work->mValuePtr * 0xf0 / work->mGoal;
    if (width == 0) {
        return;
    }
    if (work->mImmediate != FALSE) {
        work->mShownWidth = width;
    } else {
        shown = work->mShownWidth;
        upperWidth = width + 1;
        if (shown < upperWidth) {
            work->mShownWidth = shown + 1;
        } else if (shown > upperWidth) {
            work->mShownWidth = shown - 1;
        } else {
            work->mShownWidth = width;
        }
    }
    for (i = 0; i < 3; i++) {
        current = gMeterWork;
        barWidth = current->mShownWidth - i * 0x60;
        if (barWidth <= 0) {
            return;
        }
        bar = current->mBarPictures[i];
        bar->mX = barWidth + 8;
    }
}

BOOL IsMeterCaughtUp(void) {
    struct MeterWork *work;

    work = gMeterWork;
    return work->mShownWidth == *work->mValuePtr * 0xf0 / work->mGoal;
}
