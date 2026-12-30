#include "cooking/recipes_and_cooking_progress.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "wireless/multiboot.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "steps/separate_stock.h"
#include "steps/separate_sprouts.h"
#include "cooking/step_result_advance.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "steps/slice_up.h"
#include "steps/peel_egg.h"
#include "steps/beat_egg.h"
#include "steps/place_on_stick.h"
#include "steps/coat.h"
#include "steps/toss_pan.h"
#include "steps/cook_amount.h"
#include "steps/roll_dough.h"
#include "widgets/piece_counter.h"
#include "steps/cut_shape.h"
#include "steps/pour_hot_water.h"
#include "steps/rice_ball.h"
#include "steps/sandwich.h"
#include "steps/slice_onion.h"
#include "steps/roll_coating.h"
#include "steps/wash_rice.h"
#include "steps/remove_tendon.h"
#include "steps/measure_rice.h"
#include "steps/deep_fry.h"
#include "steps/mash_potato.h"
#include "steps/grate.h"
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
#include "steps/knead.h"
#include "steps/tear_leaf.h"
#include "steps/chop.h"
#include "steps/stuff_cabbage.h"
#include "steps/peel.h"
#include "steps/charcoal_grill.h"
#include "steps/weigh_meat.h"
#include "steps/fold_dumpling.h"
#include "steps/peel_shrimp.h"
#include "steps/spring_roll.h"
#include "steps/roll_meatball.h"
#include "steps/stuff.h"
#include "steps/pound_rice.h"
#include "steps/roll_sushi.h"
#include "cooking/stage_message.h"
#include "steps/saute.h"
#include "steps/add_ingredients.h"
#include "terminate_by_endless_halt.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "wireless/wireless_state.h"
#include "wireless/wireless_session.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/touch.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"
#include "steps/pour_pot.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/add_toppings.h"
#include "steps/arrange_plate.h"
#include "steps/fry_dumpling.h"
#include "steps/pan_fry_egg.h"
#include "steps/steam.h"
#include "steps/break_egg.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/rice_timer.h"
#include "steps/cut_squid.h"
#include "steps/remove_foam.h"
#include "steps/peel_potato.h"
#include "steps/saute_toss.h"
#include "steps/sushi_rice.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/separate_yolk.h"
#include "steps/coat_foods.h"

s32 gStarterRecipeIds[16] = {1, 5, 0xb, 0xe, 0x11, 0x16, 0x1b, 0x1e, 0x26, 0x2c, 0x32, 0x36, 0x3c, 0x3e, 0x42, 0};

struct Recipe gRecipes[81] = {
    {"999",
     "\x7fW\x88"
     "F",
     0,
     0,
     0,
     0,
     0,
     0,
     0,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"000", "b\xb4\xcf\xf3", "b\xb4\xcf\xf3", "bi\x93", 7, 1, 1, 1, 1, {0}, {0x9a, 0x9b, 0x12b, 0x57, 0xb0, 0, 0,
                                                                             0,    0,    0,     0,    0,    0, 0,
                                                                             0,    0,    0,     0,    0,    0}},
    {"001",
     "bJ\xe2\xc1",
     "bJ\xe2\xc1",
     "b\xe2\xc1"
     "D\x8a",
     0,
     2,
     1,
     0,
     0,
     {0},
     {0x9a, 0x9b, 0x57, 0xb3, 0x122, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"002", "bO\x8aTo\x93", "bO\x8aTo\x93", "bO\x8aTo\x93", 2, 0, 1, 0, 1, {0}, {0x9a, 0x9b, 0x57, 0x63, 0xb2, 0, 0,
                                                                                 0,    0,    0,    0,    0,    0, 0,
                                                                                 0,    0,    0,    0,    0,    0}},
    {"003",
     "b\xbf\xb1\xce\xb3To\x93",
     "b\xbf\xb1\xce\xb3To\x93",
     "b\xbf\xb1\xce\xb3To\x93",
     0,
     0,
     1,
     0,
     1,
     {0},
     {0x9a, 0x9b, 0x57, 0xa8, 0xc8, 0xbc, 0x7f, 0xb2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"010", "b\x7f]W\x8b", "b\x7f]W\x8b", "b\x7f]W\x8b", 0, 0, 1, 0, 1, {0}, {0xbb, 0x12c, 0x9e, 0x3a, 0xd6, 0x3d, 0,
                                                                              0,    0,     0,    0,    0,    0,    0,
                                                                              0,    0,     0,    0,    0,    0}},
    {"011", "b\xc8\xf3X\x8b", "b\xc8\xf3X\x8b", "b\xc8\xf3X\x8b", 0, 0, 1, 0, 1, {0}, {0xbb, 0xbc, 0xc5, 1, 0x21,
                                                                                       0x39, 0,    0,    0, 0,
                                                                                       0,    0,    0,    0, 0,
                                                                                       0,    0,    0,    0, 0}},
    {"020",
     "b\xc1\xe3\xfc\xcf\xf3",
     "b\xc1\xe3\xfc\xcf\xf3",
     "b\xc1\xe3\xfc\xcf\xf3",
     0x4e,
     1,
     2,
     2,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0x12d, 0xaf, 0x5d, 0xb8, 0x22, 0x104, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"021",
     "b\xab\xcb\xc1\xe3\xfc\xcf\xf3",
     "b\xab\xcb\xc1\xe3\xfc\xcf\xf3",
     "b\xab\xcb\xc1\xe3\xfc\xcf\xf3",
     0,
     0,
     2,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0xaf, 0x5d, 0xaa, 0xef, 0xb8, 0x2f, 0x10c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"022",
     "b\xa8\xd3\xc1\xe3\xfc\xcf\xf3",
     "b\xa8\xd3\xc1\xe3\xfc\xcf\xf3",
     "b\xa8\xd3\xc1\xe3\xfc\xcf\xf3",
     0,
     0,
     2,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0xaf, 0x5d, 0xee, 0xb8, 0x30, 0x10b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"023",
     "b\xc1\xad\xf3\xe9\xa4\xb9",
     "b\xc1\xad\xf3\xe9\xa4\xb9",
     "b\xc1\xad\xf3\xe9\xa4\xb9",
     0,
     1,
     2,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 4, 0xb7, 0x2e, 0x106, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"030",
     "bBd\x84M\xbf\xde\xb4",
     "bBd\x84M\xbf\xde\xb4",
     "b\xbf\xde\xb4\xe4\xad",
     0x24,
     2,
     1,
     0,
     0,
     {0},
     {0xaf, 0xce, 0x64, 0xcf, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"040", "b\xaa\xe0\xec\xc4", "b\xaa\xe0\xec\xc4", "b\xaa\xe0\xec\xc4", 0x4f, 2, 2, 0, 0, {0}, {0xaf, 0xce, 0x12e,
                                                                                                   0xb7, 0xcc, 0x8e,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0}},
    {"041", "b\xaa\xe0\xe9\xa4\xb9", "b\xaa\xe0\xe9\xa4\xb9", "b\xaa\xe0", 0, 2, 2, 0, 0, {0}, {0xaf,  0xce, 4,
                                                                                                0x10d, 0xc9, 0xba,
                                                                                                0xb7,  0x2e, 0x106,
                                                                                                0xcd,  0x8e, 0,
                                                                                                0,     0,    0,
                                                                                                0,     0,    0,
                                                                                                0,     0}},
    {"050", "b\xc8\xf3\xab\xc4", "b\xc8\xf3\xab\xc4", "b\xab\xc4", 0x20, 2, 0, 0, 3, {0}, {0xf3, 0x12f, 0xf1, 0xfc,
                                                                                           0xf6, 0x130, 0x14, 0x119,
                                                                                           0,    0,     0,    0,
                                                                                           0,    0,     0,    0,
                                                                                           0,    0,     0,    0}},
    {"051", "bOW\xab\xc4", "bOW\xab\xc4", "bOW\xab\xc4", 0, 2, 1, 0, 0, {0}, {0xf3, 2, 0xa2, 0xd8, 0xfd, 0xf7, 0x15,
                                                                              0,    0, 0,    0,    0,    0,    0,
                                                                              0,    0, 0,    0,    0,    0}},
    {"052", "b\xab\xc4i\x93", "b\xab\xc4i\x93", "b\xab\xc4i\x93", 0x29, 0, 1, 0, 2, {0}, {0xf3, 0xf1, 0xfc, 0xf6, 0x14,
                                                                                          0xab, 0xc0, 0x6e, 0xaf, 0xce,
                                                                                          0xdd, 0,    0,    0,    0,
                                                                                          0,    0,    0,    0,    0}},
    {"060",
     "b\xcf\xf3\xd0\xfc\xb0",
     "b\xcf\xf3\xd0\xfc\xb0",
     "b\xcf\xf3\xd0\xfc\xb0",
     0x2f,
     2,
     0,
     0,
     3,
     {0},
     {0x10d, 0xc9, 0xba, 0xb7, 0x22, 0x131, 0x65, 0x92, 0x8c, 0x132, 0xa, 0x115, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"061",
     "b\x8fuF\xcf\xf3\xd0\xfc\xb0",
     "b\x8fuF\xcf\xf3\xd0\xfc\xb0",
     "b\x8fuF\xcf\xf3\xd0\xfc\xb0",
     0,
     2,
     0,
     0,
     3,
     {0},
     {0x10d, 0xc9, 0xba, 0xb7, 0x22, 0x66, 0x92, 0x8c, 0xa, 0x4e, 0x83, 0x11b, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"062",
     "b\xe1\xf3\xc1\xab\xc4",
     "b\xe1\xf3\xc1\xab\xc4",
     "b\xe1\xf3\xc1",
     0x22,
     2,
     0,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0xb7, 0x22, 0x65, 0x92, 0x8c, 0xfe, 0xf8, 0x16, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"063",
     "b\xc8\xde\xc8kS\x7f\xcf\xf3\xd0\xfc\xb0",
     "b\xc8\xde\xc8kS\x7f$b\x00\x00\xcf\xf3\xd0\xfc\xb0",
     "bkS\x7f\xcf\xf3\xd0\xfc\xb0",
     0,
     2,
     0,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0xb7, 0x22, 0x65, 0x92, 0x8c, 0x13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"064",
     "b\xa2\xe1\xea\xab\xf3\xcf\xf3\xd0\xfc\xb0",
     "b\xa2\xe1\xea\xab\xf3$b\x00\x00\xcf\xf3\xd0\xfc\xb0",
     "b\x81`~\xcf\xf3\xd0\xfc\xb0",
     0,
     2,
     0,
     0,
     3,
     {0},
     {0x10d, 0xc9, 0xba, 0xb7, 0x22, 0x65, 0x92, 0x8c, 0xaf, 0xb, 0xc, 0x11d, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"070",
     "b\xab\xec\xfc\xe9\xa4\xb9",
     "b\xab\xec\xfc\xe9\xa4\xb9",
     "b\xab\xec\xfc",
     0x44,
     1,
     2,
     2,
     0,
     {0},
     {0xd2, 0x134, 0x9f, 2, 0x26, 0x9c, 0x3c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"071",
     "b\xb7\xfc\xd5\xfc\xc9\xab\xec\xfc",
     "b\xb7\xfc\xd5\xfc\xc9\xab\xec\xfc",
     "b\xb7\xfc\xd5\xfc\xc9\xab\xec\xfc",
     0,
     0,
     2,
     0,
     0,
     {0},
     {0xee, 0xd0, 0xa3, 0x29, 0x9c, 0x52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"072",
     "b\xd3\xfc\xd5\xab\xec\xfc",
     "b\xd3\xfc\xd5\xab\xec\xfc",
     "b\xd3\xfc\xd5\xab\xec\xfc",
     0,
     0,
     2,
     0,
     0,
     {0},
     {0xd2, 0x9f, 0xa9, 0xb9, 0x28, 0x135, 0x9c, 0x51, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"073",
     "b\xe4\xb5\xa4\xab\xec\xfc",
     "b\xe4\xb5\xa4\xab\xec\xfc",
     "b\xe4\xb5\xa4\xab\xec\xfc",
     0x17,
     0,
     2,
     0,
     0,
     {0},
     {0xd2, 0xa0, 0x27, 0x9c, 0x53, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"074",
     "b\xd3\xfc\xd5\xb7\xc1\xe5\xfc",
     "b\xd3\xfc\xd5\xb7\xc1\xe5\xfc",
     "b\xb7\xc1\xe5\xfc",
     0,
     2,
     2,
     0,
     0,
     {0},
     {0xd2, 0x9f, 0xa9, 0xb9, 0x28, 0x9c, 0x54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"080", "b\xae\xe7\xa6\xb6", "b\xae\xe7\xa6\xb6", "b\xae\xe7\xa6\xb6", 0x49, 2, 1, 0, 0, {0}, {0xcb, 0xbd, 0xc4,
                                                                                                   0x67, 0x93, 0x137,
                                                                                                   0xe8, 0xec, 0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0}},
    {"081",
     "b\xa8\xd3\xae\xe7\xa6\xb6",
     "b\xa8\xd3\xae\xe7\xa6\xb6",
     "b\xa8\xd3\xae\xe7\xa6\xb6",
     0x39,
     2,
     1,
     0,
     0,
     {0},
     {0xee, 0xbe, 0xa8, 0xca, 0xc2, 0x84, 0x69, 0x99, 0xeb, 0xd5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"082",
     "bBR\xae\xe7\xa6\xb6",
     "bBR\xae\xe7\xa6\xb6",
     "bBR\xae\xe7\xa6\xb6",
     0x1c,
     2,
     1,
     0,
     0,
     {0},
     {0xcb, 0xbd, 0xc4, 0x67, 0x93, 0xe8, 0x17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"090",
     "b\xe4\xb5\xa4"
     "D_\x81",
     "b\xe4\xb5\xa4"
     "D_\x81",
     "b\xe4\xb5\xa4"
     "D_\x81",
     0x1f,
     2,
     1,
     0,
     0,
     {0},
     {0xad, 0xf0, 9, 0x80, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"091",
     "b\xc1\xf3\xb8\xe3\xaa\xed\xfc\xb9",
     "b\xc1\xf3\xb8\xe3\xaa\xed\xfc\xb9",
     "bN\x85"
     "F\xcb\xaf"
     "D_\x81",
     0,
     2,
     1,
     0,
     0,
     {0},
     {0xbf, 0xa8, 0xc8, 0x6a, 7, 0x62, 0x24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"100",
     "b\xa8\xd3\xd5\xe9\xa4",
     "b\xa8\xd3\xd5\xe9\xa4",
     "b\xa8\xd3\xd5\xe9\xa4",
     0x35,
     2,
     0,
     0,
     3,
     {0},
     {0xee, 0x139, 0xff, 0xf9, 0x18, 0x118, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"101",
     "b\xa8\xd3"
     "f\x93",
     "b\xa8\xd3"
     "f\x93",
     "b\xa8\xd3"
     "f\x93",
     0,
     2,
     1,
     0,
     0,
     {0},
     {0xee, 0xe7, 0x68, 0x89, 0x19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"110",
     "b\xa4\xab\xd5\xe9\xa4",
     "b\xa4\xab\xd5\xe9\xa4",
     "b\xa4\xab\xd5\xe9\xa4",
     0,
     2,
     0,
     0,
     0,
     {0},
     {0xd0, 0x13a, 0x101, 0xfb, 0x1e, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"111",
     "b\xa4\xab"
     "f\x93",
     "b\xa4\xab"
     "f\x93",
     "b\xa4\xab"
     "f\x93",
     0x34,
     2,
     0,
     0,
     0,
     {0},
     {0xd0, 0xe7, 0x68, 0x8a, 0x1f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"120", "b\x86g\xbf\xde\xb4", "b\x86g\xbf\xde\xb4", "b\xbf\xde\xb4", 0x46, 2, 0, 0, 0, {0}, {0x9d, 0x3b, 0xdf, 0,
                                                                                                 0,    0,    0,    0,
                                                                                                 0,    0,    0,    0,
                                                                                                 0,    0,    0,    0,
                                                                                                 0,    0,    0,    0}},
    {"130", "b\xe4\xad\xc8\xea", "b\xe4\xad\xc8\xea", "b\xe4\xad\xc8\xea", 0, 2, 0, 0, 0, {0}, {0xac, 0xa2, 0xd9, 0xda,
                                                                                                0,    0,    0,    0,
                                                                                                0,    0,    0,    0,
                                                                                                0,    0,    0,    0,
                                                                                                0,    0,    0,    0}},
    {"140", "b\xab\xe9\xa2\xb2", "b\xab\xe9\xa2\xb2", "b\xab\xe9\xa2\xb2", 0x27, 2, 1, 0, 0, {0}, {0xac, 0x84, 0x6d,
                                                                                                   0x94, 0x85, 0x1b,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0}},
    {"150",
     "b\xc8\xeakOn\xc8\xde\xc8k",
     "b\xc8\xeakOn$b\x00\x00\xc8\xde\xc8k",
     "b\xc8\xde\xc8\xbd\xfc\xb9",
     0x25,
     2,
     0,
     0,
     0,
     {0},
     {0xac, 0xa3, 0x13b, 0x2a, 0x3e, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"151",
     "b\xc8\xeakOn\xaf\xea\xfc\xe0k",
     "b\xc8\xeakOn$b\x00\x00\xaf\xea\xfc\xe0k",
     "b\xaf\xea\xfc\xe0\xbd\xfc\xb9",
     0x3f,
     2,
     0,
     0,
     0,
     {0},
     {0xac, 0xa3, 0xbc, 0x37, 0x85, 0xb7, 0xd, 0x7e, 0x59, 0x3f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"152", "bJ\x84Si\x93", "bJ\x84Si\x93", "bJ\x84Si\x93", 0, 0, 1, 0, 2, {0}, {4, 0xc0, 0x6e, 0xaf, 0xce, 0x2a, 0xdc,
                                                                                 0, 0,    0,    0,    0,    0,    0,
                                                                                 0, 0,    0,    0,    0,    0}},
    {"160", "bkO\xb8\xe3\xac", "bkO\xb8\xe3\xac", "bkO\xb8\xe3\xac", 0, 2, 1, 0, 0, {0}, {0xd2, 0xa4, 0xbc, 0xc0, 0x36,
                                                                                          0xde, 0x40, 0,    0,    0,
                                                                                          0,    0,    0,    0,    0,
                                                                                          0,    0,    0,    0,    0}},
    {"170",
     "b\xdd\xfc\xaf\xbd\xc6\xfc",
     "b\xdd\xfc\xaf\xbd\xc6\xfc",
     "b\xdd\xfc\xaf",
     0,
     2,
     0,
     0,
     3,
     {0},
     {0xf1, 0xf3, 0xf4, 0x86, 0xe, 0x11a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"180", "b\xb9\xc6\xfc\xad", "b\xb9\xc6\xfc\xad", "b\xb9\xc6\xfc\xad", 0x2b, 2, 0, 0, 3, {0}, {0xf2,  0xf5, 0xb7,
                                                                                                   0x13c, 0xf,  0x116,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0}},
    {"181",
     "b\x8fuF\xb9\xc6\xfc\xad",
     "b\x8fuF\xb9\xc6\xfc\xad",
     "b\x8fuF\xb9\xc6\xfc\xad",
     0,
     0,
     0,
     0,
     3,
     {0},
     {0xf2, 0xf5, 0xb7, 0xf, 0x4e, 0x83, 0x11c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"190", "b", "bjW", "bjW", 0, 0, 0, 3, 0, {0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"200", "bkO\xc0\xf3\xb4", "bkO\xc0\xf3\xb4", "bkO\xc0\xf3\xb4", 0x30, 2, 0, 0, 0, {0}, {0x84, 0xc1,  0xe4, 0x6f,
                                                                                             0x92, 0x103, 0x8b, 0x1c,
                                                                                             0x41, 0,     0,    0,
                                                                                             0,    0,     0,    0,
                                                                                             0,    0,     0,    0}},
    {"210",
     "b\xd4\xfc\xde\xf3nkOe\x81",
     "b\xd4\xfc\xde\xf3n$b\x00\x00kOe\x81",
     "bkOe\x81",
     0x31,
     2,
     0,
     0,
     0,
     {0},
     {0xa1, 0xa8, 0xca, 0xc2, 0xc1, 0x77, 0x92, 0x11e, 0xed, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"220",
     "b\xed\xfc\xeb\xad\xe3\xd9\xc4",
     "b\xed\xfc\xeb\xad\xe3\xd9\xc4",
     "b\xed\xfc\xeb\xad\xe3\xd9\xc4",
     0,
     2,
     0,
     0,
     0,
     {0},
     {0xe5, 0x70, 0x92, 0xad, 0x42, 0xd1, 0x43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"230",
     "b\xdd\xc6\xc8\xb5\xe9\xc0",
     "b\xdd\xc6\xc8\xb5\xe9\xc0",
     "b\xdd\xc6\xb5\xe9",
     0x33,
     2,
     0,
     0,
     5,
     {0},
     {0xd3, 0xbc, 0x44, 0xe6, 0xa4, 0xc7, 0x71, 0x5b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"231", "b\xb3\xed\xc3\xb1", "b\xb3\xed\xc3\xb1", "b\xb3\xed\xc3\xb1", 0x2a, 2, 0, 0, 0, {0}, {0x56, 0xe6, 0x82,
                                                                                                   0xb7, 0x2b, 0x81,
                                                                                                   0x95, 0x8d, 0x100,
                                                                                                   0xfa, 0x1d, 0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0}},
    {"240", "bKMBR", "bKMBR", "bKMBR", 0, 2, 1, 0, 0, {0}, {0xc0, 0xbc, 0xe7, 0x78, 0x5e, 0x20, 0, 0, 0, 0,
                                                            0,    0,    0,    0,    0,    0,    0, 0, 0, 0}},
    {"250", "b\xa8\xd3\xc1\xea", "b\xa8\xd3\xc1\xea", "b\xa8\xd3\xc1\xea", 0, 2, 0, 0, 0, {0}, {0xee, 0x87,  0xbb, 0x74,
                                                                                                0x5c, 0x109, 0,    0,
                                                                                                0,    0,     0,    0,
                                                                                                0,    0,     0,    0,
                                                                                                0,    0,     0,    0}},
    {"260",
     "b\xb9\xd1\xb2\xc6\xa3\xca\xdd\xea\xbf\xf3",
     "b\xb9\xd1\xb2\xc6\xa3$b\x00\x00\xca\xdd\xea\xbf\xf3",
     "b\xb9\xd1\xb2\xc6\xa3",
     0x3d,
     1,
     0,
     0,
     0,
     {0},
     {0x45, 0xe0, 0x13e, 0xa5, 0xc0, 0xbf, 0x2c, 0x107, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"261",
     "b\xdf\xfc\xc8\xbd\xfc\xb9\xb9\xd1\xb2\xc6\xa3",
     "b\xdf\xfc\xc8\xbd\xfc\xb9$b\x00\x00\xb9\xd1\xb2\xc6\xa3",
     "b\xdf\xfc\xc8\xbd\xfc\xb9",
     0,
     0,
     0,
     0,
     0,
     {0},
     {0x45, 0xe0, 0x10d, 0xc9, 0xba, 0xc4, 0x31, 0x48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"262",
     "b\xb7\xfc\xd5\xfc\xc9\xb9\xd1\xb2\xc6\xa3",
     "b\xb7\xfc\xd5\xfc\xc9$b\x00\x00\xb9\xd1\xb2\xc6\xa3",
     "b\xb7\xfc\xd5\xfc\xc9\xb9\xd1",
     0,
     0,
     0,
     0,
     0,
     {0},
     {0x45, 0xe0, 0xee, 0xd0, 0xc4, 0x32, 0x108, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"270",
     "b\xa8\xd3\xef\xf3\xbf\xf3",
     "b\xa8\xd3\xef\xf3\xbf\xf3",
     "b\xef\xf3\xbf\xf3",
     0,
     2,
     2,
     0,
     2,
     {0},
     {0xee, 0xbe, 0x79, 0x99, 0xea, 0x50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"280", "b", "bjW", "bjW", 0, 0, 0, 3, 0, {0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"290", "bJSn\x7f\x84M", "bJSn\x7f\x84M", "bJSn\x7f\x84M", 0, 2, 1, 0, 0, {0}, {0xaf, 0x7c, 0x5f, 0xcb, 0xbd,
                                                                                    0x7d, 0x12, 0x90, 0,    0,
                                                                                    0,    0,    0,    0,    0,
                                                                                    0,    0,    0,    0,    0}},
    {"300", "b\xbf\xb3\xe4\xad", "b\xbf\xb3\xe4\xad", "b\xbf\xb3\xe4\xad", 0x3b, 2, 1, 0, 0, {0}, {0xa7,  0x7a, 0x5f,
                                                                                                   0x124, 0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0,    0,
                                                                                                   0,     0}},
    {"310",
     "b\xab\xc3\xd7\xe9\xfc\xe1\xf3",
     "b\xab\xc3\xd7\xe9\xfc\xe1\xf3",
     "b\xab\xc3\xd7\xe9\xfc\xe1\xf3",
     0x48,
     0,
     1,
     0,
     4,
     {0},
     {0x121, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"320",
     "bUKjn\xe0\xcb\xa8\xeb",
     "bUKjn\xe0\xcb\xa8\xeb",
     "b\xe0\xcb\xa8\xeb",
     0x4c,
     2,
     0,
     0,
     3,
     {0},
     {0x88, 0xb7, 0x10, 0x117, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"330",
     "b\xde\xab\xed\xcb\xb0\xe9\xbf\xf3",
     "b\xde\xab\xed\xcb\xb0\xe9\xbf\xf3",
     "b\xb0\xe9\xbf\xf3",
     0,
     2,
     0,
     0,
     0,
     {0},
     {0xb7, 0x61, 0x4c, 0x13f, 0xee, 0x33, 0x4d, 0x112, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"331", "b\xc9\xea\xa2", "b\xc9\xea\xa2", "b\xc9\xea\xa2", 0, 2, 0, 0, 0, {0}, {0xb7, 0x61,  0x4c,  4,    0xc0,
                                                                                    0x34, 0x106, 0x113, 0xb5, 0,
                                                                                    0,    0,     0,     0,    0,
                                                                                    0,    0,     0,     0,    0}},
    {"340", "b", "bjW", "bjW", 0, 0, 0, 3, 0, {0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"350",
     "b\xb5\xf3\xc9\xa4\xc3\xc1",
     "b\xb5\xf3\xc9\xa4\xc3\xc1",
     "b\xb5\xf3\xc9\xa4\xc3\xc1",
     0x43,
     0,
     0,
     0,
     5,
     {0},
     {0xae, 0xc7, 6, 0x126, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"360", "b\xd4\xb6", "b\xd4\xb6", "b\xd4\xb6", 0x45, 2, 0, 0, 0, {0}, {0x72, 0x96, 0x110, 6, 8, 0x91, 0x111,
                                                                           0xb6, 0,    0,     0, 0, 0,    0,
                                                                           0,    0,    0,     0, 0, 0}},
    {"370",
     "b\xc9\xe9\xa4\xab\xec\xfc",
     "b\xc9\xe9\xa4\xab\xec\xfc",
     "b\xc9\xe9\xa4\xab\xec\xfc",
     0,
     0,
     2,
     0,
     0,
     {0},
     {0x10d, 0xc9, 0xba, 0xee, 0xbe, 0x2d, 0x105, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"380", "b\xdf\xfc\xc8\xd1\xa4", "b\xdf\xfc\xc8\xd1\xa4", "b\xd1\xa4", 0, 2, 0, 0, 0, {0}, {0x10d, 0xc9,  0xba,
                                                                                                0x38,  0x10a, 0x75,
                                                                                                0x97,  0x10e, 0x114,
                                                                                                0xe9,  0xb6,  0,
                                                                                                0,     0,     0,
                                                                                                0,     0,     0,
                                                                                                0,     0}},
    {"390", "b\x81`~\x84M", "b\x81`~\x84M", "b\x81`~", 0xc, 2, 0, 0, 0, {0}, {0xb7, 0xaf, 0xb, 0, 0, 0, 0, 0, 0, 0,
                                                                              0,    0,    0,   0, 0, 0, 0, 0, 0, 0}},
    {"400", "b", "bjW", "bjW", 0, 0, 0, 3, 0, {0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"410", "b]p", "b]p", "b]p", 0x4b, 1, 1, 1, 5, {0}, {0x7b, 0x60, 0x98, 0x10f, 0xc3, 0x46, 0xe1, 0, 0, 0,
                                                         0,    0,    0,    0,     0,    0,    0,    0, 0, 0}},
    {"420", "b\xcf\xeb\xde\xad", "b\xcf\xeb\xde\xad", "b\xcf\xeb\xde\xad", 0x4a, 2, 1, 0, 0, {0}, {0xee, 0xbe, 0xa8,
                                                                                                   0xca, 0xc2, 0xf0,
                                                                                                   0x6c, 0x25, 0x102,
                                                                                                   0x1a, 0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0,    0,
                                                                                                   0,    0}},
    {"430",
     "b\xb7\xe5\xa6\xde\xa4",
     "b\xb7\xe5\xa6\xde\xa4",
     "b\xb7\xe5\xa6\xde\xa4",
     0,
     2,
     1,
     0,
     0,
     {0},
     {0xc1, 0x10d, 0xc9, 0xba, 0x73, 0x93, 0x120, 0xd4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"440", "bFi\x93", "bFi\x93", "bFi\x93", 0, 1, 1, 1, 2, {0}, {0x49, 0xd7, 0xbb, 0x4a, 0, 0, 0, 0, 0, 0,
                                                                  0,    0,    0,    0,    0, 0, 0, 0, 0, 0}},
    {"450", "b\xb5\xf3\xde", "b\xb5\xf3\xde", "b\xb5\xf3\xde", 0, 2, 1, 3, 0, {0}, {0x83, 0xdb, 0, 0, 0, 0, 0,
                                                                                    0,    0,    0, 0, 0, 0, 0,
                                                                                    0,    0,    0, 0, 0, 0}},
    {"460", "bDj\x8aZW", "bDj\x8aZW", "bDj\x8a", 0x50, 2, 1, 3, 5, {0}, {0xa6,  0x47,  0xe3, 0x9a, 0x9b, 0x57, 0xb0,
                                                                         0x125, 0x11f, 0,    0,    0,    0,    0,
                                                                         0,     0,     0,    0,    0,    0}},
    {"470", "bJkN\x8a", "bJkN\x8a", "bJkN\x8a", 0x4d, 0, 1, 3, 5, {0}, {0x9a, 0x9b, 0x57, 0xb0, 0x123, 0, 0, 0, 0, 0,
                                                                        0,    0,    0,    0,    0,     0, 0, 0, 0, 0}},
    {"480", "b\xab\xcb\xbf\xde", "b\xab\xcb\xbf\xde", "bf\x93W\x93", 0, 2, 1, 3, 0, {0}, {0xc6, 0xaa, 0xef, 0xaf, 0xce,
                                                                                          0x76, 0x11, 0,    0,    0,
                                                                                          0,    0,    0,    0,    0,
                                                                                          0,    0,    0,    0,    0}},
    {"490", "bf~MZW", "bf~MZW", "bf~MZW", 0, 0, 0, 3, 5, {0}, {0x9a, 0x9b, 0x57, 0xb1, 0x125, 0x127, 0, 0, 0, 0,
                                                               0,    0,    0,    0,    0,     0,     0, 0, 0, 0}},
};

struct RecipeTexts gRecipeTexts[82] = {
    {{{"blank", "blank", "blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Boiled rice", "%Boiled rice#?", "%Rice bowl"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Rice cakes", "%Rice cakes#?", "%Mochi"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Chestnut rice", "%Chestnut rice#?", "%Chestnut rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Bamboo shoot rice", "%Bamboo shoot $%rice#?", "%Bamboo rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Miso soup", "%Miso soup#?", "%Miso soup"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Pork and vegetable soup", "%Pork and $%vegetable soup#?", "%Tonjiru"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried rice", "%Fried rice#?", "%Fried rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Crab fried rice", "%Crab fried rice#?", "%Crab fried rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Shrimp fried rice", "%Shrimp fried $%rice#?", "%Shrimp fry rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chicken rice", "%Chicken rice#?", "%Chicken rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Sweet fried egg", "%Sweet fried egg#?", "%Fried egg"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Omelet", "%Omelet#?", "%Omelette"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Rice in omelet", "%Rice in omelet#?", "%Omelette"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pork cutlet", "%Pork cutlet#?", "%Pork cutlet"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Deep fried pork kebabs", "%Deep fried $%pork kebabs#?", "%Fried skewers"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pork rice bowl", "%Pork rice $%bowl#?", "%Pork cutlet rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Salisbury steak", "%Salisbury steak#?", "%Hamburger"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Japanese Hamburg steak", "%Japanese Hamburg $%steak#?", "%Japanese hamburg"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Minced pork steak", "%Minced pork $%steak#?", "%Minced pork "},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Hamburger stewed in tomato sauce", "%Hamburger stewed $%in tomato sauce#?", "%Hamburger stew"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Hamburger with egg ", "%Hamburger $%with egg #?", "%Hamburg with egg"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pork curry and rice", "%Pork curry $%and rice#?", "%Curry"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Seafood curry ", "%Seafood curry #?", "%Seafood curry"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Beef curry ", "%Beef curry #?", "%Beef curry"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Vegetable curry ", "%Vegetable curry #?", "%Vegetable curry"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Beef stew", "%Beef stew#?", "%Stew"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Grilled gyoza", "%Grilled gyoza#?", "%Gyoza"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Shrimp gyoza", "%Shrimp gyoza#?", "%Shrimp gyoza"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried gyoza", "%Fried gyoza#?", "%Fried gyoza"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pan-fried vegetables", "%Pan-fried $%vegetables#?", "%Fried vegetables"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chinese saut\xe9"
       "ed beef and peppers",
       "%Chinese saut\xe9"
       "ed  $%beef and peppers#?",
       "%Fried steak"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried prawn", "%Fried prawn#?", "%Fried shrimp"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Shrimp tempura ", "%Shrimp tempura #?", "%Shrimp tempura"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried squid", "%Fried squid#?", "%Fried squid"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Squid tempura ", "%Squid tempura #?", "%Squid tempura"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Boiled egg", "%Boiled egg#?", "%Egg"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Chicken kebabs", "%Chicken kebabs#?", "%Grilled chicken"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried chicken", "%Fried chicken#?", "%Fried chicken"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chicken in tomato sauce", "%Chicken in $%tomato sauce#?", "%Tomato sauce"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chicken in cream sauce", "%Chicken in $%cream sauce#?", "%Cream sauce"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chicken and egg rice bowl", "%Chicken and egg $%rice bowl#?", "%Oyakodon"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Seasoned beef with potatoes", "%Seasoned beef $%with potatoes#?", "%Potato meat stew"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pork saut\xe9 ", "%Pork saut\xe9 #?", "%Pork"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Beef steak", "%Beef steak#?", "%Steak"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Japanese steak (grated radish)", "%Japanese steak $%(grated radish)#?", "%Japanese steak"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%blank", "%blank#?", "%blank"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Meatballs", "%Meatballs#?", "%Meatballs"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Stuffed peppers", "%Stuffed peppers#?", "%Meat filling"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Cabbage roll", "%Cabbage roll#?", "%Cabbage roll"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Potato salad", "%Potato salad#?", "%Potato salad"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Croquette", "%Croquette#?", "%Croquette"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Mixed tempura", "%Mixed tempura#?", "%Tempura topping"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Chili sauce shrimp", "%Chili sauce $%shrimp#?", "%Chili shrimp"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Spaghetti Neapolitan", "%Spaghetti $%Neapolitan#?", "%Spaghetti"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Spaghetti Bolognese", "%Spaghetti $%Bolognese#?", "%Meat sauce"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Seafood spaghetti", "%Seafood $%spaghetti#?", "%Seafood pasta"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Shrimp wonton", "%Shrimp wonton#?", "%Wonton"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%blank", "%blank#?", "%blank"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Pan-fried batter cake", "%Pan-fried $%batter cake#?", "%Okonomiyaki"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried octopus dumplings", "%Fried octopus $%dumplings#?", "%Takoyaki"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Instant ramen", "%Instant ramen#?", "%Instant ramen"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Fried fish", "%Fried fish#?", "%Fried fish"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Macaroni gratin", "%Macaroni gratin#?", "%Gratin"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Rice gratin", "%Rice gratin#?", "%Doria"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%blank", "%blank#?", "%blank"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Sandwich", "%Sandwich#?", "%Sandwich"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Pizza", "%Pizza#?", "%Pizza"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Curried pilaf", "%Curried pilaf#?", "%Curried pilaf"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Meat pie", "%Meat pie#?", "%Pie"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Egg sunny side-up", "%Egg sunny $%side-up#?", "%Sunny side-up"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%blank", "%blank#?", "%blank"}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Soba", "%Soba#?", "%Soba "}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Spring roll", "%Spring roll#?", "%Spring roll"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Shumai wonton", "%Shumai wonton#?", "%Shumai"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Udon", "%Udon#?", "%Udon "}, {"%blank", "%blank#?", "%blank"}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
    {{{"%Grilled mackerel", "%Grilled mackerel#?", "%Mackerel"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Sweet tofu sushi", "%Sweet tofu sushi#?", "%Sweet tofu sushi"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Rice balls", "%Rice balls#?", "%Rice balls"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Crab and egg Chinese style", "%Crab and egg $%Chinese style#?", "%Crab and egg"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Hand-rolled sushi", "%Hand-rolled $%sushi#?", "%Temaki"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
    {{{"%Pork rice bowl", "%Pork rice $%bowl#?", "%Pork on rice"},
      {"%blank", "%blank#?", "%blank"},
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0}}},
};

s32 gMixRecipeIds[8] = {1, 0xa, 7, 0x16, 0x36, 0x48, 0x4b, 0};

s32 gMixBaseRecipeIds[51] = {2,    0xb,  0xc,  0xd,  0xe,  0xf,  0x11, 0x12, 0x13, 0x14, 0x15, 0x1a, 0x1b,
                             0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
                             0x2a, 0x2b, 0x2c, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x39, 0x3b, 0x3c,
                             0x3e, 0x3f, 0x40, 0x43, 0x45, 0x46, 0x49, 0x4a, 0x4c, 0x4d, 0x4f, 0};

char *gMixNames[1][100][7] = {{
    {"Rice cakes & rice bowl", "Rice cakes & chicken rice", "Rice cakes & fried rice", "Rice cakes & curry",
     "Rice cakes & spaghetti", "Rice cakes & soba", "Rice cakes & udon"},
    {"Fried egg & rice bowl", "Fried egg& chicken rice", "Egg fried rice", "Fried egg & curry rice",
     "Fried egg & spaghetti", "Fried egg &soba", "Fried egg & udon"},
    {"Omelet rice bowl", "Omelet chicken rice", "Omelet fried rice", "Omelet & curry rice", "Omelet& spaghetti",
     "Omelet over soba", "Omelet over udon"},
    {"Omelet rice bowl", "Omelet chicken rice", "Omelet fried rice", "Omelet  & curry rice", "Omelet& spaghetti",
     "Omelet over soba", "Omelet over udon"},
    {"Pork cutlet rice bowl", "Pork cutlet & chicken rice", "Pork cutlet fried rice", "Pork cutlet & curry",
     "Pork cutlet & spaghetti", "Pork cutlet over soba", "Pork cutlet over udon"},
    {"Fried skewers & rice", "Fried skewers & chicken rice", "Fried skewers fried rice", "Fried skewers & curry rice",
     "Spaghetti &  fried skewers", "Fried skewers over soba", "Fried skewers over udon"},
    {"Hamburger rice bowl", "Hamburger chicken rice", "Hamburger fried rice", "Hamburger & curry rice",
     "Hamburger & spaghetti", "Hamburger over soba", "Hamburger over udon"},
    {"Japanese Hamburg rice bowl", "Japanese Hamburg chicken rice", "Japanese Hamburg fried rice",
     "Japanese Hamburg& curry", "Japanese Hamburg spaghetti", "Japanese Hamburg over soba",
     "Japanese Hamburg over udon"},
    {"Minced pork rice bowl", "Minced pork & chicken rice", "Minced pork fried rice", "Minced pork& curry",
     "Spaghetti &  minced pork", "Minced pork over soba", "Minced pork over udon"},
    {"Hamburger stew rice bowl", "Hamburger stew chicken rice", "Hamburger stew fried rice", "Hamburger stew & curry",
     "Hamburger stew spaghetti", "Hamburger stew over soba", "Hamburger stew over udon"},
    {"Tartare burger rice bowl", "Tartare burger chicken rice", "Tartare burger& fried rice",
     "Tartare burger & curry rice", "Tartare burger spaghetti", "Tartare burger over soba", "Tartare burger over udon"},
    {"Beef stew rice bowl", "Beef stew & chicken rice", "Beef stew fried rice", "Beef stew & curry rice",
     "Spaghetti &  stew", "Beef stew over soba", "Beef stew over udon"},
    {"Dumpling rice bowl", "Dumplings & chicken rice", "Dumplings fried rice", "Dumplings  over curry rice",
     "Spaghetti &  dumplings", "Dumplings over soba", "Dumplings over udon"},
    {"Shrimp dumpling rice bowl", "Shrimp dumplings& chicken rice", "Shrimp dumplings fried rice",
     "Shrimp dumplings & curry rice", "Spaghetti &  shrimp dumplings", "Shrimp dumplings over soba",
     "Shrimp dumplings over udon"},
    {"Fried dumpling rice bowl", "Fried Dumplings& chicken rice", "Fried dumplings fried rice",
     "Fried dumplings & curry rice", "Spaghetti &  fried dumplings", "Fried dumplings over soba",
     "Fried dumplings over udon"},
    {"Fried vegetables rice bowl", "Vegetable & chicken rice", "Vegetable fried rice", "Fried vegetables & curry rice",
     "Spaghetti &  fried vegetebles", "Fried vegetables over soba", "Fried vegetables over udon"},
    {"Fried steak rice bowl", "Fried steak & chicken rice", "Steak fried rice", "Fried steak & curry rice",
     "Spaghetti &  fried steak", "Fried steak over soba", "Fried steak over udon"},
    {"Fried shrimp rice bowl", "Fried shrimp & chicken rice", "Shrimp fried rice", "Fried shrimp & curry rice",
     "Spaghetti &  fried shrimp", "Fried shrimp over soba", "Fried shrimp over udon"},
    {"Shrimp tempura rice bowl", "Shrimp tempura & chicken rice", "Shrimp tempura fried rice",
     "Shrimp tempura & curry rice", "Shrimp tempura & spaghetti", "Shrimp tempura over soba",
     "Shrimp tempura over udon"},
    {"Fried squid rice bowl", "Fried squid & chicken rice", "Fried squid fried rice", "Fried squid & curry rice",
     "Spaghetti &  fried squid", "Fried squid over soba", "Fried squid over udon"},
    {"Squid tempura rice bowl", "Squid tempura & chicken rice", "Squid tempura fried rice",
     "Squid tempura & curry rice", "Squid tempura & spaghetti", "Squid tempura over soba", "Squid tempura over udon"},
    {"Egg rice bowl", "Egg & chicken rice", "Egg fried rice", "Egg & curry rice", "Spaghetti &  eggs", "Egg over soba",
     "Egg over udon"},
    {"Chicken kabob rice bowl", "Chicken kebabs& chicken rice", "Chicken kebabs fried rice", "Chicken kebabs & curry",
     "Chicken kebabs& spaghetti", "Chicken kebabs over soba", "Chicken kebabs over udon"},
    {"Fried chicken rice bowl", "Fried chicken rice", "Fried chicken fried rice", "Fried chicken & curry rice",
     "Spaghetti &  fried chicken", "Fried chicken over soba", "Fried chicken over udon"},
    {"Chicken tomato rice bowl", "Chicken tomatorice", "Chicken tomato fried rice", "Chicken tomato & curry",
     "Chicken tomato spaghetti", "Chicken tomato over soba", "Chicken tomato over udon"},
    {"Creamy chicken rice bowl", "Creamy chicken rice", "Creamy chicken fried rice", "Creamy chicken & curry",
     "Creamy chicken spaghetti", "Creamy chicken over soba", "Creamy chicken over udon"},
    {"Potato meat stew over rice", "Meat Stew chicken rice", "Potato meat stew fried rice",
     "Potato meat stew & curry rice", "Potato meat stew & spaghetti", "Potato meat stew over soba",
     "Potato meat stew over udon"},
    {"Pork rice bowl", "Pork & chicken rice", "Pork fried rice", "Pork & curry rice", "Spaghetti &  pork",
     "Pork over soba", "Pork over udon"},
    {"Steak rice bowl", "Steak & chicken rice", "Steak fried rice", "Steak & curry rice", "Spaghetti &  steak",
     "Steak over soba", "Steak over udon"},
    {"Meatball rice bowl", "Meatballs & chicken rice", "Meatballs fried rice", "Meatballs & curry rice",
     "Spaghetti &  meatballs", "Meatballs over soba", "Meatballs over udon"},
    {"Stuffed peppers over rice", "Stuffed peppers& chicken rice", "Stuffed peppers fried rice",
     "Stuffed peppers & curry rice", "Stuffed peppers & spaghetti", "Stuffed peppers over soba",
     "Stuffed peppers over udon"},
    {"Cabbage rolls over rice", "Cabbage rolls & chicken rice", "Cabbage rolls fried rice",
     "Cabbage rolls & curry rice", "Spaghetti &  cabbage rolls", "Cabbage rolls over soba", "Cabbage rolls over udon"},
    {"Potato salad & rice", "Potato salad & chicken rice", "Potato salad fried rice", "Potato salad & curry rice",
     "Spaghetti &  potato salad", "Potato salad over soba", "Potato salad over udon"},
    {"Croquette over rice", "Croquette over chicken rice", "Croquette fried rice", "Croquette & curry rice",
     "Croquette & spaghetti", "Croquette over soba", "Croquette over udon"},
    {"Mixed tempura over rice", "Mixed tempura chicken rice", "Mixed tempura fried rice", "Mixed tempura & curry rice",
     "Mixed tempura & spaghetti", "Mixed tempura over soba", "Mixed tempura over udon"},
    {"Chili shrimp rice bowl", "Chili shrimp & chicken rice", "Chili shrimp fried rice", "Chili shrimp & curry rice",
     "Chili shrimp spaghetti", "Chili shrimp over soba", "Chili shrimp over udon"},
    {"Wontons over rice", "Wontons & chicken rice", "Wontons fried rice", "Wontons over curry rice",
     "Spaghetti &  wontons", "Wontons over soba", "Wontons over udon"},
    {"Pan-fried cake over rice", "Pan-fried cake & chicken rice", "Pan-fried cake fried rice",
     "Pan-fried cake & curry rice", "Pan-fried cake & spaghetti", "Pan-fried cake over soba",
     "Pan-fried cake over udon"},
    {"Octopus dumplings over rice", "Octopus dumplings & chicken rice", "Octopus Dumplings fried rice",
     "Octopus dumplings & curry rice", "Octopus dumplings & spaghetti", "Octopus dumplings over soba",
     "Ocotopus dumplings over udon"},
    {"Fried fish rice bowl", "Fried fish & chicken rice", "Fish fried rice", "Fried fish & curry rice",
     "Fried fish & spaghetti", "Fried fish over soba", "Fried fish over udon"},
    {"Macaroni rice bowl", "Macaroni chicken rice", "Macaroni fried rice", "Macaroni & curry rice",
     "Macaroni & spaghetti", "Macaroni over soba", "Macaroni over udon"},
    {"Rice gratin rice bowl", "Rice gratin chicken rice", "Rice gratin fried rice", "Rice gratin & curry rice",
     "Rice gratin & spaghetti", "Rice gratin over soba", "Rice gratin over udon"},
    {"Pizza & rice", "Pizza & chicken rice", "Pizza fried rice", "Pizza & curry rice", "Spaghetti &  pizza",
     "Pizza over soba", "Pizza over udon"},
    {"Meat pie & rice", "Meat pie & chicken rice", "Meat pie fried rice", "Meat pie & curry rice",
     "Spaghetti &  meat pie", "Meat pie over soba", "Meat pie over udon"},
    {"Sunny-side up egg & rice", "Egg & chicken rice", "Sunny-side up egg fried rice", "Sunny-side up egg & curry rice",
     "Sunny-side up egg & spaghetti", "Sunny-side up egg over soba", "Sunny-side up egg over udon"},
    {"Spring rolls & rice", "Spring rolls & chicken rice", "Spring rolls fried rice", "Spring rolls & curry rice",
     "Spaghetti &  spring rolls", "Spring rolls over soba", "Spring rolls over udon"},
    {"Shumai wonton rice bowl", "Shumai wontons & chicken rice", "Shumai wontons& fried rice",
     "Shumai wonton & curry rice", "Shumai wontons & spaghetti", "Shumai wontons over soba",
     "Shumai wontons over udon"},
    {"Mackerel rice bowl", "Mackerel & chicken rice", "Mackerel fried rice", "Mackerel & curry rice",
     "Mackerel over spaghetti", "Mackerel over soba", "Mackerel over udon"},
    {"Sweet tofu sushi & rice", "Tofu sushi & chicken rice", "Sweet tofu sushi fried rice",
     "Sweet tofu sushi & curry rice", "Tofu sushi & spaghetti", "Sweet tofu sushi over soba",
     "Sweet tofu sushi over udon"},
    {"Crab and egg rice bowl", "Crab and egg chicken rice", "Crab and egg fried rice", "Crab and egg curry rice",
     "Crab and egg & spaghetti", "Crab and egg over soba", "Crab and egg over udon"},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
}};

struct RecipeChange gRecipeChanges[23] = {
    {0,
     {0},
     "\x7fW\x88"
     "F",
     {{0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "b\x82"
     "a\xb4\xe1kKH\x8b\x1f",
     {{2, 1, {0}, {"Rice cakes", "Rice cake", "Rice cake", "Rice cake", "Rice cake"}},
      {1, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {3,
     {0},
     "bdDKY\x8b\x1f",
     {{3, 2, {0}, {"Chestnut rice", "Chestnut rice", "Chestnut rice", "Chestnut rice", "Chestnut rice"}},
      {4,
       2,
       {0},
       {"Bamboo shoot rice", "Bamboo shoot rice", "Bamboo shoot rice", "Bamboo shoot rice", "Bamboo shoot rice"}},
      {1, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bdDKY\x8b\x1f",
     {{6,
       1,
       {0},
       {"Pork and vegetable soup", "Pork and vegetable soup", "Pork and vegetable soup", "Pork and vegetable soup",
        "Pork and vegetable soup"}},
      {5, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {4,
     {0},
     "bBXdQ\x92x\x93SFY\x8b\x1f",
     {{8, 3, {0}, {"Crab fried rice", "Crab fried rice", "Crab fried rice", "Crab fried rice", "Crab fried rice"}},
      {9,
       3,
       {0},
       {"Shrimp fried rice", "Shrimp fried rice", "Shrimp fried rice", "Shrimp fried rice", "Shrimp fried rice"}},
      {0xa, 3, {0}, {"Chicken rice", "Chicken rice", "Chicken rice", "Chicken rice", "Chicken rice"}},
      {7, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}}}},
    {2,
     {0},
     "b\xb4\xcf\xf3\x92"
     "dDK\x1f",
     {{0xd, 2, {0}, {"Rice in omelet", "Rice in omelet", "Rice in omelet", "Rice in omelet", "Rice in omelet"}},
      {0xc, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "b\xcb\xaf\x92M\x8b\x1f",
     {{0xf,
       1,
       {0},
       {"Deep fried pork kebabs", "Deep fried pork skewers", "Deep fried pork skewers", "Deep fried pork skewers",
        "Deep fried pork skewers"}},
      {0xe, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "b\xcb\xaf\x92M\x8b\x1f",
     {{0x10,
       4,
       {0},
       {"Pork rice bowl", "Pork cutlet on rice", "Pork cutlet on rice", "Pork cutlet on rice", "Pork cutlet on rice"}},
      {0xe, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bdDKY\x8b\x1f",
     {{0x12,
       5,
       {0},
       {"Japanese Hamburg steak", "Japanese hamburg (grated radish)", "Japanese hamburg (grated radish)",
        "Japanese hamburg (grated radish)", "Japanese hamburg (grated radish)"}},
      {0x11, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {4,
     {0},
     "biFY\x8b\x1f",
     {{0x13,
       8,
       {0},
       {"Minced pork steak", "Minced pork steak", "Minced pork steak", "Minced pork steak", "Minced pork steak"}},
      {0x14,
       8,
       {0},
       {"Hamburger stewed in tomato sauce", "Hamburger stewed in tomato sauce", "Hamburger stewed in tomato sauce",
        "Hamburger stewed in tomato sauce", "Hamburger stewed in tomato sauce"}},
      {0x15,
       8,
       {0},
       {"Hamburger with egg ", "American hamburger ", "American hamburger ", "American hamburger ",
        "American hamburger "}},
      {0x11, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}}}},
    {2,
     {0},
     "bF\x7fnUakKH\x8b\x1f",
     {{0x17, 1, {0}, {"Seafood curry ", "Seafood curry ", "Seafood curry ", "Seafood curry ", "Seafood curry "}},
      {0x16, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {3,
     {0},
     "biFY\x8b\x1f",
     {{0x18, 1, {0}, {"Beef curry ", "Beef curry ", "Beef curry ", "Beef curry ", "Beef curry "}},
      {0x19,
       1,
       {0},
       {"Vegetable curry ", "Vegetable curry ", "Vegetable curry ", "Vegetable curry ", "Vegetable curry "}},
      {0x16, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bBXdQ\x92x\x93SFY\x8b\x1f",
     {{0x1a, 5, {0}, {"Beef stew", "Beef stew", "Beef stew", "Beef stew", "Beef stew"}},
      {0x16, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bP\x92KH\x8b\x1f",
     {{0x1c, 1, {0}, {"Shrimp gyoza", "Shrimp dumplings", "Shrimp dumplings", "Shrimp dumplings", "Shrimp dumplings"}},
      {0x1b, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bBR\x8b\x1f",
     {{0x1d, 5, {0}, {"Fried gyoza", "Fried dumplings", "Fried dumplings", "Fried dumplings", "Fried dumplings"}},
      {0x1b, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bP\x92KH\x8b\x1f",
     {{0x1f,
       1,
       {0},
       {"Chinese saut\xe9"
        "ed beef and peppers",
        "Chinese sauteed pork and peppers", "Chinese sauteed pork and peppers", "Chinese sauteed pork and peppers",
        "Chinese sauteed pork and peppers"}},
      {0x1e, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bS\x8d\x82kKH\x8b\x1f",
     {{0x21, 1, {0}, {"Shrimp tempura ", "Shrimp tempura ", "Shrimp tempura ", "Shrimp tempura ", "Shrimp tempura "}},
      {0x20, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bM\x8aK_\x92KH\x8b\x1f",
     {{0x23, 1, {0}, {"Squid tempura ", "Squid tempura ", "Squid tempura ", "Squid tempura ", "Squid tempura "}},
      {0x22, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "b\xbd\xfc\xb9\x92x\x93SF\x1f",
     {{0x28,
       2,
       {0},
       {"Chicken in cream sauce", "Chicken in cream sauce", "Chicken in cream sauce", "Chicken in cream sauce",
        "Chicken in cream sauce"}},
      {0x27, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "b\xbd\xfc\xb9\x92"
     "dO\x8b\x1f",
     {{0x2d,
       3,
       {0},
       {"Japanese steak (grated radish)", "Japanese steak (grated radish)", "Japanese steak (grated radish)",
        "Japanese steak (grated radish)", "Japanese steak (grated radish)"}},
      {0x2c, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "brM\xcb\xaf\x92"
     "D\x8c\x8b\x1f",
     {{0x33, 4, {0}, {"Croquette", "Croquette", "Croquette", "Croquette", "Croquette"}},
      {0x32, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {3,
     {0},
     "b\xbd\xfc\xb9\x92KH\x8b\x1f",
     {{0x37,
       2,
       {0},
       {"Spaghetti Bolognese", "Spaghetti Bolognaise", "Spaghetti Bolognaise", "Spaghetti Bolognaise",
        "Spaghetti Bolognaise"}},
      {0x38,
       2,
       {0},
       {"Seafood spaghetti", "Seafood spaghetti", "Seafood spaghetti", "Seafood spaghetti", "Seafood spaghetti"}},
      {0x36, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
    {2,
     {0},
     "bTo\x93\x92"
     "D\x8c\x8b\x1f",
     {{0x40, 3, {0}, {"Rice gratin", "Doria", "Doria", "Doria", "Doria"}},
      {0x3f, 0, {0}, {"No change", "No change", "No change", "No change", "No change"}},
      {0, 0, {0}, {0, 0, 0, 0, 0}},
      {0, 0, {0}, {0, 0, 0, 0, 0}}}},
};

s32 gMixSkippedGameKinds[3] = {GAME_KIND_DRAW_SAUCE, GAME_KIND_ARRANGE_PLATE, -1};

struct SingleStep gSingleSteps[29] = {
    {0, 1, 5,
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xa, 3,
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0x39, 3,
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0x83, 3,
     "\x82\xb3\x82\xe4\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xb7\x82\xe8\x82\xa8\x82\xeb\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0x8c, 0xf,
     "\x82\xc4\x82\xc6\x82\xc4\x82\xcc\x82\xa0\x82\xa2\x82\xbe\x82\xc5$"
     "\x82\xc8\x82\xb0\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4\x82\xa9\x82\xbd\x82\xbf\x82\xf0$"
     "\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9$"
     "\x82\xc7\x82\xea\x82\xbe\x82\xaf\x82\xc2\x82\xad\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {1, 0xaf, 4,
     "\x83{\x81[\x83\x8b\x82\xc9\x82\xd4\x82\xc2\x82\xaf\x82\xc4\x83^\x83}\x83S\x82\xf0$"
     "\x82\xed\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xed\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0xba, 5,
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0xd1, 8,
     "\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83L\x83\x83\x83x\x83"
     "c\x82\xc5\x82\xdc\x82\xb1\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xdc\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {1, 0xd2, 3,
     "\x83s\x81[\x83\x89\x81[\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0xd9, 3,
     "\x82\xa8\x82\xc4\x82\xd9\x82\xf1\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4\x82\xa8\x82\xc8\x82\xb6$"
     "\x82\xe6\x82\xa4\x82\xc9\x82\xb3\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xc2\x82\xad\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {1, 0xda, 0x28,
     "\x83"
     "E\x83`\x83\x8f\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83\x84\x83L\x83g\x83\x8a\x82\xf0\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xe2\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0xde, 5,
     "\x83"
     "A\x83N\x82\xaa\x82\xc5\x82\xc4\x82\xab\x82\xbd\x82\xe7\x83}\x83\x8b\x82\xc5$"
     "\x82\xa9\x82\xb1\x82\xf1\x82\xc5\x82\xc6\x82\xe8\x82\xcc\x82\xbc\x82\xb1\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0xdf, 4,
     "\x83^\x83}\x83S\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83J\x83\x89\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x83J\x83\x89\x82\xf0\x82\xde\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0xe4, 3,
     "\x83j\x83N\x82\xf0\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$"
     "\x82\xa8\x82\xe0\x82\xb3\x82\xf0\x82\xa0\x82\xed\x82\xb9\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xe6, 5,
     "\x82\xc4\x82\xaa\x82\xa0\x82\xc2\x82\xad\x82\xc8\x82\xe9\x82\xdc\x82\xa6\x82\xc9$\x83W\x83\x83\x83K\x83"
     "C\x83\x82\x82\xcc\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xec, 3,
     "\x82\xa8\x82\xcb\x82\xaa\x82\xa2\x82\xb3\x82\xea\x82\xbd\x82\xa9\x82\xb8\x82\xd4\x82\xf1$"
     "\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xdc\x82\xbf\x82\xaa\x82\xa6\x82\xc8\x82\xa2\x82\xc5\x82\xe2\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {1, 0xee, 0xa,
     "\x83J\x83\x89\x82\xf0\x82\xd0\x82\xc1\x82\xcf\x82\xc1\x82\xc4$\x83G\x83r\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xde\x82\xaf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0xf2, 3,
     "\x82\xab\x82\xe9\x82\xce\x82\xb5\x82\xe5\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4$"
     "\x83j\x83N\x82\xcc\x83X\x83W\x82\xf0\x82\xab\x82\xeb\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xf3, 5,
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x83j\x83N\x82\xf0\x82\xbd\x82\xbd\x82\xb1\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0x103, 0x14,
     "\x82\xad\x82\xe9\x82\xad\x82\xe9\x82\xdc\x82\xe9\x82\xdf\x82\xc4$\x82\xc9\x82\xad\x83_"
     "\x83\x93\x83S\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xc2\x82\xad\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0x122, 5,
     "\x83"
     "e\x83\x93\x83|\x82\xe6\x82\xad\x82\xa8\x83\x82\x83`\x82\xf0\x82\xc2\x82\xb1\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0x123, 3,
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xcc\x82\xc6\x82\xa8\x82\xe8\x82\xc9$"
     "\x83I\x83j\x83M\x83\x8a\x82\xf0\x82\xc9\x82\xac\x82\xeb\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9$"
     "\x82\xc7\x82\xea\x82\xbe\x82\xaf\x82\xc2\x82\xad\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0x125, 5,
     "\x83}\x83"
     "C\x83N\x82\xf0\x82\xd3\x82\xa2\x82\xc4\x83"
     "E\x83`\x83\x8f\x82\xf0$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x83X\x83\x81\x83V\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xad, 3,
     "\x82\xcd\x82\xc1\x82\xcf\x82\xf0\x82\xd0\x82\xc1\x82\xcf\x82\xc1\x82\xc4$"
     "\x82\xbf\x82\xac\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {0, 0xe7, 5,
     "\x83L\x83~\x82\xf0\x82\xa8\x82\xc6\x82\xb3\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$\x83V\x83\x8d\x83~"
     "\x82\xf0\x82\xb1\x82\xda\x82\xbb\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {1, 0xe8, 0xa,
     "\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83M\x83\x87\x83"
     "E\x83U\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I$"
     "\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9\x82\xc7\x82\xea\x82\xbe\x82\xaf$"
     "\x82\xc2\x82\xc2\x82\xdf\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {1, 0xf9, 0xc,
     "\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I$\x82\xb6\x82\xa9\x82\xf1\x82\xc8\x82\xa2\x82\xc9$"
     "\x82\xc7\x82\xea\x82\xbe\x82\xaf\x82\xc2\x82\xad\x82\xea\x82\xe9\x82\xa9\x82\xc8\x81H"},
    {0, 0x63, 5,
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I$"
     "\x82\xb3\x82\xab\x82\xc9\x82\xb7\x82\xb7\x82\xde\x82\xc6\x82\xc7\x82\xf1\x82\xc7\x82\xf1$"
     "\x82\xde\x82\xb8\x82\xa9\x82\xb5\x82\xad\x82\xc8\x82\xe9\x82\xe6\x81I"},
    {-1, 0, 0, 0},
};

struct StepInfo gStepInfos[297] = {
    {0, 0, 0, 0, {0}, 0, 0},
    {1,
     0,
     CutInit,
     0,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x83R\x83\x93\x83j\x83\x83\x83N\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {2,
     0,
     CutInit,
     1,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xd4\x82\xbd\x83j\x83N\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {3,
     0,
     CutInit,
     2,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xac\x82\xe3\x82\xa4\x83j\x83N\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {4,
     0,
     CutInit,
     3,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xc6\x82\xe8\x83j\x83N\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {5,
     0,
     CutInit,
     4,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x83^\x83}\x83S\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {6,
     0,
     CutInit,
     5,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x83g\x83}\x83g\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {7,
     0,
     CutInit,
     6,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xac\x82\xe3\x82\xa4\x83j\x83N\x82\xf0$"
     "\x82\xd9\x82\xbb\x82\xac\x82\xe8\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {8,
     0,
     CutInit,
     7,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x83T\x83\x89\x83~\x82\xf0$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {9,
     0,
     CutInit,
     8,
     {0},
     "b\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xd4\x82\xbd\x83j\x83N\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xac\x82\xe8\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa,
     1,
     PanFryInit,
     0,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb,
     1,
     PanFryInit,
     1,
     {0},
     "b\x82\xdf\x82\xbe\x82\xdc\x82\xe2\x82\xab\x82\xf0\x82\xe2\x82\xb1\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc,
     1,
     PanFryInit,
     2,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd,
     1,
     PanFryInit,
     4,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe,
     1,
     PanFryInit,
     5,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf,
     1,
     PanFryInit,
     6,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10,
     1,
     PanFryInit,
     7,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11,
     1,
     PanFryInit,
     8,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x12,
     1,
     PanFryInit,
     0xa,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x13,
     1,
     PanFryInit,
     0xb,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x14,
     2,
     DeepFryInit,
     0,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x15,
     2,
     DeepFryInit,
     1,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x16,
     2,
     DeepFryInit,
     2,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x17,
     2,
     DeepFryInit,
     3,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x18,
     2,
     DeepFryInit,
     4,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x19,
     2,
     DeepFryInit,
     5,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1a,
     2,
     DeepFryInit,
     6,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1b,
     2,
     DeepFryInit,
     7,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1c,
     2,
     DeepFryInit,
     8,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1d,
     2,
     DeepFryInit,
     9,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1e,
     2,
     DeepFryInit,
     0xa,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x1f,
     2,
     DeepFryInit,
     0xb,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x20,
     2,
     DeepFryInit,
     0xc,
     {0},
     "b\x82\xa0\x82\xb0\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xc8\x82\xd7\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xc4$"
     "\x82\xa4\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xc4\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xa2\x82\xeb\x82\xaa\x82\xa9\x82\xed\x82\xe9\x82\xdc\x82\xc5\x82\xdc\x82\xc1\x82\xc4$"
     "\x82\xa8\x82\xb3\x82\xe7\x82\xc9\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x21,
     3,
     SauteInit,
     0,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x22,
     3,
     SauteInit,
     1,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x23,
     3,
     SauteInit,
     2,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x24,
     3,
     SauteInit,
     3,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x25,
     3,
     SauteInit,
     4,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x26,
     3,
     SauteInit,
     5,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x27,
     3,
     SauteInit,
     6,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x28,
     3,
     SauteInit,
     7,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x29,
     3,
     SauteInit,
     8,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2a,
     3,
     SauteInit,
     9,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2b,
     3,
     SauteInit,
     0xa,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2c,
     3,
     SauteInit,
     0xb,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2d,
     3,
     SauteInit,
     0xc,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2e,
     3,
     SauteInit,
     0xf,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x2f,
     3,
     SauteInit,
     0x10,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x30,
     3,
     SauteInit,
     0x11,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x31,
     3,
     SauteInit,
     0x13,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x32,
     3,
     SauteInit,
     0x14,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x33,
     3,
     SauteInit,
     0x17,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x34,
     3,
     SauteInit,
     0x18,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x35,
     3,
     SauteInit,
     0x19,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x36,
     3,
     SauteInit,
     0x1a,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x37,
     3,
     SauteInit,
     0x1b,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xbd\x82\xe7$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x38,
     3,
     SauteInit,
     0x1c,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xae\x82\xf0\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xd0\x82\xab\x83j\x83N\x82\xc6$\x83^\x83}"
     "\x83l\x83M\x82\xf0\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x39,
     4,
     StewInit,
     0,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x83g\x83\x93\x82\xb6\x82\xe9\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3a,
     4,
     StewInit,
     1,
     {0},
     "b\x83_\x83V\x82\xf0\x82\xc6\x82\xeb\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83_"
     "\x83V\x82\xf0\x82\xc6\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3b,
     4,
     StewInit,
     2,
     {0},
     "b\x83^\x83}\x83S\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3c,
     4,
     StewInit,
     4,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3d,
     4,
     StewInit,
     5,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xdd\x82\xbb\x82\xb5\x82\xe9\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3e,
     4,
     StewInit,
     7,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x3f,
     4,
     StewInit,
     8,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x40,
     4,
     StewInit,
     9,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x41,
     4,
     StewInit,
     0xa,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x42,
     4,
     StewInit,
     0xb,
     {0},
     "b\x83L\x83\x83\x83x\x83"
     "c\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x43,
     4,
     StewInit,
     0xc,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x44,
     4,
     StewInit,
     0xd,
     {0},
     "b\x82\xe4\x82\xc5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x45,
     4,
     StewInit,
     0xe,
     {0},
     "b\x83p\x83X\x83^\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x46,
     4,
     StewInit,
     0x12,
     {0},
     "b\x82\xbb\x82\xce\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x47,
     4,
     StewInit,
     0x14,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x48,
     4,
     StewInit,
     0x15,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83~\x81["
     "\x83g\x83\\\x81[\x83X\x82\xf0$\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x49,
     4,
     StewInit,
     0x16,
     {0},
     "b\x83_\x83V\x82\xf0\x82\xc6\x82\xeb\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83_"
     "\x83V\x82\xf0\x82\xc6\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4a,
     4,
     StewInit,
     0x17,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4b,
     4,
     StewInit,
     0x18,
     {0},
     "b\x82\xa4\x82\xc7\x82\xf1\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4c,
     4,
     StewInit,
     0x19,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x83z\x83\x8f\x83"
     "C\x83g\x83\\\x81[\x83X\x82\xf0$\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4d,
     4,
     StewInit,
     0x1a,
     {0},
     "b\x83}\x83J\x83\x8d\x83j\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$\x83}"
     "\x83J\x83\x8d\x83j\x82\xf0\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4e,
     4,
     StewInit,
     0x1b,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xed\x82\xd3\x82\xa4\x83\\\x81[\x83X\x82\xf0$\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x4f,
     4,
     StewInit,
     0x1c,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x50,
     4,
     StewInit,
     0x1d,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x51,
     4,
     StewInit,
     0x1e,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x52,
     4,
     StewInit,
     0x1f,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x53,
     4,
     StewInit,
     0x20,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x54,
     4,
     StewInit,
     0x21,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xb1\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x55,
     4,
     StewInit,
     0x22,
     {0},
     "b\x82\xc9\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xc9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x56,
     4,
     StewInit,
     0x23,
     {0},
     "b\x83W\x83\x83\x83K\x83"
     "C\x83\x82\x82\xf0\x82\xe4\x82\xc5\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xe4\x82\xc5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x57,
     5,
     WashRiceInit,
     0,
     {0},
     "b\x83R\x83\x81\x82\xf0\x82\xc6\x82\xb2\x82\xa4\x81I",
     "\x83W\x83\x83\x81[\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x83R\x83\x81\x82\xf0$\x82\xc6\x82\xac\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x58,
     5,
     WashRiceInit,
     1,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83^\x83"
     "b\x83`\x83y\x83\x93\x82\xc5\x82\xdc\x82\xed\x82\xb5\x82\xc4$"
     "\x82\xcd\x82\xe8\x82\xaa\x82\xdc\x82\xf1\x82\xc8\x82\xa9\x82\xc9$"
     "\x82\xa8\x82\xb3\x82\xdc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x59,
     5,
     WashRiceInit,
     3,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x83N\x83\x8a\x81[\x83\x80\x83\\\x81[\x83X\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5a,
     5,
     WashRiceInit,
     4,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83^\x83"
     "b\x83`\x83y\x83\x93\x82\xc5\x82\xdc\x82\xed\x82\xb5\x82\xc4$"
     "\x82\xcd\x82\xe8\x82\xaa\x82\xdc\x82\xf1\x82\xc8\x82\xa9\x82\xc9$"
     "\x82\xa8\x82\xb3\x82\xdc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5b,
     5,
     WashRiceInit,
     5,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5c,
     5,
     WashRiceInit,
     6,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x83^\x83\x8c\x82\xf0$\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5d,
     5,
     WashRiceInit,
     7,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x83^\x83}\x83S\x82\xc6\x83S\x83n\x83\x93\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5e,
     5,
     WashRiceInit,
     8,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x5f,
     5,
     WashRiceInit,
     9,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xbd\x82\xcb\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x60,
     5,
     WashRiceInit,
     0xa,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xbb\x82\xce\x82\xb1\x82\xf0$"
     "\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x61,
     5,
     WashRiceInit,
     0xb,
     {0},
     "b\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xf0\x82\xdc\x82\xba\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5$\x83\x81\x81[\x83^\x81["
     "\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xc6$\x83o\x83^\x81["
     "\x82\xf0\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x62,
     5,
     WashRiceInit,
     0xc,
     {0},
     "b\x82\xdc\x82\xba\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xdd\x82\xf0\x82\xdc\x82\xed\x82\xb5\x82\xc4$\x83\x81\x81[\x83^"
     "\x81[\x82\xaa\x83~\x83h\x83\x8a\x82\xcc\x82\xd4\x82\xd4\x82\xf1\x82\xf0$"
     "\x82\xb3\x82\xb7\x82\xe6\x82\xa4\x82\xc9\x82\xac\x82\xe3\x82\xa4\x83j\x83N\x82\xc6$\x83^"
     "\x83\x8c\x82\xf0\x82\xdc\x82\xba\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x63,
     6,
     AddIngredientsInit,
     0,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x64,
     6,
     AddIngredientsInit,
     3,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x65,
     6,
     AddIngredientsInit,
     4,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x66,
     6,
     AddIngredientsInit,
     6,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x67,
     6,
     AddIngredientsInit,
     8,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x68,
     6,
     AddIngredientsInit,
     9,
     {0},
     "b\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0$\x83{\x81[\x83\x8b\x82\xc9\x82\xa2\x82\xea\x82\xc4$"
     "\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x69,
     6,
     AddIngredientsInit,
     0xa,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6a,
     6,
     AddIngredientsInit,
     0xb,
     {0},
     "b\x83^\x83\x8c\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0$\x83{\x81[\x83\x8b\x82\xc9\x82\xa2\x82\xea\x82\xc4$\x83^"
     "\x83\x8c\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6b,
     6,
     AddIngredientsInit,
     0xc,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6c,
     6,
     AddIngredientsInit,
     0xd,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6d,
     6,
     AddIngredientsInit,
     0x14,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6e,
     6,
     AddIngredientsInit,
     0x17,
     {0},
     "b\x83_\x83V\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0$\x83{\x81[\x83\x8b\x82\xc9\x82\xa2\x82\xea\x82\xc4$\x83_"
     "\x83V\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x6f,
     6,
     AddIngredientsInit,
     0x1a,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x70,
     6,
     AddIngredientsInit,
     0x1c,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x71,
     6,
     AddIngredientsInit,
     0x1d,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x72,
     6,
     AddIngredientsInit,
     0x1e,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x73,
     6,
     AddIngredientsInit,
     0x1f,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x74,
     6,
     AddIngredientsInit,
     0x20,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x75,
     6,
     AddIngredientsInit,
     0x21,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x76,
     6,
     AddIngredientsInit,
     0x22,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x77,
     6,
     AddIngredientsInit,
     0x23,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x78,
     6,
     AddIngredientsInit,
     0x24,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x79,
     6,
     AddIngredientsInit,
     0x25,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7a,
     6,
     AddIngredientsInit,
     0x27,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7b,
     6,
     AddIngredientsInit,
     0x28,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7c,
     6,
     AddIngredientsInit,
     0x29,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7d,
     6,
     AddIngredientsInit,
     0x2a,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7e,
     6,
     AddIngredientsInit,
     0x2c,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x7f,
     6,
     AddIngredientsInit,
     0x2d,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x80,
     6,
     AddIngredientsInit,
     0x2e,
     {0},
     "b\x83^\x83\x8c\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0$\x83{\x81[\x83\x8b\x82\xc9\x82\xa2\x82\xea\x82\xc4$\x83^"
     "\x83\x8c\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x81,
     6,
     AddIngredientsInit,
     0x2f,
     {0},
     "b\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xa4\x82\xa6\x82\xaa\x82\xdf\x82\xf1\x82\xc9\x82\xc5\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xc6$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe0\x82\xcc\x82\xf0\x83{\x81[\x83\x8b\x82\xc9$"
     "\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x82,
     7,
     MashPotatoInit,
     0,
     {0},
     "b\x83W\x83\x83\x83K\x83"
     "C\x83\x82\x82\xf0\x82\xc2\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x83W\x83\x83\x83K\x83"
     "C\x83\x82\x82\xcc\x82\xa9\x82\xaf\x82\xe7\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xb7\x82\xd7\x82\xc4$\x82\xc2\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x83,
     8,
     GrateInit,
     1,
     {0},
     "b\x82\xb7\x82\xe8\x82\xa8\x82\xeb\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83_\x83"
     "C\x83R\x83\x93\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xb7\x82\xe8\x82\xa8\x82\xeb\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xb7\x82\xe8\x82\xc9\x82\xad\x82\xad\x82\xc8\x82\xc1\x82\xbd\x82\xe7$"
     "\x83n\x83R\x82\xf0\x82\xbd\x82\xbd\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x84,
     8,
     GrateInit,
     2,
     {0},
     "b\x82\xb7\x82\xe8\x82\xa8\x82\xeb\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83V\x83\x87\x83"
     "E\x83K\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xb7\x82\xe8\x82\xa8\x82\xeb\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xb7\x82\xe8\x82\xc9\x82\xad\x82\xad\x82\xc8\x82\xc1\x82\xbd\x82\xe7$"
     "\x83n\x83R\x82\xf0\x82\xbd\x82\xbd\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x85,
     9,
     CoatInit,
     1,
     {0},
     "b\x82\xdc\x82\xd4\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xbd\x82\xad\x82\xe8\x82\xb1\x82\xc9\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x86,
     9,
     CoatInit,
     2,
     {0},
     "b\x82\xdc\x82\xd4\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xc9\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x87,
     9,
     CoatInit,
     3,
     {0},
     "b\x82\xdc\x82\xd4\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xc9\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x88,
     9,
     CoatInit,
     5,
     {0},
     "b\x82\xdc\x82\xd4\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xc9\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x89,
     9,
     CoatInit,
     6,
     {0},
     "b\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8a,
     9,
     CoatInit,
     7,
     {0},
     "b\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xeb\x82\xe0\x82\xf0\x82\xc2\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8b,
     9,
     CoatInit,
     8,
     {0},
     "b\x82\xdc\x82\xd4\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xc4$"
     "\x82\xb1\x82\xde\x82\xac\x82\xb1\x82\xc9\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8c,
     0xa,
     MakeShapeInit,
     0,
     {0},
     "b\x82\xa9\x82\xbd\x82\xbf\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0$"
     "\x82\xc4\x82\xc6\x82\xc4\x82\xcc\x82\xa0\x82\xa2\x82\xbe\x82\xc5$"
     "\x82\xc8\x82\xb0\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xbd\x82\xbf\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8d,
     0xa,
     MakeShapeInit,
     1,
     {0},
     "b\x82\xa9\x82\xbd\x82\xbf\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0$"
     "\x82\xc4\x82\xc6\x82\xc4\x82\xcc\x82\xa0\x82\xa2\x82\xbe\x82\xc5$"
     "\x82\xc8\x82\xb0\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xbd\x82\xbf\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8e,
     0xb,
     DrawSauceInit,
     0,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa9\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83P\x83`\x83\x83\x83"
     "b\x83v\x82\xc5\x82\xa6\x82\xf0\x82\xa9\x82\xa2\x82\xc4$\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$"
     "\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x8f,
     0xb,
     DrawSauceInit,
     1,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa9\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83y\x83\x93\x82\xc5\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa6\x82\xf0\x82\xa9\x82\xa2\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xa9\x82\xf1\x82\xb9\x82\xa2\x82\xb3\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x90,
     0xb,
     DrawSauceInit,
     2,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa9\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83\\\x81[\x83X\x82\xc5\x82\xa6\x82\xf0\x82\xa9\x82\xa2\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x91,
     0xb,
     DrawSauceInit,
     3,
     {0},
     "b\x83s\x83U\x83\\\x81[\x83X\x82\xf0\x82\xca\x82\xeb\x82\xa4\x81I",
     "\x83s\x83U\x83\\\x81[\x83X\x82\xf0\x82\xca\x82\xc1\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x92,
     0xc,
     KneadInit,
     0,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x93,
     0xc,
     KneadInit,
     1,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x94,
     0xc,
     KneadInit,
     2,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x95,
     0xc,
     KneadInit,
     3,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x96,
     0xc,
     KneadInit,
     4,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x97,
     0xc,
     KneadInit,
     5,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x98,
     0xc,
     KneadInit,
     6,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x99,
     0xc,
     KneadInit,
     7,
     {0},
     "b\x82\xb1\x82\xcb\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xdc\x82\xc5\x82\xb1\x82\xcb\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9a,
     0xd,
     MeasureRiceInit,
     0,
     {0},
     "b\x82\xcd\x82\xa9\x82\xc1\x82\xc4\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x83X\x83"
     "C\x83"
     "b\x83`\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83J\x83"
     "b\x83v\x82\xc9\x83R\x83\x81\x82\xf0\x82\xa2\x82\xea$\x83W\x83\x83\x81["
     "\x82\xcc\x82\xb9\x82\xf1\x82\xdc\x82\xc5\x83R\x83\x81\x82\xf0$\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9b,
     0xd,
     MeasureRiceInit,
     1,
     {0},
     "b\x82\xcd\x82\xa9\x82\xc1\x82\xc4\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xb6\x82\xe1\x82\xae\x82\xbf\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83J\x83"
     "b\x83v\x82\xc9\x82\xdd\x82\xb8\x82\xf0\x82\xa2\x82\xea$"
     "\x83i\x83x\x82\xcc\x82\xb9\x82\xf1\x82\xdc\x82\xc5\x82\xdd\x82\xb8\x82\xf0$"
     "\x82\xad\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9c,
     0xd,
     MeasureRiceInit,
     2,
     {0},
     "b\x82\xcd\x82\xa9\x82\xc1\x82\xc4\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xb6\x82\xe1\x82\xae\x82\xbf\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83J\x83"
     "b\x83v\x82\xc9\x82\xdd\x82\xb8\x82\xf0\x82\xa2\x82\xea$"
     "\x83i\x83x\x82\xcc\x82\xb9\x82\xf1\x82\xdc\x82\xc5\x82\xdd\x82\xb8\x82\xf0$"
     "\x82\xad\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9d,
     0xd,
     MeasureRiceInit,
     3,
     {0},
     "b\x82\xcd\x82\xa9\x82\xc1\x82\xc4\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xb6\x82\xe1\x82\xae\x82\xbf\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83J\x83"
     "b\x83v\x82\xc9\x82\xdd\x82\xb8\x82\xf0\x82\xa2\x82\xea$"
     "\x83i\x83x\x82\xcc\x82\xb9\x82\xf1\x82\xdc\x82\xc5\x82\xdd\x82\xb8\x82\xf0$"
     "\x82\xad\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9e,
     0xe,
     SliceUpInit,
     0,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x9f,
     0xe,
     SliceUpInit,
     1,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa0,
     0xe,
     SliceUpInit,
     2,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa1,
     0xe,
     SliceUpInit,
     3,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa2,
     0xe,
     SliceUpInit,
     4,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa3,
     0xe,
     SliceUpInit,
     5,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa4,
     0xe,
     SliceUpInit,
     6,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa5,
     0xe,
     SliceUpInit,
     7,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa6,
     0xe,
     SliceUpInit,
     0xa,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa7,
     0xe,
     SliceUpInit,
     0xb,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa8,
     0xe,
     SliceUpInit,
     0xc,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xa9,
     0xe,
     SliceUpInit,
     0xd,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xaa,
     0xe,
     SliceUpInit,
     0xe,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xab,
     0xe,
     SliceUpInit,
     0xf,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xac,
     0xe,
     SliceUpInit,
     0x10,
     {0},
     "b\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "A\x83"
     "C\x83R\x83\x93\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb6\x82\xe3\x82\xf1\x82\xd1\x82\xaa\x82\xc5\x82\xab\x82\xbd\x82\xe7$"
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xed\x82\xaf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xad,
     0xf,
     TearLeafInit,
     0,
     {0},
     "b\x83L\x83\x83\x83x\x83"
     "c\x82\xf0\x82\xbf\x82\xac\x82\xeb\x82\xa4\x81I",
     "\x82\xcd\x82\xc1\x82\xcf\x82\xf0\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xcc\x82\xd9\x82\xa4\x82\xc9$"
     "\x82\xd0\x82\xc1\x82\xcf\x82\xc1\x82\xc4\x82\xbf\x82\xac\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xd0\x82\xc1\x82\xcf\x82\xe8\x82\xb7\x82\xac\x82\xe9\x82\xc6$"
     "\x82\xe2\x82\xd4\x82\xea\x82\xc4\x82\xb5\x82\xdc\x82\xa4\x82\xcc\x82\xc5\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xae,
     0xf,
     TearLeafInit,
     1,
     {0},
     "b\x83\x8c\x83^\x83X\x82\xf0\x82\xbf\x82\xac\x82\xeb\x82\xa4\x81I",
     "\x82\xcd\x82\xc1\x82\xcf\x82\xf0\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xcc\x82\xd9\x82\xa4\x82\xc9$"
     "\x82\xd0\x82\xc1\x82\xcf\x82\xc1\x82\xc4\x82\xbf\x82\xac\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xd0\x82\xc1\x82\xcf\x82\xe8\x82\xb7\x82\xac\x82\xe9\x82\xc6$"
     "\x82\xe2\x82\xd4\x82\xea\x82\xc4\x82\xb5\x82\xdc\x82\xa4\x82\xcc\x82\xc5\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xaf,
     0x10,
     BreakEggInit,
     0,
     {0},
     "b\x83^\x83}\x83S\x82\xf0\x82\xed\x82\xeb\x82\xa4\x81I",
     "\x83^\x83}\x83S\x82\xf0\x83{\x81[\x83\x8b\x82\xc9\x82\xd4\x82\xc2\x82\xaf\x82\xc4$"
     "\x82\xed\x82\xea\x82\xbd\x82\xe7\x82\xb7\x82\xce\x82\xe2\x82\xad\x82\xc8\x82\xa9\x82\xdd\x82\xf0$\x83{\x81["
     "\x83\x8b\x82\xc9\x82\xa8\x82\xc6\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xbf\x82\xa9\x82\xe7\x82\xa9\x82\xb0\x82\xf1\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xb0,
     0x11,
     RiceTimerInit,
     0,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83S\x83n\x83\x93\x82\xcc\x82\xbd\x82\xab\x82\xa0\x82\xaa\x82\xe8\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb1,
     0x11,
     RiceTimerInit,
     1,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83S\x83n\x83\x93\x82\xcc\x82\xbd\x82\xab\x82\xa0\x82\xaa\x82\xe8\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb2,
     0x11,
     RiceTimerInit,
     2,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83S\x83n\x83\x93\x82\xcc\x82\xbd\x82\xab\x82\xa0\x82\xaa\x82\xe8\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb3,
     0x11,
     RiceTimerInit,
     3,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83\x82\x83`\x83S\x83\x81\x82\xcc$\x82\xbd\x82\xab\x82\xa0\x82\xaa\x82\xe8\x82\xb6\x82\xa9\x82\xf1\x82\xf0$"
     "\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb4,
     0x11,
     RiceTimerInit,
     4,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83O\x83\x89\x83^\x83\x93\x82\xcc\x82\xe2\x82\xab\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb5,
     0x11,
     RiceTimerInit,
     5,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83h\x83\x8a\x83"
     "A\x82\xcc\x82\xe2\x82\xab\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb6,
     0x11,
     RiceTimerInit,
     6,
     {0},
     "b\x83^\x83"
     "C\x83}\x81[\x82\xf0\x83Z\x83"
     "b\x83g\x81I",
     "\x83p\x83"
     "C\x82\xcc\x82\xe2\x82\xab\x82\xb6\x82\xa9\x82\xf1\x82\xf0$\x83Z\x83"
     "b\x83g\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb7,
     0x12,
     MeltButterInit,
     0,
     {0},
     "b\x83o\x83^\x81[\x82\xf0\x82\xc6\x82\xa9\x82\xbb\x82\xa4\x81I",
     "\x83o\x83^\x81[\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xba\x82\xf1\x82\xbd\x82\xa2\x82\xc9$\x82\xc6\x82\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb8,
     0x12,
     MeltButterInit,
     1,
     {0},
     "b\x83\x89\x81[\x83h\x82\xf0\x82\xc6\x82\xa9\x82\xbb\x82\xa4\x81I",
     "\x83\x89\x81[\x83h\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xba\x82\xf1\x82\xbd\x82\xa2\x82\xc9$\x82\xc6\x82\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xb9,
     0x12,
     MeltButterInit,
     2,
     {0},
     "b\x83o\x83^\x81[\x82\xf0\x82\xc6\x82\xa9\x82\xbb\x82\xa4\x81I",
     "\x83o\x83^\x81[\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x83i\x83x\x82\xba\x82\xf1\x82\xbd\x82\xa2\x82\xc9$\x82\xc6\x82\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xba,
     0x13,
     ChopInit,
     0,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83^\x83}\x83l\x83M\x82\xf0$"
     "\x82\xdd\x82\xb6\x82\xf1\x82\xac\x82\xe8\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xbb,
     0x13,
     ChopInit,
     1,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83l\x83M\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xbc,
     0x13,
     ChopInit,
     2,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83j\x83\x93\x83W\x83\x93\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xbd,
     0x13,
     ChopInit,
     3,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83L\x83\x83\x83x\x83"
     "c\x82\xf0$\x82\xdd\x82\xb6\x82\xf1\x82\xac\x82\xe8\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xbe,
     0x13,
     ChopInit,
     4,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83G\x83r\x82\xf0$"
     "\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xbf,
     0x13,
     ChopInit,
     5,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83s\x81[\x83}\x83\x93\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc0,
     0x13,
     ChopInit,
     7,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83^\x83}\x83l\x83M\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc1,
     0x13,
     ChopInit,
     0xa,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xd9\x82\xbb\x83l\x83M\x82\xf0$"
     "\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc2,
     0x13,
     ChopInit,
     0xb,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83^\x83P\x83m\x83R\x82\xf0$"
     "\x82\xdd\x82\xb6\x82\xf1\x82\xac\x82\xe8\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc3,
     0x13,
     ChopInit,
     0xc,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xbb\x82\xce\x82\xf0$"
     "\x82\xd9\x82\xbb\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc4,
     0x13,
     ChopInit,
     0xd,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83j\x83\x93\x83j\x83N\x82\xf0$"
     "\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc5,
     0x13,
     ChopInit,
     0xe,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83_\x83"
     "C\x83R\x83\x93\x82\xf0$\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc6,
     0x13,
     ChopInit,
     0xf,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83V\x83"
     "C\x83^\x83P\x82\xf0$\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc7,
     0x13,
     ChopInit,
     0x11,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83L\x83\x85\x83"
     "E\x83\x8a\x82\xf0$\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc8,
     0x13,
     ChopInit,
     0x12,
     {0},
     "b\x82\xb1\x82\xdc\x82\xa9\x82\xad\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xd9\x82\xa4\x82\xbf\x82\xe5\x82\xa4\x82\xf0\x82\xb7\x82\xce\x82\xe2\x82\xad$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83^\x83P\x83m\x83R\x82\xf0$"
     "\x82\xa4\x82\xb7\x82\xad\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xc9,
     0x14,
     SliceInit,
     0,
     {0},
     "b\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xca,
     0x14,
     SliceInit,
     1,
     {0},
     "b\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xcb,
     0x14,
     SliceInit,
     2,
     {0},
     "b\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xe8\x82\xb1\x82\xdd\x82\xf0\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xcc,
     0x15,
     PanFryEggInit,
     0,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xcd,
     0x15,
     PanFryEggInit,
     1,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xce,
     0x16,
     BeatEggInit,
     0,
     {0},
     "b\x83^\x83}\x83S\x82\xf0\x82\xc6\x82\xb1\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x82\xc8\x82\xa9\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xa9\x82\xab\x82\xdc\x82\xed\x82\xb5\x82\xc4\x83^\x83}\x83S\x82\xf0$"
     "\x82\xc6\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa0\x82\xed\x82\xbe\x82\xc4\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xcf,
     0x17,
     PanFryRollEggInit,
     0,
     {0},
     "b\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc8\x82\xaa\x82\xea\x82\xc4\x82\xad\x82\xe9\x82\xb5\x82\xb6\x82\xc7\x82\xa8\x82\xe8$"
     "\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd0,
     0x18,
     CutSquidInit,
     0,
     {0},
     "b\x83"
     "C\x83J\x82\xf0\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xa0\x82\xb5\x82\xf0\x82\xca\x82\xa2\x82\xc4$\x83~\x83~\x82\xf0\x82\xab\x82\xe8$"
     "\x82\xdc\x82\xf1\x82\xc8\x82\xa9\x82\xa9\x82\xe7\x82\xd0\x82\xe7\x82\xa2\x82\xc4$\x83"
     "C\x83J\x82\xf0\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd1,
     0x19,
     StuffCabbageInit,
     0,
     {0},
     "b\x83L\x83\x83\x83x\x83"
     "c\x82\xc5\x82\xdc\x82\xb1\x82\xa4\x81I",
     "\x83L\x83\x83\x83x\x83"
     "c\x81"
     "A\x82\xae\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x83L\x83\x83\x83x\x83"
     "c\x82\xf0$\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xc7\x82\xa8\x82\xe8\x82\xc9\x82\xdc\x82\xa2\x82\xc4$"
     "\x82\xc6\x82\xb6\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd2,
     0x1a,
     PeelInit,
     0,
     {0},
     "b\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I",
     "\x83s\x81[\x83\x89\x81[\x82\xf0\x82\xa4\x82\xa6\x82\xa9\x82\xe7$"
     "\x82\xb5\x82\xbd\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd3,
     0x1a,
     PeelInit,
     2,
     {0},
     "b\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I",
     "\x83s\x81[\x83\x89\x81[\x82\xf0\x82\xa4\x82\xa6\x82\xa9\x82\xe7$"
     "\x82\xb5\x82\xbd\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xa9\x82\xed\x82\xf0\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd4,
     0x1b,
     SteamInit,
     0,
     {0},
     "b\x82\xde\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83\x80\x83V\x82\xab\x82\xc9\x82\xa2\x82\xea\x82\xc4\x82\xca\x82\xcc\x82\xf0$\x82\xa9\x82\xd4\x82\xb9\x83t\x83^"
     "\x82\xf0\x82\xc6\x82\xb6\x82\xbd\x82\xe7$\x83X\x83"
     "C\x83"
     "b\x83`\x82\xf0\x82\xa8\x82\xb5\x82\xc4$\x82\xde\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd5,
     0x1b,
     SteamInit,
     1,
     {0},
     "b\x82\xde\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83\x80\x83V\x82\xab\x82\xc9\x82\xa2\x82\xea\x82\xc4\x82\xca\x82\xcc\x82\xf0$\x82\xa9\x82\xd4\x82\xb9\x83t\x83^"
     "\x82\xf0\x82\xc6\x82\xb6\x82\xbd\x82\xe7$\x83X\x83"
     "C\x83"
     "b\x83`\x82\xf0\x82\xa8\x82\xb5\x82\xc4$\x82\xde\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd6,
     0x1c,
     SeparateStockInit,
     0,
     {0},
     "b\x83_\x83V\x82\xf0\x82\xb1\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4\x83_\x83V\x82\xf0$"
     "\x82\xb1\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xe9\x82\xc6$"
     "\x82\xb1\x82\xda\x82\xea\x82\xe9\x82\xcc\x82\xc5\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xd7,
     0x1c,
     SeparateStockInit,
     1,
     {0},
     "b\x83_\x83V\x82\xf0\x82\xb1\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4\x83_\x83V\x82\xf0$"
     "\x82\xb1\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xe9\x82\xc6$"
     "\x82\xb1\x82\xda\x82\xea\x82\xe9\x82\xcc\x82\xc5\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xd8,
     0x1d,
     PlaceOnStickInit,
     0,
     {0},
     "b\x83N\x83V\x82\xc9\x82\xb3\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xa8\x82\xc4\x82\xd9\x82\xf1\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe6\x82\xa4\x82\xc9\x83N\x83V\x82\xc9$"
     "\x82\xb3\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xd9,
     0x1d,
     PlaceOnStickInit,
     1,
     {0},
     "b\x83N\x83V\x82\xc9\x82\xb3\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xa8\x82\xc4\x82\xd9\x82\xf1\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4$"
     "\x82\xa8\x82\xc8\x82\xb6\x82\xe6\x82\xa4\x82\xc9\x83N\x83V\x82\xc9$"
     "\x82\xb3\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xda,
     0x1e,
     CharcoalGrillInit,
     0,
     {0},
     "b\x83X\x83~\x82\xc5\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "E\x83`\x83\x8f\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$"
     "\x82\xd0\x82\xf0\x82\xbf\x82\xe5\x82\xa4\x82\xb9\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xaf\x82\xde\x82\xe8\x82\xaa\x82\xc5\x82\xbd\x82\xe7\x82\xb1\x82\xb0\x82\xe9\x82\xdc\x82\xa6\x82\xc9$"
     "\x83\x84\x83L\x83g\x83\x8a\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xdb,
     0x1e,
     CharcoalGrillInit,
     1,
     {0},
     "b\x83X\x83~\x82\xc5\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x83"
     "E\x83`\x83\x8f\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$"
     "\x82\xd0\x82\xf0\x82\xbf\x82\xe5\x82\xa4\x82\xb9\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xaf\x82\xde\x82\xe8\x82\xaa\x82\xc5\x82\xbd\x82\xe7\x82\xb1\x82\xb0\x82\xe9\x82\xdc\x82\xa6\x82\xc9$"
     "\x83T\x83\x93\x83}\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xdc,
     0x1f,
     TossPanInit,
     0,
     {0},
     "b\x82\xa8\x82\xe2\x82\xb1\x82\xc7\x82\xf1\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xc9\x82\xa6\x82\xbd\x82\xe7\x83S\x83n\x83\x93\x82\xcc\x82\xa4\x82\xa6\x82\xc9$"
     "\x82\xcc\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xdd,
     0x1f,
     TossPanInit,
     1,
     {0},
     "b\x83J\x83"
     "c\x82\xc7\x82\xf1\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xc9\x82\xa6\x82\xbd\x82\xe7\x83S\x83n\x83\x93\x82\xcc\x82\xa4\x82\xa6\x82\xc9$"
     "\x82\xcc\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xde,
     0x20,
     RemoveFoamInit,
     1,
     {0},
     "b\x83"
     "A\x83N\x82\xf0\x82\xc6\x82\xeb\x82\xa4\x81I",
     "\x83"
     "A\x83N\x82\xaa\x82\xc5\x82\xc4\x82\xab\x82\xbd\x82\xe7$\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$"
     "\x82\xc6\x82\xe8\x82\xcc\x82\xbc\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xdf,
     0x21,
     PeelEggInit,
     0,
     {0},
     "b\x83^\x83}\x83S\x82\xcc\x83J\x83\x89\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I",
     "\x83^\x83}\x83S\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x83q\x83r\x82\xaa\x82\xc2\x82\xc8\x82\xaa\x82\xc1\x82\xbd\x82\xe7$"
     "\x83J\x83\x89\x82\xf0\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe0,
     0x22,
     PourPotInit,
     0,
     {0},
     "b\x83p\x83X\x83^\x82\xf0\x82\xa4\x82\xc2\x82\xbb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4$\x83p\x83X\x83^"
     "\x82\xf0\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xc6\x82\xa8\x82\xe4\x82\xcc$"
     "\x82\xcc\x82\xb1\x82\xe8\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xe1,
     0x22,
     PourPotInit,
     1,
     {0},
     "b\x82\xbb\x82\xce\x82\xf0\x82\xa4\x82\xc2\x82\xbb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4$"
     "\x82\xbb\x82\xce\x82\xf0\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xc6\x82\xa8\x82\xe4\x82\xcc$"
     "\x82\xcc\x82\xb1\x82\xe8\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xe2,
     0x22,
     PourPotInit,
     2,
     {0},
     "b\x82\xa4\x82\xc7\x82\xf1\x82\xf0\x82\xa4\x82\xc2\x82\xbb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4$"
     "\x82\xa4\x82\xc7\x82\xf1\x82\xf0\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xc6\x82\xa8\x82\xe4\x82\xcc$"
     "\x82\xcc\x82\xb1\x82\xe8\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xe3,
     0x22,
     PourPotInit,
     3,
     {0},
     "b\x82\xa0\x82\xd4\x82\xe7\x82\xa0\x82\xb0\x82\xf0\x82\xa4\x82\xc2\x82\xbb\x82\xa4\x81I",
     "\x83i\x83x\x82\xf0\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xc4$"
     "\x82\xa8\x82\xa0\x82\xb0\x82\xf0\x82\xa4\x82\xc2\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa9\x82\xbd\x82\xde\x82\xaf\x82\xb7\x82\xac\x82\xc6\x82\xc2\x82\xe4\x82\xcc$"
     "\x82\xcc\x82\xb1\x82\xe8\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xe4,
     0x23,
     WeighMeatInit,
     0,
     {0},
     "b\x82\xa8\x82\xe0\x82\xb3\x82\xf0\x82\xcd\x82\xa9\x82\xeb\x82\xa4\x81I",
     "\x83n\x83J\x83\x8a\x82\xcc\x83j\x83N\x82\xf0$\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$"
     "\x82\xb5\x82\xc4\x82\xa2\x82\xb3\x82\xea\x82\xbd\x82\xa8\x82\xe0\x82\xb3\x82\xc9$"
     "\x82\xa0\x82\xed\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe5,
     0x23,
     WeighMeatInit,
     1,
     {0},
     "b\x82\xa8\x82\xe0\x82\xb3\x82\xf0\x82\xcd\x82\xa9\x82\xeb\x82\xa4\x81I",
     "\x83n\x83J\x83\x8a\x82\xcc\x83j\x83N\x82\xf0$\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$"
     "\x82\xb5\x82\xc4\x82\xa2\x82\xb3\x82\xea\x82\xbd\x82\xa8\x82\xe0\x82\xb3\x82\xc9$"
     "\x82\xa0\x82\xed\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe6,
     0x24,
     PeelPotatoInit,
     0,
     {0},
     "b\x83"
     "A\x83"
     "c\x83"
     "A\x83"
     "c\x82\xde\x82\xab\x81I",
     "\x82\xe4\x82\xc5\x82\xbd\x83W\x83\x83\x83K\x83"
     "C\x83\x82\x82\xcc\x82\xa9\x82\xed\x82\xf0$\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xe2\x82\xaf\x82\xc7\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xe7,
     0x25,
     SeparateYolkInit,
     0,
     {0},
     "b\x83L\x83~\x82\xf0\x82\xc6\x82\xe8\x82\xbe\x82\xbb\x82\xa4\x81I",
     "\x83J\x83\x89\x82\xf0\x82\xbf\x82\xa9\x82\xc3\x82\xaf\x82\xc4$\x83L\x83~"
     "\x82\xf0\x82\xa8\x82\xc6\x82\xb3\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$\x83V\x83\x8d\x83~"
     "\x82\xf0\x82\xb1\x82\xda\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe8,
     0x26,
     FoldDumplingInit,
     0,
     {0},
     "b\x83M\x83\x87\x83"
     "E\x83U\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xa9\x82\xed\x81"
     "A\x82\xc8\x82\xa9\x82\xdd\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xa9\x82\xed\x82\xf0\x82\xc6\x82\xb6\x82\xc4$\x83M\x83\x87\x83"
     "E\x83U\x82\xf0\x82\xc2\x82\xc2\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xe9,
     0x26,
     FoldDumplingInit,
     1,
     {0},
     "b\x83p\x83"
     "C\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xab\x82\xb6\x81"
     "A\x82\xc8\x82\xa9\x82\xdd\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xab\x82\xb6\x82\xf0\x82\xc6\x82\xb6\x82\xc4$\x83p\x83"
     "C\x82\xf0\x82\xc2\x82\xc2\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xea,
     0x26,
     FoldDumplingInit,
     2,
     {0},
     "b\x83\x8f\x83\x93\x83^\x83\x93\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xa9\x82\xed\x81"
     "A\x82\xc8\x82\xa9\x82\xdd\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xa9\x82\xed\x82\xf0\x82\xc6\x82\xb6\x82\xc4$\x83\x8f\x83\x93\x83^"
     "\x83\x93\x82\xf0\x82\xc2\x82\xc2\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xeb,
     0x26,
     FoldDumplingInit,
     3,
     {0},
     "b\x83M\x83\x87\x83"
     "E\x83U\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xa9\x82\xed\x81"
     "A\x82\xc8\x82\xa9\x82\xdd\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xa9\x82\xed\x82\xf0\x82\xc6\x82\xb6\x82\xc4$\x83M\x83\x87\x83"
     "E\x83U\x82\xf0\x82\xc2\x82\xc2\x82\xdd\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xec,
     0x27,
     CookAmountInit,
     0,
     {0},
     "b\x82\xa9\x82\xb8\x82\xc5\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xa8\x82\xcb\x82\xaa\x82\xa2\x82\xb3\x82\xea\x82\xbd\x82\xa9\x82\xb8\x82\xd4\x82\xf1$\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xc9\x82\xa2\x82\xea\x82\xbd\x82\xe7$\x83X\x83"
     "C\x83"
     "b\x83`\x82\xf0\x82\xa8\x82\xb5\x82\xc4$\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xed,
     0x27,
     CookAmountInit,
     1,
     {0},
     "b\x82\xa9\x82\xb8\x82\xc5\x82\xe2\x82\xa2\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xa8\x82\xcb\x82\xaa\x82\xa2\x82\xb3\x82\xea\x82\xbd\x82\xa9\x82\xb8\x82\xd4\x82\xf1$\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xc9\x82\xa2\x82\xea\x82\xbd\x82\xe7$\x83X\x83"
     "C\x83"
     "b\x83`\x82\xf0\x82\xa8\x82\xb5\x82\xc4$\x82\xe2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xee,
     0x28,
     PeelShrimpInit,
     0,
     {0},
     "b\x83G\x83r\x82\xcc\x83J\x83\x89\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I",
     "\x82\xa0\x82\xbd\x82\xdc\x82\xcd\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xa0\x82\xb5\x81"
     "A\x82\xa9\x82\xe7\x82\xbe\x82\xcd\x82\xd0\x82\xc1\x82\xcf\x82\xc1\x82\xc4$"
     "\x83J\x83\x89\x82\xf0\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xef,
     0x47,
     PeelShrimpInit,
     1,
     {0},
     "b\x83J\x83j\x82\xcc\x83J\x83\x89\x82\xf0\x82\xde\x82\xb1\x82\xa4\x81I",
     "\x82\xa0\x82\xb5\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x83J\x83\x89\x82\xf0\x82\xde\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf0,
     0x29,
     SeparateSproutsInit,
     0,
     {0},
     "b\x83\x82\x83\x84\x83V\x82\xf0\x82\xbf\x82\xac\x82\xeb\x82\xa4\x81I",
     "\x83\x82\x83\x84\x83V\x82\xcc\x82\xb5\x82\xc1\x82\xdb\x82\xf0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4\x82\xbf\x82\xac\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xd0\x82\xc1\x82\xcf\x82\xe8\x82\xb7\x82\xac\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0xf1,
     0x2a,
     RemoveTendonInit,
     0,
     {0},
     "b\x83j\x83N\x82\xcc\x83X\x83W\x82\xf0\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xab\x82\xe9\x82\xce\x82\xb5\x82\xe5\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4$"
     "\x83j\x83N\x82\xcc\x83X\x83W\x82\xf0\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf2,
     0x2a,
     RemoveTendonInit,
     1,
     {0},
     "b\x83j\x83N\x82\xcc\x83X\x83W\x82\xf0\x82\xab\x82\xeb\x82\xa4\x81I",
     "\x82\xab\x82\xe9\x82\xce\x82\xb5\x82\xe5\x82\xf0\x82\xa8\x82\xda\x82\xa6\x82\xc4$"
     "\x83j\x83N\x82\xcc\x83X\x83W\x82\xf0\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf3,
     0x2b,
     TenderizeInit,
     0,
     {0},
     "b\x83j\x83N\x82\xf0\x82\xbd\x82\xbd\x82\xb1\x82\xa4\x81I",
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$"
     "\x82\xc8\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x83j\x83N\x82\xf0$"
     "\x82\xbd\x82\xbd\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf4,
     0x46,
     TenderizeInit,
     1,
     {0},
     "b\x82\xa0\x82\xb6\x82\xc2\x82\xaf\x82\xf0\x82\xb5\x82\xe6\x82\xa4\x81I",
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$\x82\xc8\x82\xe9\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xbf\x82\xe5\x82\xa4\x82\xdd\x82\xe8\x82\xe5\x82\xa4\x82\xf0\x82\xd3\x82\xc1\x82\xc4$"
     "\x82\xa0\x82\xb6\x82\xc2\x82\xaf\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf5,
     0x46,
     TenderizeInit,
     2,
     {0},
     "b\x82\xa0\x82\xb6\x82\xc2\x82\xaf\x82\xf0\x82\xb5\x82\xe6\x82\xa4\x81I",
     "\x83\x81\x81[\x83^\x81[\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9$\x82\xc8\x82\xe9\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xbf\x82\xe5\x82\xa4\x82\xdd\x82\xe8\x82\xe5\x82\xa4\x82\xf0\x82\xd3\x82\xc1\x82\xc4$"
     "\x82\xa0\x82\xb6\x82\xc2\x82\xaf\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf6,
     0x2d,
     RollCoatingInit,
     0,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf7,
     0x2d,
     RollCoatingInit,
     1,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf8,
     0x2d,
     RollCoatingInit,
     2,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xf9,
     0x2d,
     RollCoatingInit,
     3,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xfa,
     0x2d,
     RollCoatingInit,
     4,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xfb,
     0x2d,
     RollCoatingInit,
     5,
     {0},
     "b\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xbd\x82\xbd\x82\xa2\x82\xbd\x82\xe8$"
     "\x82\xb1\x82\xeb\x82\xaa\x82\xb5\x82\xbd\x82\xe8\x82\xb5\x82\xc4$"
     "\x83p\x83\x93\x83R\x82\xf0\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xfc,
     0x2e,
     CoatFoodsInit,
     0,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xfd,
     0x2e,
     CoatFoodsInit,
     1,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xfe,
     0x2e,
     CoatFoodsInit,
     2,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0xff,
     0x2e,
     CoatFoodsInit,
     3,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x100,
     0x2e,
     CoatFoodsInit,
     4,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x101,
     0x2e,
     CoatFoodsInit,
     6,
     {0},
     "b\x82\xa2\x82\xeb\x82\xa2\x82\xeb\x82\xdc\x82\xd4\x82\xbb\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xb1\x82\xde\x82\xac\x82\xb1\x81"
     "A\x83^\x83}\x83S\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$"
     "\x82\xdc\x82\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x102,
     0x2f,
     SpringRollInit,
     0,
     {0},
     "b\x83n\x83\x8b\x83}\x83L\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xa9\x82\xed\x81"
     "A\x82\xc8\x82\xa9\x82\xdd\x82\xcc\x82\xb6\x82\xe3\x82\xf1\x82\xc9$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xa9\x82\xed\x82\xf0\x82\xc6\x82\xb6\x82\xc4$\x83n\x83\x8b\x83}"
     "\x83L\x82\xf0\x82\xdc\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x103,
     0x30,
     RollMeatballInit,
     0,
     {0},
     "b\x82\xc9\x82\xad\x83_\x83\x93\x83S\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83{\x81[\x83\x8b\x82\xcc\x83j\x83N\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$"
     "\x82\xc4\x82\xcc\x82\xd0\x82\xe7\x82\xcc\x83j\x83N\x82\xf0\x82\xdc\x82\xe9\x82\xdf\x82\xc4$\x82\xc9\x82\xad\x83_"
     "\x83\x93\x83S\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x104,
     0x31,
     SauteTossInit,
     0,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x105,
     0x31,
     SauteTossInit,
     1,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x106,
     0x31,
     SauteTossInit,
     2,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x107,
     0x31,
     SauteTossInit,
     3,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x108,
     0x31,
     SauteTossInit,
     4,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x109,
     0x31,
     SauteTossInit,
     6,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10a,
     0x31,
     SauteTossInit,
     7,
     {0},
     "b\x82\xb3\x82\xe7\x82\xc9\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$\x82\xd3\x82\xc1\x82\xc4\x83\x8f\x83"
     "C\x83\x93\x81"
     "A\x83g\x83}\x83g$\x83s\x83\x85\x81[\x83\x8c\x82\xf0\x82\xad\x82\xed\x82\xa6\x82\xc4$"
     "\x82\xb3\x82\xe7\x82\xc9\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10b,
     0x31,
     SauteTossInit,
     0xa,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10c,
     0x31,
     SauteTossInit,
     0xb,
     {0},
     "b\x82\xa2\x82\xbd\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83t\x83\x89\x83"
     "C\x83p\x83\x93\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xc9$"
     "\x82\xd3\x82\xc1\x82\xc4\x82\xb1\x82\xb0\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xa2\x82\xbd\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10d,
     0x32,
     SliceOnionInit,
     0,
     {0},
     "b\x83^\x83}\x83l\x83M\x82\xf0\x82\xab\x82\xc1\x82\xc4\x82\xdd\x82\xe6\x82\xa4\x81I",
     "\x82\xc4\x82\xf1\x82\xb9\x82\xf1\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$\x83^"
     "\x83}\x83l\x83M\x82\xf0\x82\xcd\x82\xf1\x82\xd4\x82\xf1\x82\xc9$"
     "\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10e,
     0x34,
     RollDoughInit,
     0,
     {0},
     "b\x82\xab\x82\xb6\x82\xf0\x82\xcc\x82\xce\x82\xbb\x82\xa4\x81I",
     "\x82\xdf\x82\xf1\x82\xda\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xb6\x82\xaa\x83\x8f\x83N\x82\xc9\x82\xa8\x82\xb3\x82\xdc\x82\xe9\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xcc\x82\xce\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x10f,
     0x34,
     RollDoughInit,
     1,
     {0},
     "b\x82\xab\x82\xb6\x82\xf0\x82\xcc\x82\xce\x82\xbb\x82\xa4\x81I",
     "\x82\xdf\x82\xf1\x82\xda\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xb6\x82\xaa\x83\x8f\x83N\x82\xc9\x82\xa8\x82\xb3\x82\xdc\x82\xe9\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xcc\x82\xce\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x110,
     0x34,
     RollDoughInit,
     2,
     {0},
     "b\x82\xab\x82\xb6\x82\xf0\x82\xcc\x82\xce\x82\xbb\x82\xa4\x81I",
     "\x82\xdf\x82\xf1\x82\xda\x82\xa4\x82\xf0\x82\xb6\x82\xe5\x82\xa4\x82\xb0\x82\xb3\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xa4\x82\xb2\x82\xa9\x82\xb5\x82\xc4$"
     "\x82\xab\x82\xb6\x82\xaa\x83\x8f\x83N\x82\xc9\x82\xa8\x82\xb3\x82\xdc\x82\xe9\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xcc\x82\xce\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x111,
     0x35,
     AddToppingsInit,
     0,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xcc\x82\xb9\x82\xe6\x82\xa4\x81I",
     "\x82\xae\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa8\x82\xa2\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x112,
     0x35,
     AddToppingsInit,
     1,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xcc\x82\xb9\x82\xe6\x82\xa4\x81I",
     "\x82\xae\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa8\x82\xa2\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x113,
     0x35,
     AddToppingsInit,
     2,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xcc\x82\xb9\x82\xe6\x82\xa4\x81I",
     "\x82\xae\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa8\x82\xa2\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x114,
     0x36,
     CutShapeInit,
     0,
     {0},
     "b\x82\xa9\x82\xbd\x82\xf0\x82\xc6\x82\xeb\x82\xa4\x81I",
     "\x82\xab\x82\xb6\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x83p\x83"
     "C\x82\xcc$\x82\xa9\x82\xbd\x82\xf0\x82\xc6\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xab\x82\xb6\x82\xaa\x82\xa9\x82\xaf\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x115,
     0x38,
     ArrangePlateInit,
     0,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x116,
     0x38,
     ArrangePlateInit,
     1,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x117,
     0x38,
     ArrangePlateInit,
     2,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x118,
     0x38,
     ArrangePlateInit,
     3,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x119,
     0x38,
     ArrangePlateInit,
     4,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11a,
     0x38,
     ArrangePlateInit,
     5,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11b,
     0x38,
     ArrangePlateInit,
     6,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11c,
     0x38,
     ArrangePlateInit,
     7,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11d,
     0x38,
     ArrangePlateInit,
     8,
     {0},
     "b\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xe6\x82\xa4\x81I",
     "\x82\xb5\x82\xe5\x82\xad\x82\xb4\x82\xa2\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9$"
     "\x82\xe0\x82\xe8\x82\xc2\x82\xaf\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x11e,
     0x39,
     StuffInit,
     0,
     {0},
     "b\x83j\x83N\x82\xf0\x82\xc2\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83j\x83N\x82\xf0\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$\x83s\x81[\x83}"
     "\x83\x93\x82\xc9\x82\xc2\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xc2\x82\xdf\x82\xb7\x82\xac\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x11f,
     0x39,
     StuffInit,
     1,
     {0},
     "b\x83S\x83n\x83\x93\x82\xf0\x82\xc2\x82\xdf\x82\xe6\x82\xa4\x81I",
     "\x83S\x83n\x83\x93\x82\xf0\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$"
     "\x82\xa8\x82\xa0\x82\xb0\x82\xc9\x82\xc2\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xc2\x82\xdf\x82\xb7\x82\xac\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x120,
     0x39,
     StuffInit,
     2,
     {0},
     "b\x83V\x83\x85\x83"
     "E\x83}\x83"
     "C\x82\xf0\x82\xc2\x82\xc2\x82\xe0\x82\xa4\x81I",
     "\x82\xae\x82\xf0\x83}\x83\x8b\x82\xc5\x82\xa9\x82\xb1\x82\xf1\x82\xc5$\x83V\x83\x85\x83"
     "E\x83}\x83"
     "C\x82\xf0\x82\xc2\x82\xad\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xc2\x82\xdf\x82\xb7\x82\xac\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x121,
     0x3b,
     PourHotWaterInit,
     0,
     {0},
     "b\x82\xa8\x82\xe4\x82\xf0\x82\xa2\x82\xea\x82\xe6\x82\xa4\x81I",
     "\x83|\x83"
     "b\x83g\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xa8\x82\xe4\x82\xf0\x82\xa2\x82\xea\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xa8\x82\xe4\x82\xaa\x82\xa0\x82\xd3\x82\xea\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x122,
     0x3c,
     PoundRiceInit,
     0,
     {0},
     "b\x82\xa8\x83\x82\x83`\x82\xf0\x82\xc2\x82\xb1\x82\xa4\x81I",
     "\x83\x82\x83`\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$\x82\xc2\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4$"
     "\x82\xc4\x82\xf0\x82\xbd\x82\xbd\x82\xa9\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xbf\x82\xe3\x82\xa4\x82\xa2"},
    {0x123,
     0x3d,
     RiceBallInit,
     0,
     {0},
     "b\x83I\x83j\x83M\x83\x8a\x82\xf0\x82\xc9\x82\xac\x82\xeb\x82\xa4\x81I",
     "\x82\xb7\x82\xab\x82\xc8\x82\xae\x82\xf0\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4$"
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xc7\x82\xa8\x82\xe8\x82\xc9\x83S\x83n\x83\x93\x82\xf0$"
     "\x82\xc9\x82\xac\x82\xe8\x83m\x83\x8a\x82\xf0\x82\xc2\x82\xaf\x82\xc4$"
     "\x82\xa9\x82\xf1\x82\xb9\x82\xa2\x82\xb3\x82\xb9\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x124,
     0x3e,
     FryDumplingInit,
     0,
     {0},
     "b\x83^\x83R\x83\x84\x83L\x82\xf0\x82\xe2\x82\xb1\x82\xa4\x81I",
     "\x82\xbd\x82\xcb\x82\xf0\x82\xa0\x82\xd3\x82\xea\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc9$"
     "\x82\xc8\x82\xaa\x82\xb5\x82\xb1\x82\xdd$\x83^"
     "\x83R\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xc4\x82\xe2\x82\xaf\x82\xbd\x82\xe7$\x83^"
     "\x83R\x83\x84\x83L\x82\xf0\x82\xa9\x82\xa6\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x125,
     0x41,
     SushiRiceInit,
     0,
     {0},
     "b\x83X\x83\x81\x83V\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83}\x83"
     "C\x83N\x82\xc9\x82\xa2\x82\xab\x82\xf0\x82\xd3\x82\xab\x82\xa9\x82\xaf\x82\xc4$\x83"
     "E\x83`\x83\x8f\x82\xf0\x82\xa4\x82\xb2\x82\xa9\x82\xb5$"
     "\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xf0\x82\xc8\x82\xbc\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xb5\x82\xc4$"
     "\x83X\x83\x81\x83V\x82\xf0\x82\xab\x82\xe8\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x126,
     0x43,
     SandwichInit,
     0,
     {0},
     "b\x83T\x83\x93\x83h\x83"
     "C\x83"
     "b\x83`\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83p\x83\x93\x82\xe2\x82\xae\x82\xf0\x82\xb6\x82\xe4\x82\xa4\x82\xc9\x82\xa9\x82\xb3\x82\xcb\x82\xc4$"
     "\x82\xc5\x82\xab\x82\xa0\x82\xaa\x82\xc1\x82\xbd\x82\xe7$\x81i\x82\xa8\x82\xb5\x82\xdc\x82\xa2\x81j\x82\xf0$\x83^"
     "\x83"
     "b\x83`\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x127,
     0x45,
     RollSushiInit,
     0,
     {0},
     "b\x82\xc4\x82\xdc\x82\xab\x82\xb8\x82\xb5\x82\xf0\x82\xc2\x82\xad\x82\xeb\x82\xa4\x81I",
     "\x83m\x83\x8a\x81"
     "A\x83S\x83n\x83\x93\x81"
     "A\x82\xb7\x82\xab\x82\xc8\x82\xae\x82\xf0$\x83^\x83"
     "b\x83`\x82\xb5\x82\xc4\x82\xe2\x82\xb6\x82\xe9\x82\xb5\x82\xc7\x82\xa8\x82\xe8\x82\xc9$"
     "\x82\xdc\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4"},
    {0x128, 0, 0, 0, {0}, 0, 0},
};

struct LanguageStrings gSingleStepTitles[28] = {
    {{"%Cut!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Fry!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Stew!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Grate!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Shape!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Crack an egg!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Chop!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Stuff cabbage!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Peel!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Place on stick!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Grill!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Remove foam!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Peel the egg!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Weigh!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Peel while hot!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Cook amount ordered!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Peel shrimp!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Cut tendon!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Tenderize meat!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Roll meatballs!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Pound the rice!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Make rice balls!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Make sushi rice!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Tear!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Separate the yolk!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Fold dumplings!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Bread!", "%blank", "%blank", "%blank", "%blank"}},
    {{"%Add!", "%blank", "%blank", "%blank", "%blank"}},
};

struct LanguageStrings gStepTitles[296] = {
    {{"NONE", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Cut!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Fry sunny side up!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Deep fry!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Make stock!", "%0", "%0", "%0", "%0"}},
    {{"%Boil the eggs!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some cabbage!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Boil!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some pasta!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some soba!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Make stock!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some udon!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some macaroni!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Stew!", "%0", "%0", "%0", "%0"}},
    {{"%Boil some potatoes!", "%0", "%0", "%0", "%0"}},
    {{"%Wash some rice!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Mix!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Make batter!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Make sauce!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Make stock!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Make sauce!", "%0", "%0", "%0", "%0"}},
    {{"%Add the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Mash some potatoes!", "%0", "%0", "%0", "%0"}},
    {{"%Grate!", "%0", "%0", "%0", "%0"}},
    {{"%Grate!", "%0", "%0", "%0", "%0"}},
    {{"%Coat!", "%0", "%0", "%0", "%0"}},
    {{"%Coat!", "%0", "%0", "%0", "%0"}},
    {{"%Coat!", "%0", "%0", "%0", "%0"}},
    {{"%Coat!", "%0", "%0", "%0", "%0"}},
    {{"%Batter!", "%0", "%0", "%0", "%0"}},
    {{"%Batter!", "%0", "%0", "%0", "%0"}},
    {{"%Coat!", "%0", "%0", "%0", "%0"}},
    {{"%Make shape!", "%0", "%0", "%0", "%0"}},
    {{"%Make shape!", "%0", "%0", "%0", "%0"}},
    {{"%Draw freely!", "%0", "%0", "%0", "%0"}},
    {{"%Draw freely!", "%0", "%0", "%0", "%0"}},
    {{"%Draw freely!", "%0", "%0", "%0", "%0"}},
    {{"%Spread pizza sauce!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Knead!", "%0", "%0", "%0", "%0"}},
    {{"%Measure and add!", "%0", "%0", "%0", "%0"}},
    {{"%Measure and add!", "%0", "%0", "%0", "%0"}},
    {{"%Measure and add!", "%0", "%0", "%0", "%0"}},
    {{"%Measure and add!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice up!", "%0", "%0", "%0", "%0"}},
    {{"%Tear cabbage!", "%0", "%0", "%0", "%0"}},
    {{"%Tear lettuce!", "%0", "%0", "%0", "%0"}},
    {{"%Break an egg!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Set the timer!", "%0", "%0", "%0", "%0"}},
    {{"%Melt the butter!", "%0", "%0", "%0", "%0"}},
    {{"%Melt the lard!", "%0", "%0", "%0", "%0"}},
    {{"%Melt the butter!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Chop up!", "%0", "%0", "%0", "%0"}},
    {{"%Slice!", "%0", "%0", "%0", "%0"}},
    {{"%Slice!", "%0", "%0", "%0", "%0"}},
    {{"%Slice!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Beat an egg!", "%0", "%0", "%0", "%0"}},
    {{"%Pan-fry!", "%0", "%0", "%0", "%0"}},
    {{"%Cut the squid!", "%0", "%0", "%0", "%0"}},
    {{"%Stuff the cabbage.", "%0", "%0", "%0", "%0"}},
    {{"%Peel!", "%0", "%0", "%0", "%0"}},
    {{"%Peel!", "%0", "%0", "%0", "%0"}},
    {{"%Steam!", "%0", "%0", "%0", "%0"}},
    {{"%Steam!", "%0", "%0", "%0", "%0"}},
    {{"%Separate the stock!", "%0", "%0", "%0", "%0"}},
    {{"%Separate the stock!", "%0", "%0", "%0", "%0"}},
    {{"%Place on the stick.", "%0", "%0", "%0", "%0"}},
    {{"%Place on the stick.", "%0", "%0", "%0", "%0"}},
    {{"%Grill with charcoal.", "%0", "%0", "%0", "%0"}},
    {{"%Grill with charcoal.", "%0", "%0", "%0", "%0"}},
    {{"%Fry the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Fry the ingredients!", "%0", "%0", "%0", "%0"}},
    {{"%Remove foam!", "%0", "%0", "%0", "%0"}},
    {{"%Peel the eggs!", "%0", "%0", "%0", "%0"}},
    {{"%Remove the pasta!", "%0", "%0", "%0", "%0"}},
    {{"%Remove the Soba!", "%0", "%0", "%0", "%0"}},
    {{"%Remove the Udon!", "%0", "%0", "%0", "%0"}},
    {{"%Remove fried tofu!", "%0", "%0", "%0", "%0"}},
    {{"%Weigh the meat!", "%0", "%0", "%0", "%0"}},
    {{"%Weigh the meat!", "%0", "%0", "%0", "%0"}},
    {{"%Peel while hot!", "%0", "%0", "%0", "%0"}},
    {{"%Separate the yolk!", "%0", "%0", "%0", "%0"}},
    {{"%Fold the dumplings!", "%0", "%0", "%0", "%0"}},
    {{"%Fold the pie crust!", "%0", "%0", "%0", "%0"}},
    {{"%Fold the wonton!", "%0", "%0", "%0", "%0"}},
    {{"%Fold the dumplings!", "%0", "%0", "%0", "%0"}},
    {{"%Cook amount told!", "%0", "%0", "%0", "%0"}},
    {{"%Cook amount told!", "%0", "%0", "%0", "%0"}},
    {{"%Peel the shrimp!", "%0", "%0", "%0", "%0"}},
    {{"%Remove crab meat!", "%0", "%0", "%0", "%0"}},
    {{"%Separate sprouts!", "%0", "%0", "%0", "%0"}},
    {{"%Remove tendon!", "%0", "%0", "%0", "%0"}},
    {{"%Remove tendon!", "%0", "%0", "%0", "%0"}},
    {{"%Tenderize the meat!", "%0", "%0", "%0", "%0"}},
    {{"%Add some flavoring!", "%0", "%0", "%0", "%0"}},
    {{"%Add some flavoring!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Roll in the coating!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Coat various foods!", "%0", "%0", "%0", "%0"}},
    {{"%Make spring rolls!", "%0", "%0", "%0", "%0"}},
    {{"%Roll meatballs!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Pan fry some more!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Saut\xe9!", "%0", "%0", "%0", "%0"}},
    {{"%Slice an onion!", "%0", "%0", "%0", "%0"}},
    {{"%Roll out the dough!", "%0", "%0", "%0", "%0"}},
    {{"%Roll out the dough!", "%0", "%0", "%0", "%0"}},
    {{"%Roll out the dough!", "%0", "%0", "%0", "%0"}},
    {{"%Add toppings freely!", "%0", "%0", "%0", "%0"}},
    {{"%Add toppings freely!", "%0", "%0", "%0", "%0"}},
    {{"%Add toppings freely!", "%0", "%0", "%0", "%0"}},
    {{"%Cut shape!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Arrange the plate!", "%0", "%0", "%0", "%0"}},
    {{"%Stuff with meat!", "%0", "%0", "%0", "%0"}},
    {{"%Stuff with rice!", "%0", "%0", "%0", "%0"}},
    {{"%Wrap shumai wontons!", "%0", "%0", "%0", "%0"}},
    {{"%Pour hot water!", "%0", "%0", "%0", "%0"}},
    {{"%Pound the rice!", "%0", "%0", "%0", "%0"}},
    {{"%Make rice balls!", "%0", "%0", "%0", "%0"}},
    {{"%Fry the dumplings!", "%0", "%0", "%0", "%0"}},
    {{"%Make sushi rice!", "%0", "%0", "%0", "%0"}},
    {{"%Make a sandwich!", "%0", "%0", "%0", "%0"}},
    {{"%Roll the sushi!", "%0", "%0", "%0", "%0"}},
};

struct LanguageStrings gStepInstructions[296] = {
    {{"NONE", "%0", "%0", "%0", "%0"}},
    {{"Slice the konnyaku by $cutting up and down with $your knife.",
      "Slice the konnyaku by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the pork by cutting $up and down with your $knife.",
      "Slice the pork by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the beef by cutting $up and down with your $knife.",
      "Slice the beef by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the chicken by $cutting up and down with $your knife.",
      "Slice the chicken by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the egg by cutting up $and down with your knife.", "Slice the egg by cutting up and down with your knife.",
      "0", "0", "0"}},
    {{"Slice the tomato by $cutting up and down $with your knife.",
      "Slice the tomato by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the beef into small $pieces by cutting up and $down with your knife.",
      "Slice the beef into small pieces by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Slice the pepperoni by $cutting up and down $with your knife.",
      "Slice the pepperoni by $cutting up and down $with your knife.", "0", "0", "0"}},
    {{"Slice the pork into thin $pieces by cutting up and $down with your knife.",
      "Slice the pork into thin pieces by cutting up and down with your knife.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ",
      "Put the ingredients in the $pan to cook. When they $float and change color, $remove them to serve. ", "0", "0",
      "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $without burning.",
      "Touch the icon to add in $ingredients and saut\xe9 $without burning.", "0", "0", "0"}},
    {{"Touch the icon to add in $ingredients and saut\xe9 $minced meat and onions.",
      "Touch the icon to add in $ingredients and saut\xe9 $minced meat and onions.", "0", "0", "0"}},
    {{"Make pork and vegetable $soup according to the $directions.",
      "Make pork and vegetable $soup according to the $directions.", "0", "0", "0"}},
    {{"Make stock according to $the directions.", "Make stock according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Make Miso soup according $to the directions.", "Make Miso soup according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Make meat sauce $according to the $directions.", "Make meat sauce according to the directions.", "0", "0", "0"}},
    {{"Make stock according to $the directions.", "Make stock according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Make cream sauce $according to the $directions.", "Make cream sauce according to the directions.", "0", "0",
      "0"}},
    {{"Boil macaroni according to $the directions.", "Boil macaroni according to the directions.", "0", "0", "0"}},
    {{"Make Japanese style $sauce according to the $directions.",
      "Make Japanese style sauce according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Stew according to the $directions.", "Stew according to the directions.", "0", "0", "0"}},
    {{"Boil according to the $directions.", "Boil according to the directions.", "0", "0", "0"}},
    {{"Mix in the jar to wash the $rice until the indicator $reaches green.",
      "Mix in the jar to wash the $rice until the indicator $reaches green.", "0", "0", "0"}},
    {{"Mix in the jar to wash the $rice until the indicator $reaches green.",
      "Mix in the jar to wash the $rice until the indicator $reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the cream sauce until $the indicator reaches $green.",
      "Stir inside the bowl to mix $the cream sauce until $the indicator reaches $green.", "0", "0", "0"}},
    {{"Mix in the jar to wash the $rice until the indicator $reaches green.",
      "Mix in the jar to wash the $rice until the indicator $reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the ingredients until the $indicator reaches green.",
      "Stir inside the bowl to mix $the ingredients until the $indicator reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the sauce until the $indicator reaches green.",
      "Stir inside the bowl to mix $the sauce until the $indicator reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the rice and egg until the $indicator reaches green.",
      "Stir inside the bowl to mix $the rice and egg until the $indicator reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the ingredients until the $indicator reaches green.",
      "Stir inside the bowl to mix $the ingredients until the $indicator reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the dough until the $indicator reaches green.",
      "Stir inside the bowl to mix $the dough until the $indicator reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the buckweat flour until $the indicator reaches $green.",
      "Stir inside the bowl to mix $the buckweat flour until $the indicator reaches $green.", "0", "0", "0"}},
    {{"Stir inside the frying pan $to mix the milk and butter $until the indicator $reaches green.",
      "Stir inside the frying pan $to mix the milk and butter $until the indicator $reaches green.", "0", "0", "0"}},
    {{"Stir inside the bowl to mix $the beef and sauce until $the indicator reaches $green.",
      "Stir inside the bowl to mix $the beef and sauce until $the indicator reaches $green.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients shown $on the upper screen into $the bowl to make batter.",
      "Add the ingredients shown on upper screen into the bowl to make batter.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients shown $on the upper screen into $the bowl to make sauce.",
      "Add the ingredients shown on upper screen into the bowl to make sauce.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients shown $on the upper screen into $the bowl to make stock.",
      "Add the ingredients shown on upper screen into the bowl to make stock.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Add the ingredients shown $on the upper screen into $the bowl to make sauce.",
      "Add the ingredients shown on upper screen into the bowl to make sauce.", "0", "0", "0"}},
    {{"Add the ingredients into $the bowl as shown on $the upper screen.",
      "Add the ingredients into $the bowl as shown on $the upper screen.", "0", "0", "0"}},
    {{"Touch the pieces of $potato to mash them.", "Touch pieces of potato and mash all of them.", "0", "0", "0"}},
    {{"Move the radish left and $right to grate it. Tap $the box to shake shavings $off of the grater.",
      "Move radish left and right $to grate it. Tap the box $to shake shavings off of $the grater.", "0", "0", "0"}},
    {{"Move the ginger left and $right to grate it. Tap $the box to shake shavings $off of the grater.",
      "Move ginger left and right $to grate it. Tap the box $to shake shavings off of $the grater.", "0", "0", "0"}},
    {{"Turn the ingredients left $and right to coat with $starch.",
      "Turn the ingredients left and right to coat with starch.", "0", "0", "0"}},
    {{"Turn the ingredients left $and right to coat with $flour.",
      "Turn the ingredients left and right to coat with flour.", "0", "0", "0"}},
    {{"Turn the ingredients left $and right to coat with $flour.",
      "Turn the ingredients left and right to coat with flour.", "0", "0", "0"}},
    {{"Turn the ingredients left $and right to coat with $flour.",
      "Turn the ingredients left and right to coat with flour.", "0", "0", "0"}},
    {{"Turn the ingredients left $and right to batter.", "Turn the ingredients left and right to batter.", "0", "0",
      "0"}},
    {{"Turn the ingredients left $and right to batter.", "Turn the ingredients left and right to batter.", "0", "0",
      "0"}},
    {{"Turn the ingredients left $and right to coat with $flour.",
      "Turn the ingredients left and right to coat with flour.", "0", "0", "0"}},
    {{"Toss the ingredients in $hands to make shape.", "Toss the ingredients in hands to make shape.", "0", "0", "0"}},
    {{"Toss the ingredients in $hands to make shape.", "Toss the ingredients in hands to make shape.", "0", "0", "0"}},
    {{"Draw a picture with $ketchup and when done $touch (Finish).",
      "Draw a picture with ketchup and when done touch (Finish).", "0", "0", "0"}},
    {{"Draw a picture with $ketchup and when done $touch (Finish).",
      "Draw a picture with ketchup and when done touch (Finish).", "0", "0", "0"}},
    {{"Draw a picture with sauce $and when done touch $(Finish).",
      "Draw a picture with sauce and when done touch (Finish).", "0", "0", "0"}},
    {{"Spread pizza sauce and $when done touch (Finish).", "Spread pizza sauce and when done touch (Finish).", "0", "0",
      "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Follow the line to knead $until the meter becomes $full.",
      "Follow the line to knead until the meter becomes full.", "0", "0", "0"}},
    {{"Touch the switch to fill $rice in the cup. Then $pour it in the jar up to $the line.",
      "Touch the switch to fill $rice in the cup. Then $pour it in the jar up to $the line.", "0", "0", "0"}},
    {{"Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.",
      "Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.", "0", "0", "0"}},
    {{"Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.",
      "Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.", "0", "0", "0"}},
    {{"Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.",
      "Touch the knob to fill $water in the cup. Then $pour it in the pot up to $the line.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.",
      "Touch the icon to place $it on the cutting board. $Follow the dotted line $to cut.", "0", "0", "0"}},
    {{"Pull the leaves following $the arrow to tear. Be $careful not to pull $too hard.",
      "Pull the leaves following $the arrow to tear. Be $careful not to pull $too hard.", "0", "0", "0"}},
    {{"Pull the leaves following $the arrow to tear. Be $careful not to pull $too hard.",
      "Pull the leaves following $the arrow to tear. Be $careful not to pull $too hard.", "0", "0", "0"}},
    {{"Tap the egg to crack it $open and drop into the $bowl. Be careful not to $tap it too hard!",
      "Tap the egg to crack it $open and drop into the $bowl. Be careful not to $tap it too hard!", "0", "0", "0"}},
    {{"Set the cooking time for $the rice.", "Set the cooking time for the rice.", "0", "0", "0"}},
    {{"Set the cooking time for $the rice.", "Set the cooking time for the rice.", "0", "0", "0"}},
    {{"Set the cooking time for $the rice.", "Set the cooking time for the rice.", "0", "0", "0"}},
    {{"Set the cooking time for $the rice cakes.", "Set the cooking time for $the rice cakes.", "0", "0", "0"}},
    {{"Set the baking time for $the gratin.", "Set the baking time for the gratin.", "0", "0", "0"}},
    {{"Set the baking time for $the rice gratin.", "Set the baking time for the doria.", "0", "0", "0"}},
    {{"Set the baking time for $the pie.", "Set the baking time for the pie.", "0", "0", "0"}},
    {{"Move the butter around $to coat the frying pan $evenly as it melts.",
      "Move the butter around $to coat the frying pan $evenly as it melts.", "0", "0", "0"}},
    {{"Move the lard around to $coat the frying pan $evenly as it melts.",
      "Move the lard around to $coat the frying pan $evenly as it melts.", "0", "0", "0"}},
    {{"Move the butter around to $coat the pot evenly as $it melts.",
      "Move the butter around to $coat the pot evenly as $it melts.", "0", "0", "0"}},
    {{"Touch the knife quickly $to chop the onion.", "Touch the knife quickly to chop the onion.", "0", "0", "0"}},
    {{"Touch the knife quickly $to slice the green onion.", "Touch the knife quickly to slice the green onion.", "0",
      "0", "0"}},
    {{"Touch the knife quickly $to thinly slice the carrot.", "Touch the knife quickly to thinly slice the carrot.",
      "0", "0", "0"}},
    {{"Touch the knife quickly $to chop the cabbage.", "Touch the knife quickly to chop the cabbage.", "0", "0", "0"}},
    {{"Touch the knife quickly $to chop the shrimp.", "Touch the knife quickly $to chop the shrimp.", "0", "0", "0"}},
    {{"Touch the knife quickly $to thinly slice the green $pepper.",
      "Touch the knife quickly $to thinly slice the green $pepper.", "0", "0", "0"}},
    {{"Touch the knife quickly to $thinly slice the onion.", "Touch the knife quickly to thinly slice the onion.", "0",
      "0", "0"}},
    {{"Touch the knife quickly to $chop the scallion.", "Touch the knife quickly to chop the scallion.", "0", "0",
      "0"}},
    {{"Touch the knife quickly to $chop the bamboo shoot.", "Touch the knife quickly to chop the bamboo shoot.", "0",
      "0", "0"}},
    {{"Touch the knife quickly to $thinly slice the soba.", "Touch the knife quickly to thinly slice the soba.", "0",
      "0", "0"}},
    {{"Touch the knife quickly to $chop the garlic.", "Touch the knife quickly to chop the garlic.", "0", "0", "0"}},
    {{"Touch the knife quickly to $thinly slice the radish.", "Touch the knife quickly to thinly slice the radish.",
      "0", "0", "0"}},
    {{"Touch the knife quickly $to thinly slice the shiitake $mushroom.",
      "Touch the knife quickly $to thinly slice the shiitake $mushroom.", "0", "0", "0"}},
    {{"Touch the knife quickly to $thinly slice the cucumber.", "Touch the knife quickly to thinly slice the cucumber.",
      "0", "0", "0"}},
    {{"Touch the knife quickly to $thinly slice the bamboo $shoot.",
      "Touch the knife quickly to thinly slice the bamboo shoot.", "0", "0", "0"}},
    {{"Follow the dotted line to $slice.", "Follow the dotted line to $slice.", "0", "0", "0"}},
    {{"Follow the dotted line to $slice.", "Follow the dotted line to $slice.", "0", "0", "0"}},
    {{"Follow the dotted line to $slice.", "Follow the dotted line to $slice.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Stir left and right inside $the bowl to beat the $egg. Be careful not to $whip it.",
      "Stir left and right inside $the bowl to beat the $egg. Be careful not to $whip it.", "0", "0", "0"}},
    {{"Pan-fry according to the $directions.", "Pan-fry according to the directions.", "0", "0", "0"}},
    {{"Pull off the tentacles and $cut the squid.", "Pull off the tentacles and $cut the squid.", "0", "0", "0"}},
    {{"Touch the cabbage leaf $to place it down. Then fill $it with the stuffing and $roll it.",
      "Touch the cabbage leaf $to place it down. Then fill $it with the stuffing and $roll it.", "0", "0", "0"}},
    {{"Move the peeler up and $down to peel.", "Move the peeler up and down to peel.", "0", "0", "0"}},
    {{"Move the peeler up and $down to peel.", "Move the peeler up and down to peel.", "0", "0", "0"}},
    {{"Put items in the steamer, $cover with a cloth, $close the lid, and turn the $switch on to steam.",
      "Put items in the steamer, $cover with a cloth, $close the lid, and turn the $switch on to steam.", "0", "0",
      "0"}},
    {{"Put items in the steamer, $cover with a cloth, $close the lid, and turn the $switch on to steam.",
      "Put items in the steamer, $cover with a cloth, $close the lid, and turn the $switch on to steam.", "0", "0",
      "0"}},
    {{"Tilt the pot to pour and $separate the stock. $Be careful not to tilt $too much.",
      "Tilt the pot to pour and $separate the stock. $Be careful not to tilt $too much.", "0", "0", "0"}},
    {{"Tilt the pot to pour and $separate the stock. $Be careful not to tilt $too much.",
      "Tilt the pot to pour and $separate the stock. $Be careful not to tilt $too much.", "0", "0", "0"}},
    {{"Follow the example and $place on the stick.", "Follow the example and place on the stick.", "0", "0", "0"}},
    {{"Follow the example and $place on the stick.", "Follow the example and place on the stick.", "0", "0", "0"}},
    {{"Touch the fan to control $the fire. When smoke $appears, touch the chicken $kebab before it burns.",
      "Touch the fan to control $the fire. When smoke $appears, touch the chicken $kebab before it burns.", "0", "0",
      "0"}},
    {{"Touch the fan to control $the fire. When smoke $appears, touch the $mackerel before it burns.",
      "Touch the fan to control $the fire. When smoke $appears, touch the $mackerel before it burns.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to cook $without burning. When it $is done, place on rice.",
      "Move the handle of the $pan up and down to cook $without burning. When it $is done, place on rice.", "0", "0",
      "0"}},
    {{"Move the handle of the $pan up and down to cook $without burning. When it $is done, place on rice.",
      "Move the handle of the $pan up and down to cook $without burning. When it $is done, place on rice.", "0", "0",
      "0"}},
    {{"When foam appears, circle $it to remove.", "When foam appears, circle it to remove.", "0", "0", "0"}},
    {{"Touch the egg to crack $the shell and peel it away!", "Touch the egg to crack $the shell and peel it away!", "0",
      "0", "0"}},
    {{"Tilt the pot to pour the $pasta. To prevent spilling, $be careful not to tilt the $pot too much.",
      "Tilt the pot to pour the $pasta. To prevent spilling, $be careful not to tilt the $pot too much.", "0", "0",
      "0"}},
    {{"Tilt the pot to pour the $soba. To prevent spilling, $be careful not to tilt the $pot too much.",
      "Tilt the pot to pour the $soba. To prevent spilling, $be careful not to tilt the $pot too much.", "0", "0",
      "0"}},
    {{"Tilt the pot to pour the $udon. To prevent spilling, $be careful not to tilt the $pot too much.",
      "Tilt the pot to pour the $udon. To prevent spilling, $be careful not to tilt the $pot too much.", "0", "0",
      "0"}},
    {{"Tilt the pot to pour the $tofu. To prevent spilling, $be careful not to tilt $the pot too much.",
      "Tilt pot to pour the tofu. $To prevent spilling, be $careful not to tilt the $pot too much.", "0", "0", "0"}},
    {{"Circle portions of the meat $on the scale to remove $them and adjust to the $weight indicated.",
      "Circle portions of the meat $on the scale to remove $them and adjust to the $weight indicated.", "0", "0", "0"}},
    {{"Circle portions of the meat $on the scale to remove $them and adjust to the $weight indicated.",
      "Circle portions of the meat $on the scale to remove $them and adjust to the $weight indicated.", "0", "0", "0"}},
    {{"Peel the boiled potatoes $quickly before you burn $yourself!",
      "Peel the boiled potatoes $quickly before you burn $yourself", "0", "0", "0"}},
    {{"Pass the contents of the $egg from one half of the $shell to the other without $dropping the yolk.",
      "Pass the contents of the $egg from one half of the $shell to the other without $dropping the yolk.", "0", "0",
      "0"}},
    {{"Touch a wrap to place it $down and then fill it with $meat. Follow the arrow to $fold a dumpling.",
      "Touch a wrap to place it $down and then fill it with $meat. Follow the arrow to $fold a dumpling.", "0", "0",
      "0"}},
    {{"Touch the crust to place it $down and then fill it with $meat. Follow the arrow to $fold the pie.",
      "Touch the crust to place it $down and then fill it with $meat. Follow the arrow to $fold the pie.", "0", "0",
      "0"}},
    {{"Touch the wrap to place it $down and then fill it with $meat. Follow the arrow to $fold the wonton.",
      "Touch the wrap to place it $down and then fill it with $meat. Follow the arrow to $fold the wonton.", "0", "0",
      "0"}},
    {{"Touch a wrap to place it $down and then fill it with $meat. Follow the arrow to $fold a dumpling.",
      "Touch a wrap to place it $down and then fill it with $meat. Follow the arrow to $fold a dumpling.", "0", "0",
      "0"}},
    {{"Put the amount ordered $into the frying pan and $turn the switch on to fry.",
      "Put the amount ordered $into the frying pan and $turn the switch on to fry.", "0", "0", "0"}},
    {{"Put the amount ordered $into the frying pan and $turn the switch on to fry.",
      "Put the amount ordered $into the frying pan and $turn the switch on to fry.", "0", "0", "0"}},
    {{"Move the head up and $down to remove it. Pull $the legs and shell to peel.",
      "Move the head up and $down to remove it. Pull $the legs and shell to peel.", "0", "0", "0"}},
    {{"Move the legs up and down $to remove the crab meat $from the shell.",
      "Move the legs up and down $to remove the crab meat $from the shell.", "0", "0", "0"}},
    {{"Move bean sprout roots $left and right to remove $them. Do not pull too hard.",
      "Move bean sprout roots $left and right to remove $them. Do not pull too hard.", "0", "0", "0"}},
    {{"Remember from the $example where to cut to $remove the tendon from $the meat.",
      "Remember from the $example where to cut to $remove the tendon from $the meat.", "0", "0", "0"}},
    {{"Remember from the $example where to cut to $remove the tendon from $the meat.",
      "Remember from the $example where to cut to $remove the tendon from $the meat.", "0", "0", "0"}},
    {{"Tenderize the meat until $the meter becomes full!", "Tenderize the meat until the meter becomes full!", "0", "0",
      "0"}},
    {{"Add flavoring until the $meter becomes full.", "Add flavoring until the meter becomes full.", "0", "0", "0"}},
    {{"Add flavoring until the $meter becomes full.", "Add flavoring until the meter becomes full.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat them in bread $crumbs.",
      "Tap and roll the ingredients $to coat them in bread $crumbs.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Tap and roll the ingredients $to coat with flour and egg.",
      "Tap and roll the ingredients $to coat with flour and egg.", "0", "0", "0"}},
    {{"Touch the wrap to place it $down and then fill it. $Follow the arrow to fold $the spring roll.",
      "Touch the wrap to place it $down and then fill it. $Follow the arrow to fold $the spring roll.", "0", "0", "0"}},
    {{"Touch the meat in the $bowl to place it in your $hand. Roll it to shape into $a meatball.",
      "Touch the meat in the $bowl to place it in your $hand. Roll it to shape into $a meatball.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Continue frying the meat. $While tossing the $ingredients in the pan add $wine and tomato puree.",
      "Continue frying the meat. $While tossing the i$ngredients in the pan add $wine and tomato puree.", "0", "0",
      "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Move the handle of the $pan up and down to toss $ingredients and fry $without burning.",
      "Move the handle of the $pan up and down to toss $ingredients and fry $without burning.", "0", "0", "0"}},
    {{"Follow the dotted line to $cut the onion in half.", "Follow the dotted line to cut the onion in half.", "0", "0",
      "0"}},
    {{"Move the roller pin $up/down and left/right to $flatten out the dough $staying within the frame.",
      "Move the roller pin up/down and left/right to flatten out the dough staying within the frame.", "0", "0", "0"}},
    {{"Move the roller pin $up/down and left/right to $flatten out the dough $staying within the frame.",
      "Move the roller pin up/down and left/right to flatten out the dough staying within the frame.", "0", "0", "0"}},
    {{"Move the roller pin $up/down and left/right to $flatten out the dough $staying within the frame.",
      "Move the roller pin up/down and left/right to flatten out the dough staying within the frame.", "0", "0", "0"}},
    {{"Add whichever toppings $you like. When done,$ touch (Finish).",
      "Add whichever toppings $you like. When done,$ touch (Finish).", "0", "0", "0"}},
    {{"Add whichever toppings $you like. When done,$ touch (Finish).",
      "Add whichever toppings $you like. When done,$ touch (Finish).", "0", "0", "0"}},
    {{"Add whichever toppings $you like. When done,$ touch (Finish).",
      "Add whichever toppings $you like. When done,$ touch (Finish).", "0", "0", "0"}},
    {{"Touch the dough to cut $out shapes. Be careful $not to tear them.",
      "Touch the dough to cut $out shapes. Be careful $not to tear them.", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Arrange food on the plate $as you like. When done, $touch (Finish).",
      "Arrange food on the plate $as you like. When done, $touch (Finish).", "0", "0", "0"}},
    {{"Circle the portion of meat $to stuff in the green $pepper. Don't put too $much.",
      "Circle the portion of meat $to stuff in the green $pepper. Don't put too $much.", "0", "0", "0"}},
    {{"Circle the portion of rice $to stuff in the sweet $tofu wrap. $Don't put too much.",
      "Circle the portion of rice $to stuff in the sweet $tofu wrap. $Don't put too much.", "0", "0", "0"}},
    {{"Circle the filling to stuff in $the wrap, shape it, and $then add the garnish. $Don't put too much.",
      "Circle the filling to stuff in $the wrap, shape it, and $then add the garnish. $Don't put too much.", "0", "0",
      "0"}},
    {{"Touch pot to pour hot $water into the cup. Be $careful not to pour too $much.",
      "Touch pot to pour hot $water into the cup. Be $careful not to pour too $much.", "0", "0", "0"}},
    {{"Touch the rice to pound $it with the wooden mallet. $Be careful you don't hit $your hand!",
      "Touch the rice to pound $it with the wooden mallet. $Be careful you don't hit $your hand!", "0", "0", "0"}},
    {{"Choose a filling to put $inside the rice ball. Then $follow the arrows to $shape it and wrap it.",
      "Choose a filling to put $inside the rice ball. Then $follow the arrows to $shape it and wrap it.", "0", "0",
      "0"}},
    {{"Pour batter in the cooker $and then drop in octopus $bits. Circle to turn them $over when ready.",
      "Pour batter in the cooker $and then drop in octopus $bits. Circle to turn them $over when ready.", "0", "0",
      "0"}},
    {{"Blow into the microphone $to move the fan and $follow the arrow to make $sushi rice.",
      "Blow into the microphone $to move the fan and $follow the arrow to make $sushi rice.", "0", "0", "0"}},
    {{"Freely put fixings in $between two slices of $bread to make a sandwich. $When done, touch (Finish).",
      "Freely put fixings in $between two slices of $bread to make a sandwich. $When done, touch (Finish).", "0", "0",
      "0"}},
    {{"Touch seaweed, rice, then $filling of your choice and $follow the arrow to make $hand-rolled sushi.",
      "Touch seaweed, rice, then filling of your choice and follow the arrow to make hand-rolled sushi.", "0", "0",
      "0"}},
};

struct LanguageStrings gSingleStepTexts[28] = {
    {{"Move the knife and cut!\n\tAs you advance it becomes\n\tmore difficult!",
      "Move the knife and cut!  As you advance it becomes more difficult!", "blank", "blank", "blank"}},
    {{"Cook according to the \n\tdirections!\n\tAs you advance it becomes\n\tmore difficult!",
      "Cook according to the directions!  As you advance it becomes more difficult!", "blank", "blank", "blank"}},
    {{"Stew according to the \n\tdirections!\n\tAs you advance it becomes\n\tmore difficult!",
      "Stew according to the directions!  As you advance it becomes more difficult!", "blank", "blank", "blank"}},
    {{"Move left and right to \n\tgrate!\n\tAs you advance it becomes\n\tmore difficult!",
      "Move left and right to grate!  As you advance it becomes more difficult!", "blank", "blank", "blank"}},
    {{"Toss in hands to shape! \n\tHow many can you make \n\twithin the time limit?",
      "Toss in hands to shape! How many can you make within the time limit?", "blank", "blank", "blank"}},
    {{"Tap an egg to crack it \n\topen and drop in the bowl. \n\tHow many can you crack \n\twithin the time limit?",
      "Crack an egg on the bowl! How many can you crack within the time limit?", "blank", "blank", "blank"}},
    {{"Touch the knife to chop! \n\tAs you advance it becomes \n\tmore difficult!",
      "Touch the knife to chop! \n\tAs you advance it becomes \n\tmore difficult!", "blank", "blank", "blank"}},
    {{"Stuff then roll the \n\tcabbage! How many can you \n\tmake within the \n\ttime limit?",
      "Stuff then roll the \n\tcabbage! How many can you \n\tmake within the \n\ttime limit?", "blank", "blank",
      "blank"}},
    {{"Move the peeler up and \n\tdown to peel! How many \n\tcan you peel within the \n\ttime limit?",
      "Move the peeler up and \n\tdown to peel! How many \n\tcan you peel within the \n\ttime limit?", "blank", "blank",
      "blank"}},
    {{"Follow the example to \n\tplace on the sticks! \n\tHow many can you make \n\twithin the time limit?",
      "Follow the example to place on the sticks! How many can you make within the time limit?", "blank", "blank",
      "blank"}},
    {{"Touch the fan to grill \n\tchicken kebabs! How many \n\tcan you make within the \n\ttime limit?",
      "Touch the fan to grill \n\tchicken kebabs! How many \n\tcan you make within the \n\ttime limit?", "blank",
      "blank", "blank"}},
    {{"When foam appears circle \n\tit to remove! \n\tAs you advance it becomes\n\tmore difficult!",
      "When foam appears circle it to remove! As you advance it becomes more difficult!", "blank", "blank", "blank"}},
    {{"Touch the egg to crack \n\tthe shell and peel it \n\taway! How many can you \n\tpeel within the time limit?",
      "Touch the egg to crack \n\tthe shell and peel it \n\taway! How many can you \n\tpeel within the time limit?",
      "blank", "blank", "blank"}},
    {{"Circle the meat to adjust \n\tthe weight on the scale! \n\tAs you advance it becomes \n\tmore difficult!",
      "Circle the meat to adjust \n\tthe weight on the scale! \n\tAs you advance it becomes \n\tmore difficult!",
      "blank", "blank", "blank"}},
    {{"Peel the boiled potatoes \n\tbefore you burn yourself! \n\tAs you advance it becomes \n\tmore difficult!",
      "Peel the boiled potatoes \n\tbefore you burn yourself! \n\tAs you advance it becomes \n\tmore difficult!",
      "blank", "blank", "blank"}},
    {{"Cook the amount as \n\tordered! Can you make it \n\twithout making mistakes?",
      "Cook the amount as \n\tordered! Can you make it \n\twithout making mistakes?", "blank", "blank", "blank"}},
    {{"Pull the shell to peel \n\tthe shrimp! \n\tHow many can you peel \n\twithin the time limit?",
      "Pull the shell to peel the shrimp! How many can you peel within the time limit?", "blank", "blank", "blank"}},
    {{"Remember where the \n\ttendons are and remove \n\tthem! As you advance \n\tit becomes more difficult!",
      "Remember where the tendons \n\tare and remove them! \n\tAs you advance it becomes \n\tmore difficult!", "blank",
      "blank", "blank"}},
    {{"Tenderize the meat until \n\tthe meter becomes full! \n\tAs you advance it becomes \n\tmore difficult!",
      "Tenderize the meat until \n\tthe meter becomes full! \n\tAs you advance it becomes \n\tmore difficult!", "blank",
      "blank", "blank"}},
    {{"Roll the meat into balls! \n\tHow many can you make \n\twithin the time limit?",
      "Roll the meat into balls! \n\tHow many can you make \n\twithin the time limit?", "blank", "blank", "blank"}},
    {{"Pound the rice quickly \n\twithout hurting your hand! \n\tAs you advance it becomes \n\tmore difficult!",
      "Pound the rice quickly \n\twithout hurting your hand! \n\tAs you advance it becomes \n\tmore difficult!",
      "blank", "blank", "blank"}},
    {{"Make the rice ball by \n\tfollowing the arrow! How \n\tmany can you make within \n\tthe time limit?",
      "Make the rice ball by \n\tfollowing the arrow! How \n\tmany can you make within \n\tthe time limit?", "blank",
      "blank", "blank"}},
    {{"Blow into the microphone \n\tto move fan! As you \n\tadvance it becomes more \n\tdifficult!",
      "Blow into the microphone \n\tto move fan! As you \n\tadvance it becomes more \n\tdifficult!", "blank", "blank",
      "blank"}},
    {{"Pull the leaves to tear! \n\tAs you advance it becomes\n\tmore diffucult!",
      "Pull the leaves to tear! As you advance it becomes more diffucult!", "blank", "blank", "blank"}},
    {{"Separate the egg whites \n\twithout dropping the yolk! \n\tAs you advance it becomes \n\tmore difficult!",
      "Separate the egg whites \n\twithout dropping the yolk! \n\tAs you advance it becomes \n\tmore difficult!",
      "blank", "blank", "blank"}},
    {{"Follow the directions to \n\tmake dumplings! How many \n\tcan you make within the \n\ttime limit?",
      "Follow the directions to \n\tmake dumplings! How many \n\tcan you make within the \n\ttime limit?", "blank",
      "blank", "blank"}},
    {{"Tap then roll to coat in \n\tbread crumbs! How many \n\tcan you make within the \n\ttime limit?",
      "Tap then roll to coat in \n\tbread crumbs! How many can \n\tyou make within the \n\ttime limit?", "blank",
      "blank", "blank"}},
    {{"Add to the bowl what you \n\tsee on upper screen! \n\tAs you advance it becomes \n\tmore difficult!",
      "Add to the bowl what you \n\tsee on upper screen! \n\tAs you advance it becomes \n\tmore difficult!", "blank",
      "blank", "blank"}},
};

struct CookingState gCooking;
s32 gNewRecipeId;
void (*gCookingNextScene)();
s32 gStepTitleUnused;
struct PauseTextSlots gPauseTextSlots;

void AdvanceCooking(void) {
    void (**nextScene)();
    struct CookingState *cooking;
    s32 i;
    s32 added;
    struct Recipe *baseRecipe;

    nextScene = GetCurrentTask();
    cooking = GetCooking();
    gCookingNextScene = StepSelectInit;
    if (cooking->mStarted == FALSE) {
        if (cooking->mCookMode == COOK_MODE_RECIPE || cooking->mCookMode == COOK_MODE_PRACTICE ||
            cooking->mCookMode == COOK_MODE_MIX) {
            if (cooking->mCookMode == COOK_MODE_MIX) {
                cooking->mBaseRecipeId = cooking->mRecipeId;
                cooking->mRecipeId = cooking->mMixRecipeId;
            }
            cooking->mRecipe = GetRecipe(cooking->mRecipeId);
            cooking->mRecipeStepCount = cooking->mStepCount = 0;
            for (i = 0; cooking->mRecipe->mStepIds[i] != 0; i++) {
                cooking->mRecipeStepCount++;
                if (cooking->mRecipe->mStepIds[i] < 0x128) {
                    cooking->mSteps[cooking->mStepIndex + cooking->mStepCount].mStepId = cooking->mRecipe->mStepIds[i];
                    cooking->mStepCount++;
                }
            }
            if (cooking->mCookMode == COOK_MODE_MIX) {
                baseRecipe = GetRecipe(cooking->mBaseRecipeId);
                for (i = 0, added = 0; baseRecipe->mStepIds[i] != 0; i++) {
                    if (baseRecipe->mStepIds[i] < 0x128 && IsStepKeptInMix(0, baseRecipe->mStepIds[i]) != FALSE) {
                        cooking->mSteps[cooking->mStepCount].mStepId = baseRecipe->mStepIds[i];
                        added++;
                        cooking->mStepCount++;
                    }
                }
            }
            RefreshCurrentStep();
            cooking->mStarted = TRUE;
        } else if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mSteps[cooking->mStepIndex].mStepId = cooking->mStepId;
            RefreshCurrentStep();
            gCookingNextScene = cooking->mStepInfo->mSceneFunc;
            StopMusic();
            cooking->mStarted = TRUE;
            cooking->mStepStatus = STEP_STATUS_PLAYING;
        }
    } else if (cooking->mCookMode == COOK_MODE_RECIPE || cooking->mCookMode == COOK_MODE_MIX) {
        cooking->mRecipeStepIndex++;
        cooking->mStepIndex++;
        if (cooking->mCookMode == COOK_MODE_MIX) {
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] > RECIPE_CHANGE_ID_BASE) {
                cooking->mRecipeStepIndex++;
            }
            if (IsStepKeptInMix(cooking->mRecipeStepIndex, 0) == FALSE) {
                cooking->mRecipeStepIndex++;
            }
        }
        if (cooking->mRecipeStepIndex != 0) {
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] == 0) {
                if (cooking->mCookMode == COOK_MODE_MIX) {
                    if (cooking->mRecipeId == cooking->mMixRecipeId) {
                        cooking->mRecipeId = cooking->mBaseRecipeId;
                        cooking->mRecipe = GetRecipe(cooking->mRecipeId);
                        cooking->mRecipeStepIndex = 0;
                        cooking->mStepCount = cooking->mStepIndex;
                        added = 0;
                        for (i = cooking->mRecipeStepIndex; cooking->mRecipe->mStepIds[i] != 0; i++) {
                            cooking->mSteps[cooking->mStepIndex + added].mStepId = 0;
                            added++;
                        }
                        added = 0;
                        for (i = cooking->mRecipeStepIndex; cooking->mRecipe->mStepIds[i] != 0; i++) {
                            if (cooking->mRecipe->mStepIds[i] < 0x128 && IsStepKeptInMix(i, 0) != FALSE) {
                                cooking->mSteps[cooking->mStepIndex + added].mStepId = cooking->mRecipe->mStepIds[i];
                                added++;
                                cooking->mStepCount++;
                            }
                        }
                        RefreshCurrentStep();
                    } else {
                        RecordRecipeScore(ComputeRecipeScore());
                        gCookingNextScene = ResultInit;
                    }
                } else {
                    UnlockRecipes();
                    UnlockSingleSteps();
                    RecordRecipeScore(ComputeRecipeScore());
                    gCookingNextScene = ResultInit;
                }
            } else {
                RefreshCurrentStep();
            }
        }
    } else if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageIndex++;
        if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
            gCookingNextScene = InitSingleStepMenu;
        } else {
            gCookingNextScene = StageMessageInit;
            cooking->mStepStatus = STEP_STATUS_PLAYING;
        }
    }
    *nextScene = gCookingNextScene;
    SetIntroPlaying(TRUE);
}

s32 RefreshCurrentStep(void) {
    struct CookingState *cooking;
    s32 mode;
    s32 changeIndex;
    s32 entry;

    cooking = GetCooking();
    cooking->mStepId = cooking->mSteps[cooking->mStepIndex].mStepId;
    cooking->mStepInfo = GetStepInfo(cooking->mStepId);
    cooking->mStepVariant = cooking->mStepInfo->mVariant;
    mode = cooking->mCookMode;
    if (mode != COOK_MODE_RECIPE) {
        return mode;
    }
    changeIndex = RECIPE_CHANGE_ID_BASE;
    entry = cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex];
    if (entry > changeIndex) {
        changeIndex = entry - RECIPE_CHANGE_ID_BASE;
        cooking->mRecipeChangeIndex = changeIndex;
    }
    return changeIndex;
}

s32 PrintStepTitle(void *files) {
    struct CookingState *cooking;
    struct TextParams *params;
    s32 slot;

    cooking = GetCooking();
    if (!cooking->mStepInfo) {
        return -1;
    }
    gStepTitleUnused = 0;
    params = SetupTextParams(0xb);
    params->mString = cooking->mStepInfo->mTitle;
    slot = CreateTextFromTable(0xb, files);
    ResetTextModeAndAddFlags(params->mPictureKind, slot, PICTURE_KEEP_LOOK);
    return slot;
}

void ShowPauseTexts(void) {
    struct CookingState *cooking;
    struct PictureFiles *fontFiles;
    struct TextParams *singleHeadingParams;
    s32 singleHeadingSlot;
    struct TextParams *singleTextParams;
    s32 singleTextSlot;
    struct TextParams *headingParams;
    s32 headingSlot;
    struct TextParams *instructionParams;
    s32 instructionSlot;

    cooking = GetCooking();
    fontFiles = GetFontFiles(PICTURE_TARGET_SUB);
    if (!cooking->mStepInfo) {
        return;
    }
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        gPauseTextSlots.mInstructionSlot = 0;
        gPauseTextSlots.mHeadingSlot = 0;
        singleHeadingParams = SetupTextParams(0xd);
        singleHeadingSlot = CreateTextFromTable(0xd, fontFiles);
        gPauseTextSlots.mHeadingSlot = singleHeadingSlot;
        ResetTextModeAndAddFlags(singleHeadingParams->mPictureKind, singleHeadingSlot, PICTURE_KEEP_LOOK);
        singleTextParams = SetupTextParams(0xe);
        singleTextParams->mString = GetSingleStepByStepId(cooking->mStepId)->mText;
        singleTextSlot = CreateTextFromTable(0xe, fontFiles);
        gPauseTextSlots.mInstructionSlot = singleTextSlot;
        ResetTextModeAndAddFlags(singleTextParams->mPictureKind, singleTextSlot, PICTURE_KEEP_LOOK);
        return;
    }
    gPauseTextSlots.mInstructionSlot = 0;
    gPauseTextSlots.mHeadingSlot = 0;
    headingParams = SetupTextParams(0xd);
    headingSlot = CreateTextFromTable(0xd, fontFiles);
    gPauseTextSlots.mHeadingSlot = headingSlot;
    ResetTextModeAndAddFlags(headingParams->mPictureKind, headingSlot, PICTURE_KEEP_LOOK);
    instructionParams = SetupTextParams(0xe);
    instructionParams->mString = cooking->mStepInfo->mInstructions;
    instructionSlot = CreateTextFromTable(0xe, fontFiles);
    gPauseTextSlots.mInstructionSlot = instructionSlot;
    ResetTextModeAndAddFlags(instructionParams->mPictureKind, instructionSlot, PICTURE_KEEP_LOOK);
}

void HidePauseTexts(void) {
    DeleteText(SetupTextParams(0xd)->mPictureKind, gPauseTextSlots.mHeadingSlot);
    DeleteText(SetupTextParams(0xe)->mPictureKind, gPauseTextSlots.mInstructionSlot);
}

void RecordStepResult(s32 result) {
    struct CookingState *cooking;
    struct SingleStepRecord *records;
    s32 singleIndex;
    struct SingleStep *singleStep;
    struct SingleStepRecord *record;
    s32 recordBase;
    s32 stage;
    s32 recordAddress;
    s32 pointBase;
    s32 points;
    s32 pointAddress;
    s32 goalIndex;
    s32 recordIndex;
    s32 goalRecordIndex;

    cooking = GetCooking();
    cooking->mStepStatus = STEP_STATUS_SCORED;
    if (cooking->mStepInfo == NULL) {
        return;
    }
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
            cooking->mGoalWithoutRecord = FALSE;
            records = (GetSaveData())->mSingleSteps;
            singleIndex = GetSingleStepIndex(cooking->mSteps[cooking->mStepIndex].mStepId);
            singleStep = GetSingleStep(singleIndex);
            record = &records[singleIndex];
            record->mPlayed = TRUE;
            if (singleStep->mRecordKind == 0) {
                if (cooking->mStage.mOutcome == STAGE_OUTCOME_CLEARED) {
                    cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_GOOD;
                    record->mRecord = cooking->mStage.mStageIndex + 1;
                } else {
                    recordBase = (s32) &records->mRecord;
                    stage = cooking->mStage.mStageIndex;
                    recordAddress = recordBase + singleIndex * 3;
                    if (*(s8 *) ((u8 *) recordBase + singleIndex * 3) < stage) {
                        *((u8 *) recordAddress) = stage;
                        cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_FAIR;
                    } else {
                        cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_POOR;
                    }
                }
            } else {
                pointBase = (s32) &records->mRecord;
                cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_POOR;
                points = (s8) cooking->mStage.mPoints;
                pointAddress = pointBase + singleIndex * 3;
                if (*(s8 *) ((u8 *) pointBase + singleIndex * 3) < points) {
                    *((u8 *) pointAddress) = points;
                    recordIndex = cooking->mStepIndex;

                    cooking->mSteps[recordIndex].mResult--;
                    if (singleStep->mPointGoal <= (s8) cooking->mStage.mPoints) {
                        goalRecordIndex = cooking->mStepIndex;
                        cooking->mSteps[goalRecordIndex].mResult--;
                    }
                } else if (singleStep->mPointGoal <= points) {
                    goalIndex = cooking->mStepIndex;

                    cooking->mSteps[goalIndex].mResult--;
                    cooking->mGoalWithoutRecord = TRUE;
                }
            }
            AddTask(AdvanceStepResult, 0x40);
            return;
        }
        cooking->mSteps[cooking->mStepIndex].mResult = result;
        AddTask(AdvanceStepResult, 0x40);
        return;
    }
    cooking->mSteps[cooking->mStepIndex].mResult = result;
    AddTask(AdvanceStepResult, 0x40);
}

s32 GetStepStatus(void) {
    return gCooking.mStepStatus;
}

struct CookingState *GetCooking(void) {
    return &gCooking;
}

struct Recipe *GetRecipe(s32 recipeId) {
    gRecipes[recipeId].mName = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mName;
    gRecipes[recipeId].mNameQuestion = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mNameQuestion;
    gRecipes[recipeId].mAltName = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mAltName;
    return &gRecipes[recipeId];
}

char *GetMixName(s32 mixRecipeId, s32 baseRecipeId) {
    s32 mix;
    s32 base;

    for (mix = 0; gMixRecipeIds[mix] != 0; mix++) {
        if (mixRecipeId == gMixRecipeIds[mix]) {
            break;
        }
    }
    if (gMixRecipeIds[mix] == 0) {
        return gRecipeTexts[0].mLanguages[0].mName;
    }
    for (base = 0; gMixBaseRecipeIds[base] != 0; base++) {
        if (baseRecipeId == gMixBaseRecipeIds[base]) {
            break;
        }
    }
    if (gMixBaseRecipeIds[base] == 0) {
        return gRecipeTexts[0].mLanguages[0].mName;
    }
    return gMixNames[GetLanguage()][base][mix];
}

s32 *GetStarterRecipeIds(s32 first) {
    return &gStarterRecipeIds[first];
}

struct StepInfo *GetStepInfo(s32 stepId) {
    struct CookingState *cooking;
    s32 singleIndex;

    cooking = GetCooking();
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        singleIndex = GetSingleStepIndex(cooking->mSteps[cooking->mStepIndex].mStepId);
        gStepInfos[stepId].mTitle = gSingleStepTitles[singleIndex].mLanguages[GetLanguage()];
    } else {
        gStepInfos[stepId].mTitle = gStepTitles[stepId].mLanguages[GetLanguage()];
    }
    gStepInfos[stepId].mInstructions = gStepInstructions[stepId].mLanguages[GetLanguage()];
    return &gStepInfos[stepId];
}

void *GetRecipeChange(s32 index) {
    return &gRecipeChanges[index];
}

struct SingleStep *GetSingleStep(s32 index) {
    gSingleSteps[index].mText = gSingleStepTexts[index].mLanguages[GetLanguage()];
    return &gSingleSteps[index];
}

struct SingleStep *GetSingleStepByStepId(s32 stepId) {
    return GetSingleStep(GetSingleStepIndex(stepId));
}

s32 GetSingleStepIndex(s32 stepId) {
    struct SingleStep *steps;
    s32 i;

    steps = GetSingleStep(0);
    i = 0;
    if (steps[0].mRecordKind != -1) {
        do {
            if (stepId == steps[i].mStepId) {
                return i;
            }
            i++;
        } while (steps[i].mRecordKind != -1);
    }
    return 0;
}

s32 GetUnlockedRecipeCount(void) {
    s32 order;
    s32 i;
    s32 highest;
    struct SaveData *save;

    save = GetSaveData();
    highest = 0;
    i = 0;
    do {
        order = save->mRecipes[i].mUnlockOrder;
        i++;
        if (order > highest) {
            highest = order;
        }
    } while (i < 0x51);
    return highest;
}

s32 GetRecipeIdByOrder(s32 order) {
    struct SaveData *save;
    s32 recipe;

    save = (struct SaveData *) GetSaveData();
    for (recipe = 0; recipe < 0x51; recipe++) {
        if (order == save->mRecipes[recipe].mUnlockOrder) {
            return recipe;
        }
    }
    return 0;
}

s32 GetUnlockedSingleStepCount(void) {
    s32 order;
    s32 i;
    s32 highest;
    struct SaveData *save;
    s32 count;

    count = GetSingleStepCount();
    save = (struct SaveData *) GetSaveData();
    highest = 0;
    i = 0;
    if (count > 0) {
        do {
            order = save->mSingleSteps[i].mUnlockOrder;
            i++;
            if (order > highest) {
                highest = order;
            }
        } while (i < count);
    }
    return highest;
}

s32 GetSingleStepCount(void) {
    struct SingleStep *steps;
    s32 i;
    s32 count;

    steps = GetSingleStep(0);
    i = 0;
    count = 0;
    if (steps[0].mRecordKind != -1) {
        do {
            i++;
            count++;
        } while (steps[i].mRecordKind != -1);
    }
    return count;
}

s32 GetSingleStepIndexByOrder(s32 order) {
    struct SaveData *save;
    s32 i;

    save = (struct SaveData *) GetSaveData();
    i = 0;
    do {
        if (order == save->mSingleSteps[i].mUnlockOrder) {
            return i;
        }
        i++;
    } while (i < 0x1e);
    return 0;
}

BOOL SetRecipeBgFileNumber(struct BackgroundFileNames *background) {
    struct Recipe *recipe;
    char *charsName;
    char *paletteName;
    char *screenMapName;

    recipe = GetCooking()->mRecipe;
    if (!recipe) {
        return FALSE;
    }
    charsName = background->mSource.mCharsName;
    MemcpyWrapper(charsName + (StrlenWrapper(charsName) - 9), recipe->mNumber, 3);
    paletteName = background->mSource.mPaletteName;
    MemcpyWrapper(paletteName + (StrlenWrapper(paletteName) - 9), recipe->mNumber, 3);
    screenMapName = background->mSource.mScreenMapName;
    MemcpyWrapper(screenMapName + (StrlenWrapper(screenMapName) - 9), recipe->mNumber, 3);
    return TRUE;
}

s32 RecordRecipeScore(s32 score) {
    struct CookingState *cooking;
    struct SaveData *save;
    s32 mode;

    cooking = GetCooking();
    save = (struct SaveData *) GetSaveData();
    mode = cooking->mCookMode;
    if (mode == COOK_MODE_RECIPE) {
        if (save->mRecipes[cooking->mRecipeId].mBestScore < score) {
            save->mRecipes[cooking->mRecipeId].mBestScore = score;
        }
    } else if (mode == COOK_MODE_MIX) {
        cooking->mMixScore = score;
    }
    return 0;
}

s32 ComputeRecipeScore(void) {
    s32 doublePercent;
    s32 result;
    s32 i;
    s32 points;
    s32 count;
    struct CookingState *cooking;

    cooking = GetCooking();
    count = cooking->mStepCount;
    points = 0;
    i = 0;
    if (count > 0) {
        do {
            result = cooking->mSteps[i].mResult;
            i++;
            points += 2 - result;
        } while (i < count);
    }
    doublePercent = points * 0x64 / count;
    return doublePercent / 2;
}

void UnlockRecipes(void) {
    s32 order;
    struct CookingState *cooking;
    struct SaveData *save;
    s32 unlockId;

    order = GetUnlockedRecipeCount() + 1;
    cooking = GetCooking();
    save = GetSaveData();
    if (cooking->mCookMode != COOK_MODE_RECIPE) {
        return;
    }
    if (save->mRecipes[cooking->mRecipeId].mUnlockOrder == 0) {
        save->mRecipes[cooking->mRecipeId].mUnlockOrder = order;
        save->mRecipes[cooking->mRecipeId].mBestScore = -1;
    }
    order = GetUnlockedRecipeCount() + 1;
    unlockId = cooking->mRecipe->mUnlockRecipeId;
    if (unlockId == 0) {
        return;
    }
    if (save->mRecipes[unlockId].mUnlockOrder != 0) {
        return;
    }
    SetNewRecipeId(unlockId);
    save->mRecipes[cooking->mRecipe->mUnlockRecipeId].mUnlockOrder = order;
    save->mRecipes[cooking->mRecipe->mUnlockRecipeId].mBestScore = -1;
}

void UnlockSingleSteps(void) {
    s32 i;
    s32 j;
    struct CookingState *cooking;
    struct SaveData *save;
    struct SingleStep *singleSteps;
    struct StepInfo *info;

    cooking = GetCooking();
    save = GetSaveData();
    singleSteps = GetSingleStep(0);
    if (cooking->mCookMode != COOK_MODE_RECIPE) {
        return;
    }
    for (i = 0; i < cooking->mStepCount; i++) {
        info = GetStepInfo(cooking->mSteps[i].mStepId);
        for (j = 0; singleSteps[j].mRecordKind != -1; j++) {
            if (info->mGameKind == GetStepInfo(singleSteps[j].mStepId)->mGameKind) {
                if (save->mSingleSteps[j].mUnlockOrder == 0) {
                    save->mSingleSteps[j].mUnlockOrder = GetUnlockedSingleStepCount() + 1;
                }
                break;
            }
        }
    }
}

// FALSE for a step a mixed dish skips. With no step id, checks the step at position only if it is the recipe's last.
BOOL IsStepKeptInMix(s32 position, s32 stepId) {
    BOOL kept;
    struct CookingState *cooking;
    struct StepInfo *info;
    s32 i;

    kept = TRUE;
    cooking = GetCooking();
    info = GetStepInfo(cooking->mRecipe->mStepIds[position]);
    if (stepId == 0) {
        if (cooking->mRecipe->mStepIds[position + 1] != 0) {
            return kept;
        }
    } else {
        info = GetStepInfo(stepId);
    }
    for (i = 0; gMixSkippedGameKinds[i] != -1; i++) {
        if (info->mGameKind == gMixSkippedGameKinds[i]) {
            kept = FALSE;
            break;
        }
    }
    return kept;
}

static inline u16 SaveDataRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

// Clears the save and gives the starter recipes unlock orders in random order.
void ResetSaveData(void) {
    u16 usedOrders;
    s32 starterCount;
    s32 *starters;
    struct SaveData *save;
    struct SingleStep *singleSteps;
    s32 i;
    s32 order;

    usedOrders = 0;
    starters = GetStarterRecipeIds(0);
    save = (struct SaveData *) GetSaveData();
    singleSteps = GetSingleStep(0);
    MemsetWrapper(save, 0, SAVE_DATA_SIZE);
    SetSaveDataMagic();
    for (i = 0; starters[i] != 0; i++) {
    }
    starterCount = i;
    i = 0;
    while (starters[i] != 0) {
        do {
            order = SaveDataRandom(starterCount) + 1;
        } while ((usedOrders & (1 << order)) != 0);
        usedOrders |= 1 << order;
        save->mRecipes[starters[i]].mUnlockOrder = order;
        save->mRecipes[starters[i]].mBestScore = -1;
        i++;
    }
    for (i = 0; singleSteps[i].mRecordKind != -1; i++) {
        save->mSingleSteps[i].mRecord = 0;
    }
}

s32 GetNewRecipeId(void) {
    return gNewRecipeId;
}

void SetNewRecipeId(s32 recipeId) {
    gNewRecipeId = recipeId;
}
