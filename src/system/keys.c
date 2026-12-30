#include "system/keys.h"
#include "fixed_arctangent.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "cooking/stage_message.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "microphone_last_sample_address.h"
#include "microphone_init_and_sampling.h"
#include "power_management_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

struct KeyState gKeys;
u16 gKeyHeldFrames[12];

void UpdateKeys(void) {
    gKeys.mDown = ((reg_PAD_KEYINPUT | *HW_BUTTON_XY_BUF) ^ KEY_MASK_ALL) & KEY_MASK_ALL;
    UpdateKeyPressAndRepeat();
    gKeys.mPressedOrRepeat = gKeys.mRepeat & KEY_MASK_DIRECTIONS;
    gKeys.mPressedOrRepeat = gKeys.mPressedOrRepeat | (u16) (gKeys.mPressed & KEY_MASK_BUTTONS);
}

void UpdateKeyPressAndRepeat(void) {
    s32 bit;
    s32 mask;

    mask = 1;
    for (bit = 0; bit < 0xc; bit++) {
        if ((gKeys.mDown & mask) != 0) {
            gKeyHeldFrames[bit]++;
            if (gKeyHeldFrames[bit] == 1) {
                gKeys.mPressed |= mask;
                gKeys.mRepeat |= mask;
            } else {
                gKeys.mPressed &= ~mask;
                if (gKeyHeldFrames[bit] == 0x1e || gKeyHeldFrames[bit] == 0x32 || gKeyHeldFrames[bit] == 0x3c) {
                    gKeys.mRepeat |= mask;
                } else if (gKeyHeldFrames[bit] == 0x41) {
                    gKeys.mRepeat |= mask;
                    gKeyHeldFrames[bit] = 0x3c;
                } else {
                    gKeys.mRepeat &= ~mask;
                }
            }
        } else {
            gKeys.mPressed &= ~mask;
            gKeys.mRepeat &= ~mask;
            gKeyHeldFrames[bit] = 0;
        }
        mask <<= 1;
    }
}

s32 GetKeys(s32 index) {
    return ((u16 *) &gKeys)[index];
}
