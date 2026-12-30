#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "steps/melt_butter.h"
#include "registers.h"
#include "widgets/piece_counter.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "file_path_and_open_close_commands.h"
#include "steps/pour_pot.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gStewUnused1[6] = {0};

s16 gStewNoteCells[8] = {0xb, 0xc, 0xd, 0x14, 0x15, 0x10, 0x10, 0x10};

struct StewRecipe gStewRecipes[36] = {
    {12, 11, 0, 0, 0, 4, 4, 0, {"\177]", "W\207F\206", 0, 0, 0}},
    {4, 12, 0, 0, 0, 1, 0, 0, {"S\223v", 0, 0, 0, 0}},
    {7, 13, 2, 0, 0, 1, 1, 0, {"", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {12, 10, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {14, 37, 0, 1, 0, 2, 0, 0, {"", "\357\253\341", "hFu", "\177]", 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {11, 14, 0, 0, 0, 1, 0, 0, {"h\212\313\257", "\333\374\353\310\336\310", "\357\244\363", "\355\374\352\250", 0}},
    {17, 15, 0, 0, 0, 3, 0, 0, {"h\212\313\257", "\277\336\315\256", "\313\363\270\363", 0, 0}},
    {11, 16, 0, 0, 16, 4, 4, 0, {"W\207F\206", "UhF", "\177\212\223", "UQ", 0}},
    {12, 17, 2, 0, 0, 1, 1, 0, {"\261\301\343\303\327", "UhF", "W\207F\206", "Y", 0}},
    {10, 18, 0, 0, 0, 1, 0, 0, {"\255\343\331\304", "WJ", 0, 0, 0}},
    {5, 19, 2, 0, 0, 1, 1, 0, {"\263\363\275\341", 0, 0, 0, 0}},
    {12, 20, 0, 0, 0, 2, 0, 0, {"\270\343\254\244\342", "k\223X\223", 0, 0, 0}},
    {8, 21, 0, 0, 0, 1, 0, 0, {"\321\271\277", "WJ", 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {9, 22, 0, 0, 0, 1, 0, 0, {"]p", 0, 0, 0, 0}},
    {7, 23, 2, 0, 5, 1, 1, 0, {"", 0, 0, 0, 0}},
    {11, 23, 2, 0, 0, 1, 1, 0, {"W\207F\206", "UhF", "UQ", "\177\212\223", 0}},
    {9,
     24,
     1,
     0,
     8,
     3,
     3,
     0,
     {"\310\336\310\324\345\374\354", "\252\244\271\277\374\275\374\271", "\355\374\352\250", 0, 0}},
    {5, 25, 0, 0, 0, 1, 0, 0, {"S\223v", "KdJvW", 0, 0, 0}},
    {11, 26, 0, 0, 0, 2, 0, 0, {"Fi\223", "\315\256", "W\207F\206", "WJ", 0}},
    {1, 26, 0, 0, 0, 1, 0, 0, {"Fi\223", 0, 0, 0, 0}},
    {15, 27, 1, 0, 8, 0, 0, 0, {"N\205Fk\205F", "WJ", "SW\207F", 0, 0}},
    {8, 28, 0, 0, 0, 1, 0, 0, {"\336\253\355\313", 0, 0, 0, 0}},
    {13, 29, 1, 0, 8, 0, 0, 0, {"W\207F\206", "UhF", "\177\212\223", "K_O\212S", 0}},
    {8, 30, 0, 0, 16, 5, 4, 0, {"\255\314\265\344", 0, 0, 0, 0}},
    {12, 31, 0, 0, 0, 1, 0, 0, {"\357\363\277\363", "W\207F\206", "WJ", "h\212L\211\271\374\327n\202h", 0}},
    {13, 32, 0, 0, 0, 3, 3, 0, {"\253\354\374\353\374", "\355\374\352\250", 0, 0, 0}},
    {9, 33, 0, 0, 0, 3, 3, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {10, 34, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {14, 35, 0, 0, 0, 3, 3, 0, {"\310\336\310\324\345\374\354", "\357\244\363", "\263\363\275\341", 0, 0}},
    {9, 36, 0, 0, 0, 1, 1, 0, {"W\207F\206", "UhF", "UQ", "\177\212\223", 0}},
    {7, 20, 0, 0, 0, 1, 0, 0, {"\270\343\254\244\342", 0, 0, 0, 0}},
};

u8 *gStewIngredientNames[5][36][5] = {
    {
        {(u8 *) "Miso", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Kelp", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "Seaweed", (u8 *) "Tofu", (u8 *) "Miso", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "Whole tomato", (u8 *) "Wine", (u8 *) "Bay leaf", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Ketchup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "Vinegar", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomm\351", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Potatoes", (u8 *) "Carrot", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Pasta", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soba", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "Bay leaf", (u8 *) "", 0},
        {(u8 *) "Kelp", (u8 *) "Bonito flakes", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Udon", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "Udon", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "Macaroni", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "Bean pods", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Wonton", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "Chicken stock", 0},
        {(u8 *) "Curry roux", (u8 *) "Bay leaf", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomm\351", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Potatoes", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
};

struct StewNote gStewNotes[36][20] = {
    {
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {2, 200, 0x2000}, {3, 200, 0x1000},
        {1, 200, 0x1000}, {4, 200, 0x1000}, {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {4, 200, 0x800},  {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000},
        {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {1, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {0, 200, 0x2000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x800},  {5, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {6, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {4, 200, 0x1000},
        {2, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {2, 200, 0x2000}, {7, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {0, 200, 0x2000},
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {6, 200, 0x800},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000},
        {6, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800},  {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x1000}, {4, 200, 0x1000},
        {4, 200, 0x800},  {3, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {0, 200, 0x2000}, {6, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {0, 200, 0x2000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {5, 200, 0x1000}, {6, 200, 0x800},  {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x2000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
    },
    {
        {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000},
        {1, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {5, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000},
        {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x2000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x2000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000},
        {4, 200, 0x1000}, {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {1, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
    },
};

// 0: Ksp00
// 1: Sp10
// 2: Ksp02
// 3: Up00
// 4: MainFont
// 5: Font
struct PictureFiles gStewFiles[6];

struct StewNote *gStewNoteList;
struct StageProgress *gStewStage;
struct StewRecipe *gStewRecipe;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gStewUnused2;

struct Picture *gStewPictures[0x53];
s16 gStewNoteStates[20];
s16 gStewRecipeIndex;

#define CAPTION_SHOWING 1
#define CAPTION_CLOSED 2

void StewInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;
    struct RandomState *random;
    s32 index;
    s32 recipeIndex;

    task = GetCurrentTask();
    cooking = GetCooking();
    gStewStage = &cooking->mStage;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        variant = cooking->mStepVariant;
        if (variant >= 0x24) {
            variant = 0x23;
        }
        gStewRecipeIndex = variant;
    } else {
        do {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gStewRecipeIndex = (u32) ((random->mValue >> 0x10) * 0x24) >> 0x10;
            index = gStewRecipeIndex;
        } while (index == 3 || index == 6 || index == 0xf || index == 0x10 || index == 0x11 || index == 0x13 ||
                 index == 0x18 || index == 0x1c || index == 0x22 ||
                 ((u32) gStewStage->mStageIndex >= 2 && gStewRecipes[(s16) index].mNoteCount <= 0xa));
    }
    cooking->mStage.mStageCount = 3;
    recipeIndex = gStewRecipeIndex;
    gStewNoteList = gStewNotes[recipeIndex];
    gStewRecipe = &gStewRecipes[recipeIndex];
    StewLoadScreen();
    StewLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(StewStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = StewExit;
    SetDisplaysOn(1);
}

void StewExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x53; i++) {
        gStewPictures[i] = NULL;
    }
    ReleaseCaption();
    StewRelease();
}

s32 StewLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void StewLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG004_sp10.NCBR", "data/tonaki/obj/MG004_sp10.NCER", "data/tonaki/obj/MG004_sp10.NANR",
          "data/tonaki/obj/MG004_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", "data/com/obj/MG_b_ksp02.NANR",
          "data/com/obj/MG_b_ksp02.NCLR"}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gStewRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gStewFiles[0]);
    LoadPictureFiles(&names[1], &gStewFiles[1]);
    LoadPictureFiles(&names[2], &gStewFiles[2]);
    LoadPictureFiles(&names[4], &gStewFiles[4]);
    LoadPictureFiles(&names[5], &gStewFiles[5]);
    LoadPictureFiles(&names[3], &gStewFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void StewRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gStewFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void StewStart(void) {
    struct StewWork *work;
    s32 i;

    work = GetCurrentTask();
    GetCooking();
    work->mFlags = 0;
    work->mNoteFrames = 0;
    work->mUnk_2c = 0;
    work->mUnk_30 = 0;
    work->mHeatLevel = HEAT_KNOB_LEFT;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = gStewRecipe->mNoteCount;
    work->mShownSetCount = gStewRecipe->mStartSetCount;
    work->mFirstNoteIndex = 0;
    work->mBoilStage = 0;
    work->mNextBoilStage = 0;
    work->mSpeed = gStewStage->mStageIndex + 1;
    work->mNextButtonIndex = gStewRecipe->mFirstIngredient;
    work->mIngredientIndex = gStewRecipe->mFirstIngredient;
    for (i = 0; i < 0x14; i++) {
        gStewNoteStates[i] = 0;
    }
    StewCreateNotePictures();
    StewCreatePictures();
    CreateCaption(&gStewFiles[0], &gStewFiles[5]);
    AddTask(StartMicTask, 0x15);
    work->mUpdateCallback = StewWaitStart;
}

void StewWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2e);
    *updateCallback = StewPlay;
}

void StewCreateNotePictures(void) {
    void *files;
    struct Picture *back;
    struct Picture *front;
    struct Picture *target;
    struct Picture *judge;

    files = GetCookUFiles();
    PrintStepTitle(&gStewFiles[5]);
    back = CreatePicture(PICTURE_KIND_SUB, &gStewFiles[3], 0, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mGaugePicture = back;
    PlacePicture(back, 0x80, 0x60, 2);
    front = CreatePicture(PICTURE_KIND_SUB, &gStewFiles[3], 1, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mGaugeFramePicture = front;
    PlacePicture(front, 0x80, 0x60, 0);
    target = CreatePicture(PICTURE_KIND_SUB, &gStewFiles[3], -1, 0, 0);
    (*(struct StewPictureSet *) gStewPictures).mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(PICTURE_KIND_SUB, files, 0x11, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}

static inline u16 StewRandomBelow(struct RandomState *state, u16 range) {
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if (range == 0) {
        return state->mValue >> 0x10;
    }
    return ((state->mValue >> 0x10) * range) >> 0x10;
}

void StewCreatePictures(void) {
    s32 potKind;
    s32 offsetY;
    struct Picture *oneBack;
    struct Picture *twoFront;
    struct Picture *twoBack;
    struct Picture *zeroFront;
    struct Picture *zeroBack;
    struct Picture *track;
    struct Picture *knob;
    struct Picture *wrongHeat;
    struct Picture *lowerLeft;
    struct Picture *lowerRight;
    struct Picture *outerLeft;
    struct Picture *outerRight;
    struct Picture *upperLeft;
    struct Picture *upperRight;
    s32 recipeIndex;
    s32 i;
    s32 baseSlot;
    s32 slot;
    s32 set;
    s32 piece;

    potKind = gStewRecipe->mKind;
    offsetY = potKind != 2 ? 0 : 0x10;
    if (potKind == 0) {
        zeroFront = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 4, -1, 0);
        (*(struct StewPictureSet *) gStewPictures).mPotPicture = zeroFront;
        PlacePicture(zeroFront, 0x81, 0x3f, 3);
        zeroBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 3, -1, 0);
        (*(struct StewPictureSet *) gStewPictures).mPotBackPicture = zeroBack;
        PlacePicture(zeroBack, 0x81, 0x3f, 0x28);
    } else if (potKind == 1) {
        oneBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 2, -1, 0);
        (*(struct StewPictureSet *) gStewPictures).mPotPicture = oneBack;
        PlacePicture(oneBack, 0x81, 0x47, 0x28);
    } else {
        twoFront = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[2], 2, -1, 0);
        (*(struct StewPictureSet *) gStewPictures).mPotPicture = twoFront;
        PlacePicture(twoFront, 0x81, 0x3f, 3);
        twoBack = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[2], 1, -1, 0);
        (*(struct StewPictureSet *) gStewPictures).mPotBackPicture = twoBack;
        PlacePicture(twoBack, 0x81, 0x3f, 0x28);
    }
    track = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 1, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mHeatTrackPicture = track;
    PlacePicture(track, 0xb4, 0xb3, 3);
    knob = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 0, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mHeatKnobPicture = knob;
    PlacePicture(knob, 0x98, 0xb4, 2);
    wrongHeat = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], 9, -1, 0);
    (*(struct StewPictureSet *) gStewPictures).mWrongHeatPicture = wrongHeat;
    PlacePicture(wrongHeat, -0x32, 0x9f, 1);
    lowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 8, PICTURE_FLIP_X);
    (*(struct StewPictureSet *) gStewPictures).mHeatLowerLeft = lowerLeft;
    PlacePicture(lowerLeft, 0x74, 0x77, 2);
    lowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 8, 0);
    (*(struct StewPictureSet *) gStewPictures).mHeatLowerRight = lowerRight;
    PlacePicture(lowerRight, 0x8e, 0x77, 2);
    outerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 0xb, PICTURE_FLIP_X);
    (*(struct StewPictureSet *) gStewPictures).mHeatOuterLeft = outerLeft;
    PlacePicture(outerLeft, 0x60, 0x63, 0x29);
    outerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 0xb, 0);
    (*(struct StewPictureSet *) gStewPictures).mHeatOuterRight = outerRight;
    PlacePicture(outerRight, 0xa2, 0x63, 0x29);
    upperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 8, PICTURE_FLIP_X);
    (*(struct StewPictureSet *) gStewPictures).mHeatUpperLeft = upperLeft;
    PlacePicture(upperLeft, 0x74, 0x54, 0x29);
    upperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[0], -1, 0xb, 0);
    (*(struct StewPictureSet *) gStewPictures).mHeatUpperRight = upperRight;
    PlacePicture(upperRight, 0x8e, 0x54, 0x29);
    (*(struct StewPictureSet *) gStewPictures).mSurfacePicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], 3, -1, 0);
    if (gStewRecipe->mKind == 1) {
        PlacePicture((*(struct StewPictureSet *) gStewPictures).mSurfacePicture, 0x81, 0x5b, 0x27);
    } else {
        PlacePicture((*(struct StewPictureSet *) gStewPictures).mSurfacePicture, 0x81, (s16) (offsetY + 0x3f), 0x27);
    }
    (*(struct StewPictureSet *) gStewPictures).mStirPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], 0x10, -1, 0);
    PlacePicture((*(struct StewPictureSet *) gStewPictures).mStirPicture, 0x81,
                 (s16) (gStewRecipe->mSurfaceOffsetY + 0x2b + offsetY), 0x22);
    recipeIndex = gStewRecipeIndex;
    if (recipeIndex != 1 && recipeIndex != 0x16) {
        for (i = 0; i < 6; i++) {
            u16 random = StewRandomBelow(GetRandomState(), 3);
            baseSlot = i + 0x39;
            gStewPictures[baseSlot] = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], -1, random + 4, 0);
            gStewPictures[baseSlot]->mPriority = 0x24;
            StewScatterPiece(baseSlot);
        }
        SetPicturePrioritiesByY(gStewPictures, 6, 0x39, 0x19);
    }
    for (piece = 0; piece < gStewRecipe->mSetCount * 3; piece++) {
        slot = piece + 0x3f;
        set = piece / 3;
        gStewPictures[slot] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], -1, (set + gStewRecipe->mFirstIngredient) * 3 + 0xb, 0);
        gStewPictures[slot]->mPriority = 5;
        if (set >= gStewRecipe->mStartSetCount) {
            gStewPictures[slot]->mX = -0x64;
        } else {
            StewScatterPiece(slot);
        }
    }
    StewSortPieces(gStewRecipe->mStartSetCount * 3);
}

void StewPlay(void) {
    struct StewWork *work;
    s32 step;
    s32 stepCount;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 prevLevel;
    s32 offsetY;
    struct CookingState *cooking;
    s32 level;
    s32 i;
    s32 baseCell;
    s32 slot;
    s32 set;
    struct RandomState *random;
    s32 next;
    struct StewNote *notes;
    s32 index;
    s32 isAdd;
    s32 buttonId;
    s32 halfLength;
    s32 note;
    s32 blownCellBase;
    s32 stage;
    s32 barX;
    struct Picture *addedPicture;
    s32 kind;
    struct StewDropPiecesWork *dropWork;
    struct Picture *bar;
    s32 addFlags;
    s32 missedKind;
    s32 cellOrResult;
    struct Picture *firstPicture;
    s32 pictureY;
    struct Picture *secondPicture;
    struct StageProgress *progress;
    s32 blowFlags;
    s32 tapFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = 0;
    sawHeatNote = 0;
    isMissed = 0;
    prevLevel = work->mHeatLevel;
    offsetY = gStewRecipe->mKind != 2 ? 0 : 0x10;
    cooking = GetCooking();
    if ((work->mFlags & STEW_FLAG_STARTED) == 0) {
        work->mSpawnedCount = 0;
        work->mFlags = STEW_FLAG_STARTED;
    }
    if (UpdateHeatKnob(gStewPictures, &work->mHeatLevel, prevLevel, 0x2e, 0x36, 0x37) == TRUE) {
        if (prevLevel == HEAT_KNOB_RIGHT) {
            StopSound(0x2c);
        } else if (prevLevel == HEAT_KNOB_MIDDLE) {
            StopSound(0x2d);
        } else {
            StopSound(0x2e);
        }
        level = work->mHeatLevel;
        if (level == HEAT_KNOB_RIGHT) {
            PlaySoundEffect(0x2c);
        } else if (level == HEAT_KNOB_MIDDLE) {
            PlaySoundEffect(0x2d);
        } else {
            PlaySoundEffect(0x2e);
        }
    }
    if ((work->mFlags & STEW_FLAG_STIRRING) == 0) {
        StewCheckStir();
    } else {
        i = 0;
        if ((s16) work->mShownSetCount * 3 > 0) {
            do {
                slot = i + 0x3f;
                set = i / 3 + gStewRecipe->mFirstIngredient;
                if (IsPictureAnimFinished(gStewPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    SetPictureAnim(gStewPictures[slot],
                                   set * 3 + 0xb + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10));
                }
                i++;
            } while (i < (s16) work->mShownSetCount * 3);
        }
        if (IsPictureAnimFinished(gStewPictures[0x38]) != 0) {
            work->mFlags &= (0xffff & ~STEW_FLAG_STIRRING);
        }
    }
    if (GetMicSample() > 0xa) {
        work->mFlags |= STEW_FLAG_BLOWN;
    }
    if ((work->mFlags & STEW_FLAG_ADD_DUE) != 0 &&
        work->mButtonIds[work->mIngredientIndex] == GetAndClosePressedButton()) {
        work->mFlags |= STEW_FLAG_ADD_TAPPED;
    }
    work->mNoteFrames = work->mNoteFrames + 1;
    next = work->mSpawnedCount;
    if (next < work->mNoteCount) {
        notes = gStewNoteList;
        if (work->mNoteFrames >= notes[(s16) next].mDelay / gStewStage->mStageIndex) {
            gStewPictures[work->mSpawnedCount + 2] =
                CreatePicture(PICTURE_KIND_SUB, &gStewFiles[3], gStewNoteCells[notes[(s16) next].mKind], -1, 0);
            PlacePicture(gStewPictures[work->mSpawnedCount + 2], 0xfa, 0xb4, 1);
            gStewPictures[work->mSpawnedCount + 0x16] =
                CreatePicture(PICTURE_KIND_SUB, &gStewFiles[3], 9, -1, PICTURE_SCALED);
            PlacePicture(gStewPictures[work->mSpawnedCount + 0x16], 0xfa, 0xb4, 1);
            index = work->mSpawnedCount;
            gStewPictures[index + 0x16]->mScaleX = gStewNoteList[(s16) index].mLength;
            isAdd = IsStewAddNote(gStewNoteList[(s16) work->mSpawnedCount].mKind);
            if (isAdd != 0) {
                buttonId = FindFreeButtonSlot(isAdd);
                work->mButtonIds[work->mNextButtonIndex] = buttonId;
                ShowDisabledButton(buttonId, &gStewFiles[1], 0xdc, (s16) ((buttonId << 5) + 0x14),
                                   work->mNextButtonIndex + 7);
                work->mNextButtonIndex = work->mNextButtonIndex + 1;
            }
            work->mSpawnedCount = work->mSpawnedCount + 1;
            work->mNoteFrames = 0;
        }
    }
    stepCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
    for (step = 0; step < stepCount; step++) {
        for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
            halfLength = (u32) (gStewPictures[note + 0x16]->mScaleX << 8) >> 0x10;
            gStewPictures[note + 2]->mX--;
            gStewPictures[note + 0x16]->mX--;
            if (gStewPictures[note + 0x16]->mX - halfLength - 2 == 0x28) {
                SetPictureCell(gStewPictures[note + 0x16], 0xa);
                if (IsStewAddNote(gStewNoteList[note].mKind) == TRUE) {
                    work->mFlags |= STEW_FLAG_ADD_DUE;
                    EnableButton(work->mButtonIds[work->mIngredientIndex]);
                }
            }
            if (gStewNoteList[note].mKind == STEW_NOTE_BLOW) {
                baseCell = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 3;
                for (stage = 0; stage <= 1; stage++) {
                    if (gStewPictures[note + 0x16]->mX == 0x8c - stage * 0x32) {
                        if (work->mBoilStage < stage + 1) {
                            SetPictureCell(gStewPictures[0x4e], baseCell + 1 + stage);
                            work->mBoilStage = stage + 1;
                        } else {
                            work->mNextBoilStage = stage + 1;
                        }
                    }
                }
            }
            if (gStewNoteStates[note] == 0) {
                barX = gStewPictures[note + 0x16]->mX;
                if (barX - halfLength - 2 <= 0x28 && halfLength + barX >= 0x28) {
                    switch (gStewNoteList[note].mKind) {
                        case STEW_NOTE_HEAT_ZERO:
                            if (work->mHeatLevel == HEAT_KNOB_RIGHT) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_RIGHT;
                            break;
                        case STEW_NOTE_HEAT_ONE:
                            if (work->mHeatLevel == HEAT_KNOB_MIDDLE) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_MIDDLE;
                            break;
                        case STEW_NOTE_HEAT_TWO:
                            if (work->mHeatLevel == HEAT_KNOB_LEFT) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_LEFT;
                            break;
                        case STEW_NOTE_BLOW:
                            if ((work->mFlags & STEW_FLAG_BLOWN) != 0) {
                                isHit = 1;
                                work->mBoilStage = work->mNextBoilStage;
                                work->mNextBoilStage = 0;
                                blownCellBase = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 3;
                                SetPictureCell(gStewPictures[0x4e], blownCellBase + work->mBoilStage);
                            }
                            break;
                        case STEW_NOTE_STIR:
                            if ((work->mFlags & STEW_FLAG_STIRRING) != 0) {
                                isHit = 1;
                            }
                            break;
                        case STEW_NOTE_ADD_SOUP:
                        case STEW_NOTE_ADD:
                        case STEW_NOTE_ADD_PIECES:
                            if ((work->mFlags & STEW_FLAG_ADD_TAPPED) != 0) {
                                addedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1],
                                                             work->mIngredientIndex + 0xb, -1, 0);
                                gStewPictures[0x51] = addedPicture;
                                PlacePicture(addedPicture, 0x81, 0, 4);
                                kind = gStewNoteList[note].mKind;
                                dropWork = (struct StewDropPiecesWork *) (kind == STEW_NOTE_ADD_SOUP
                                                                              ? AddTask(AdvanceStewDropSoup, 0x15)
                                                                          : kind == STEW_NOTE_ADD_PIECES
                                                                              ? AddTask(AdvanceStewDropPieces, 0x15)
                                                                              : AddTask(AdvanceStewDrop, 0x15));
                                dropWork->mFlags = &work->mFlags;
                                dropWork->mShownSetCount = &work->mShownSetCount;
                                isHit = 1;
                                ShowCaption(
                                    gStewIngredientNames[GetLanguage()][gStewRecipeIndex][work->mIngredientIndex]);
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                    }
                    if (isHit == 1) {
                        gStewNoteStates[note] = NOTE_HIT;
                        SetPictureAnim(gStewPictures[0], 1);
                        PlaySoundEffect(8);
                    }
                    if ((u32) (u16) gStewNoteList[note].mKind <= STEW_NOTE_HEAT_ZERO) {
                        sawHeatNote = 1;
                    }
                }
            }
            bar = gStewPictures[note + 0x16];
            if (halfLength + bar->mX == 0x28) {
                SetPictureCell(bar, 9);
                addFlags = work->mFlags;
                if ((addFlags & STEW_FLAG_ADD_DUE) != 0) {
                    work->mFlags = addFlags & (0xffff & ~STEW_FLAG_ADD_DUE);
                }
            }
            if (gStewNoteStates[note] == 0 && halfLength + gStewPictures[note + 0x16]->mX < 0x28) {
                isMissed = 1;
                gStewNoteStates[note] = NOTE_MISSED;
                work->mFlags |= STEW_FLAG_MISTAKE;
                SetPictureAnim(gStewPictures[0], 2);
                PlaySoundEffect(0xa);
                missedKind = gStewNoteList[note].mKind;
                if (missedKind == STEW_NOTE_BLOW || IsStewAddNote(missedKind) == TRUE ||
                    cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                    gStewStage->mOutcome = STAGE_OUTCOME_OVER;
                    RecordStepResultWrapper(STEP_RESULT_POOR);
                    if (gStewNoteList[note].mKind == STEW_NOTE_BLOW) {
                        PlaySoundEffect(0x2f);
                        cellOrResult = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 2;
                        firstPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], -1, cellOrResult + 7, 0);
                        pictureY = offsetY + 0x3f;
                        gStewPictures[0x4f] = firstPicture;
                        PlacePicture(firstPicture, 0x81, (s16) (s32) pictureY, 0x27);
                        secondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], -1, cellOrResult + 8, 0);
                        gStewPictures[0x50] = secondPicture;
                        PlacePicture(secondPicture, 0x81, (s16) pictureY, 1);
                    }
                    StewStopHeatSound();
                    work->mUpdateCallback = StewWaitEnd;
                    return;
                }
            }
            if (halfLength + gStewPictures[note + 0x16]->mX <= -0x50) {
                FreePictureAndClearPointer(&gStewPictures[note + 2]);
                FreePictureAndClearPointer(&gStewPictures[note + 0x16]);
                work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                if (work->mFirstNoteIndex >= work->mNoteCount) {
                    if ((work->mFlags & STEW_FLAG_MISTAKE) == 0) {
                        progress = gStewStage;
                        if (progress->mStageCount - 1 <= progress->mStageIndex) {
                            progress->mOutcome = STAGE_OUTCOME_CLEARED;
                        }
                        cellOrResult = STEP_RESULT_GOOD;
                    } else {
                        gStewStage->mOutcome = STAGE_OUTCOME_OVER;
                        cellOrResult = STEP_RESULT_FAIR;
                    }
                    RecordStepResultWrapper(cellOrResult);
                    work->mUpdateCallback = StewWaitEnd;
                    StewStopHeatSound();
                    return;
                }
            }
        }
        blowFlags = work->mFlags;
        if ((blowFlags & STEW_FLAG_BLOWN) != 0) {
            work->mFlags = blowFlags & (0xffff & ~STEW_FLAG_BLOWN);
        }
    }
    if (stepCount <= 0) {
        return;
    }
    if (sawHeatNote == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
        work->mFlags |= STEW_FLAG_MISTAKE;
        if (gStewPictures[0x52]->mX == -0x32 && isMissed == 0) {
            StopSound(0xa);
            PlaySoundEffect(0xa);
        }
        gStewPictures[0x52]->mX = 0xb4;
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            gStewStage->mOutcome = STAGE_OUTCOME_OVER;
            RecordStepResultWrapper(STEP_RESULT_POOR);
            work->mUpdateCallback = StewWaitEnd;
            return;
        }
    } else {
        gStewPictures[0x52]->mX = -0x32;
    }
    tapFlags = work->mFlags;
    if ((tapFlags & STEW_FLAG_ADD_TAPPED) != 0) {
        work->mFlags = tapFlags & (0xffff & ~STEW_FLAG_ADD_TAPPED);
    }
}

void StewCheckStir(void) {
    struct StewWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 held;
    s32 *flagsPtr;
    s32 sideFlags;
    s32 sideBit;
    s32 leftX;
    s32 touchX;
    s32 rightX;
    s32 rereadTouchX;
    s32 newFlags;
    s32 swiped;
    s32 i;
    s32 set;
    struct RandomState *random;

    work = GetCurrentTask();
    touch = GetTouch();
    if (IsPictureDown((*(struct StewPictureSet *) gStewPictures).mStirPicture, 0) != 0) {
        work->mFlags = work->mFlags | STEW_FLAG_STIR_HELD;
    }
    flags = work->mFlags;
    held = flags & STEW_FLAG_STIR_HELD;
    if (held == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        flagsPtr = &work->mFlags;
        work->mFlags = flags & (0xffff & ~STEW_FLAG_STIR_HELD);
        if ((work->mFlags & STEW_FLAG_SWIPED) != 0) {
            *flagsPtr = *flagsPtr & (0xffff & ~STEW_FLAG_SWIPED);
        }
        sideFlags = work->mFlags;
        sideBit = sideFlags & STEW_FLAG_SWIPED;
        if (sideBit != 0) {
            sideBit = sideFlags & (0xffff & ~STEW_FLAG_SWIPED);
            work->mFlags = sideBit;
        }
        return;
    }
    leftX = (*(struct StewPictureSet *) gStewPictures).mStirPicture->mX - 3;
    touchX = touch->mX;
    if (touchX <= leftX) {
        work->mFlags = flags | STEW_FLAG_SWIPED;
    }
    rightX = (*(struct StewPictureSet *) gStewPictures).mStirPicture->mX + 3;
    rereadTouchX = touch->mX;
    if (rereadTouchX >= rightX) {
        work->mFlags = work->mFlags | STEW_FLAG_SWIPED;
    }
    newFlags = work->mFlags;
    swiped = newFlags & STEW_FLAG_SWIPED;
    if (swiped == 0) {
        return;
    }
    if (swiped == 0) {
        return;
    }
    work->mFlags = newFlags & (0xffff & ~STEW_FLAG_STIR_HELD);
    work->mFlags = work->mFlags & (0xffff & ~STEW_FLAG_SWIPED);
    work->mFlags = work->mFlags & (0xffff & ~STEW_FLAG_SWIPED);
    work->mFlags = work->mFlags | STEW_FLAG_STIRRING;
    PlaySoundEffect(0x3c);
    SetPictureAnim((*(struct StewPictureSet *) gStewPictures).mStirPicture, 0);
    (*(struct StewPictureSet *) gStewPictures).mStirPicture->mPriority = 4;
    ((struct StewStirWork *) AddTask(AdvanceStewStir, 0x15))->mStirFrames = 0;
    for (i = 0; i < work->mShownSetCount * 3; i++) {
        set = i / 3 + gStewRecipe->mFirstIngredient;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        SetPictureAnim(gStewPictures[i + 0x3f], set * 3 + 0xb + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10));
    }
}

void AdvanceStewStir(void) {
    struct StewStirWork *work;

    work = GetCurrentTask();
    work->mStirFrames = work->mStirFrames + 1;
    if (work->mStirFrames == 0x30) {
        (*(struct StewPictureSet *) gStewPictures).mStirPicture->mPriority = 0x26;
    }
    if (IsPictureAnimFinished((*(struct StewPictureSet *) gStewPictures).mStirPicture) == 0) {
        return;
    }
    (*(struct StewPictureSet *) gStewPictures).mStirPicture->mPriority = 0x22;
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDropSoup(void) {
    struct StewDropPiecesWork *work;
    struct Picture *added;
    s32 recipeIndex;
    s32 i;
    struct RandomState *random;
    s32 *flags;

    work = GetCurrentTask();
    added = (*(struct StewPictureSet *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct StewPictureSet *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    recipeIndex = gStewRecipeIndex;
    if (recipeIndex != 1 && recipeIndex != 0x16) {
        for (i = 0; i < 6; i++) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            SetPictureAnim(gStewPictures[i + 0x39], (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) + 1);
        }
    }
    SetPictureCell((*(struct StewPictureSet *) gStewPictures).mSurfacePicture, 0);
    flags = work->mFlags;
    *flags = *flags | STEW_FLAG_SOUP_CHANGED;
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDrop(void) {
    struct StewDropPiecesWork *work;
    struct Picture *added;

    work = GetCurrentTask();
    added = (*(struct StewPictureSet *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct StewPictureSet *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    work->mRemoveRequested = TRUE;
}

void AdvanceStewDropPieces(void) {
    struct StewDropPiecesWork *work;
    struct Picture *added;
    s32 i;
    s32 slot;

    work = GetCurrentTask();
    added = (*(struct StewPictureSet *) gStewPictures).mAddedPicture;
    added->mY = added->mY + 4;
    if ((*(struct StewPictureSet *) gStewPictures).mAddedPicture->mY < 0x3f) {
        return;
    }
    for (i = *work->mShownSetCount * 3; i < (*work->mShownSetCount + 1) * 3; i++) {
        slot = i + 0x3f;
        gStewPictures[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gStewFiles[1], -1,
                                            (i / 3 + gStewRecipe->mFirstIngredient) * 3 + 0xb, 0);
        gStewPictures[slot]->mPriority = 5;
        StewScatterPiece(slot);
    }
    *work->mShownSetCount += 1;
    StewSortPieces((s16) *work->mShownSetCount * 3);
    FreePictureAndClearPointer(&gStewPictures[0x51]);
    work->mRemoveRequested = TRUE;
}

void StewScatterPiece(s32 slot) {
    struct StewRecipe *recipe;
    s32 offsetY;
    s16 spread;
    struct RandomState *randomX;
    struct RandomState *randomY;
    u16 spreadU16;
    u16 jitter;

    recipe = gStewRecipe;
    if (recipe->mKind != 2) {
        offsetY = 0;
    } else {
        offsetY = 0x10;
    }
    spread = 0x20 - recipe->mSurfaceOffsetY;
    randomX = GetRandomState();
    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
    gStewPictures[slot]->mX = (u16) ((u32) ((randomX->mValue >> 0x10) * 0x3c) >> 0x10) + 0x63;
    randomY = GetRandomState();
    randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
    spreadU16 = spread;
    if (spreadU16 == 0) {
        jitter = randomY->mValue >> 0x10;
    } else {
        jitter = (u32) ((randomY->mValue >> 0x10) * spreadU16) >> 0x10;
    }
    offsetY = offsetY + 0x3f - spread;
    gStewPictures[slot]->mY = offsetY + jitter;
}

void StewStopHeatSound(void) {
    s32 level;

    level = ((struct StewWork *) GetCurrentTask())->mHeatLevel;
    if (level == HEAT_KNOB_RIGHT) {
        StopSound(0x2c);
        return;
    }
    if (level == HEAT_KNOB_MIDDLE) {
        StopSound(0x2d);
        return;
    }
    StopSound(0x2e);
}

void StewWaitEnd(void) {
    struct StewWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void StewSortPieces(s32 count) {
    SetPicturePrioritiesByY(gStewPictures, count, 0x3f, 0xa);
}

BOOL IsStewAddNote(s32 kind) {
    return (u32) (kind - STEW_NOTE_ADD_SOUP) <= STEW_NOTE_ADD_PIECES - STEW_NOTE_ADD_SOUP;
}
