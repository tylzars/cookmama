#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "terminate_by_endless_halt.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "wireless/wireless_session.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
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

u8 gTouchSampling;
u8 gTouchMoveBits;
struct TouchState gTouch;
TPData gTouchSampleBuffer[5];

u8 *InitTouchPanel(void) {
    TPCalibrateParam calibration;

    TP_Init();
    if (TP_GetUserInfo(&calibration) == 0) {
        OS_Terminate();
    } else {
        TP_SetCalibrateParam(&calibration);
    }
    gTouchSampling = FALSE;
    return &gTouchSampling;
}

u8 *StartTouchSampling(void) {
    TP_RequestAutoSamplingStartAsync(0, 4, gTouchSampleBuffer, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
        OS_Terminate();
    }
    gTouchSampling = TRUE;
    return &gTouchSampling;
}

void UpdateTouch(void) {
    TPData sample;

    gTouch.mPrevX = gTouch.mX;
    gTouch.mPrevY = gTouch.mY;
    gTouch.mPrevTouch = gTouch.mTouch;
    gTouch.mPrevValidity = gTouch.mValidity;
    if (gTouchSampling == FALSE) {
        gTouch.mValidity = 0;
        gTouch.mTouch = gTouch.mValidity;
        gTouch.mY = gTouch.mTouch;
        gTouch.mX = gTouch.mY;
        return;
    }
    GetLatestTouchSample(&sample);
    if (sample.mTouch == 0) {
        gTouch.mValidity = 0;
        gTouch.mTouch = gTouch.mValidity;
        gTouch.mY = gTouch.mTouch;
        gTouch.mX = gTouch.mY;
    } else {
        if (sample.mValidity != 0) {
            gTouch.mValidity = 0;
            gTouch.mTouch = gTouch.mValidity;
            gTouch.mY = gTouch.mTouch;
            gTouch.mX = gTouch.mY;
        } else {
            *(TPData *) &gTouch = sample;
        }
    }
    *(TPData *) &gTouch.mPressedX = *(TPData *) &gTouch;
    if (gTouch.mPrevTouch == 1) {
        gTouch.mPressed = 0;
    }
    UpdateTouchMoveBits();
}

struct TouchState *GetTouch(void) {
    return &gTouch;
}

// The touch record whose touch flag is set only on the first frame of a touch.
struct TouchPoint *GetPressedTouch(void) {
    return (struct TouchPoint *) &gTouch.mPressedX;
}

void UpdateTouchMoveBits(void) {
    s32 touched;
    s32 prevX;
    s32 curX;
    s32 prevY;
    s32 curY;

    touched = gTouch.mTouch;
    gTouchMoveBits = 0;
    if (touched == 0) {
        return;
    }
    if (gTouch.mPrevTouch == 0) {
        return;
    }
    if (gTouch.mValidity != 0) {
        return;
    }
    if (gTouch.mPrevValidity != 0) {
        return;
    }
    prevX = gTouch.mPrevX;
    curX = gTouch.mX;
    if (curX > prevX + 1) {
        gTouchMoveBits |= TOUCH_MOVE_X_PLUS;
    } else if (curX < prevX - 1) {
        gTouchMoveBits |= TOUCH_MOVE_X_MINUS;
    }
    prevY = gTouch.mPrevY;
    curY = gTouch.mY;
    if (curY > prevY + 1) {
        gTouchMoveBits |= TOUCH_MOVE_Y_PLUS;
        return;
    }
    if (curY < prevY - 1) {
        gTouchMoveBits |= TOUCH_MOVE_Y_MINUS;
    }
}
