#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "terminate_by_endless_halt.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "wireless/wireless_session.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "touch_panel_calibration_and_sampling.h"

#define TOUCH_MOVE_Y_MINUS 1
#define TOUCH_MOVE_Y_PLUS 2
#define TOUCH_MOVE_X_MINUS 4
#define TOUCH_MOVE_X_PLUS 8

struct RandomState gRandomState;
char gPaddedNumberText[16];

s32 SeedRandom(s32 seed) {
    gRandomState.mValue = seed;
    gRandomState.mMultiplier = 0x5d588b65;
    gRandomState.mIncrement = 0x269ec3;
    return seed;
}

struct RandomState *GetRandomState(void) {
    return &gRandomState;
}

void LoadFontFiles(s32 screens, struct PictureFiles *files) {
    struct PictureFileNames names = {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}};

    if ((screens & FONT_SCREEN_MAIN) != 0) {
        names.mSource.mTarget = PICTURE_TARGET_MAIN;
        LoadPictureFiles(&names, files);
    } else if ((screens & FONT_SCREEN_SUB) != 0) {
        names.mSource.mTarget = PICTURE_TARGET_SUB;
        LoadPictureFiles(&names, files);
    }
    LoadFontPalette(screens);
}

struct NumberChars gNumberChars = {{"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}, " "};

// Writes a number below 100000 as decimal text; padding 1 adds leading zeros, 2 leading spaces.
void *FormatPaddedNumber(s32 number, s32 padding) {
    s32 rest;
    s32 divisor;
    s32 started;
    s32 digit;
    s32 previous;

    rest = number;
    started = 0;
    divisor = 0x2710;
    MemsetWrapper(gPaddedNumberText, started, 0x10);
    while (TRUE) {
        digit = rest / divisor;
        if (digit == 0) {
            if (divisor == 1 || padding == NUMBER_PAD_ZERO || started == 1) {
                StrcatWrapper(gPaddedNumberText, gNumberChars.mDigits[0]);
            } else if (padding == NUMBER_PAD_SPACE) {
                StrcatWrapper(gPaddedNumberText, gNumberChars.mSpace);
            }
        } else {
            StrcatWrapper(gPaddedNumberText, gNumberChars.mDigits[digit]);
            started = 1;
        }
        rest = rest % divisor;
        if (divisor != 1) {
            previous = divisor;
            divisor = previous / 0xa;
            continue;
        }
        break;
    }
    return gPaddedNumberText;
}
