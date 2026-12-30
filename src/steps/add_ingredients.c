#include "steps/add_ingredients.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "formatted_print_and_word_locking.h"
#include "file_path_and_open_close_commands.h"
#include "sound_capture_effect.h"
#include "system/task_and_memory_block.h"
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
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/saute.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "wireless/wireless_session.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "menu/step_select.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"

struct AddIngredientsRecipe gAddIngredientsRecipes[48] = {
    {0xe, {2, 1, 0, -1, -1, -1, -1, -1}},     {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xd, {0, 1, 2, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 3, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 5, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {6, 7, 0xa, 0xb, 0xc, -1, -1, -1}}, {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0xf, {2, 3, 4, 1, 0, -1, -1, -1}},       {0x16, {1, 5, 0, 2, 4, -1, -1, -1}},
    {0x10, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x16, {1, 2, 3, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x11, {1, 0, 2, 3, -1, -1, -1, -1}},     {0x19, {1, 2, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0x19, {3, 0, 1, 2, -1, -1, -1, -1}},
    {0x12, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x13, {0, 1, -1, -1, -1, -1, -1, -1}},
    {0xa, {8, 1, 2, 9, 0xa, 0xb, 0xc, 0xd}},  {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xb, {1, 2, 3, 9, 0xa, 0xb, -1, -1}},    {0x12, {0, 1, 2, 3, 4, -1, -1, -1}},
    {0x13, {2, 1, 0, -1, -1, -1, -1, -1}},    {0xb, {0, 8, 0xa, 0xc, 6, -1, -1, -1}},
    {0x18, {3, 2, 0, 1, -1, -1, -1, -1}},     {0xc, {1, 2, -1, -1, -1, -1, -1, -1}},
    {0xd, {7, 8, 9, -1, -1, -1, -1, -1}},     {0xb, {4, 8, 0xa, 5, 6, -1, -1, -1}},
    {0xc, {3, 4, 5, 2, -1, -1, -1, -1}},      {0xf, {5, 2, 1, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x14, {0, 1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x15, {0, 1, 2, -1, -1, -1, -1, -1}},    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x17, {0, 1, 2, 3, -1, -1, -1, -1}},     {0xe, {4, 3, 1, 0, -1, -1, -1, -1}},
    {0x16, {2, 1, 0, -1, -1, -1, -1, -1}},    {0x12, {5, 0, 1, -1, -1, -1, -1, -1}}};

struct AddIngredientsEntry gAddIngredientsTable10[14] = {
    {3, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {4, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {5, 0, {"Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs"}},
    {6, 1, {"Milk", "Milk", "Milk", "Milk", "Milk"}},
    {7, 0, {"", 0, 0, 0, 0}},
    {8, 0, {"Dark-brown miso", "Dark-brown miso", "Dark-brown miso", "Dark-brown miso", "Dark-brown miso"}},
    {9, 0, {"Cabbage", "Cabbage", "Cabbage", "Cabbage", "Cabbage"}},
    {10, 0, {"Garlic", "Garlic", "Garlic", "Garlic", "Garlic"}},
    {11, 0, {"Green onion", "Green onion", "Green onion", "Green onion", "Green onion"}},
    {12, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {13, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {14, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {15, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
    {16, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
};

struct AddIngredientsEntry gAddIngredientsTable11[13] = {
    {3, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {4, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {5, 0, {"Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs"}},
    {6, 1, {"Milk", "Milk", "Milk", "Milk", "Milk"}},
    {7, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {8, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {9, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {10, 0, {"Shrimp", "Shrimp", "Shrimp", "Shrimp", "Shrimp"}},
    {11, 0, {"Green onion", "Green onion", "Green onion", "Green onion", "Green onion"}},
    {12, 1, {"Oil", "Oil", "Oil", "Oil", "Oil"}},
    {13, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {14, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {15, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
};

struct AddIngredientsEntry gAddIngredientsTable12[6] = {
    {3, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {4, 0, {"Butter", "Butter", "Butter", "Butter", "Butter"}},
    {5, 1, {"Water", "Water", "Water", "Water", "Water"}},
    {6, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp"}},
};

struct AddIngredientsEntry gAddIngredientsTable13[10] = {
    {3, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
    {4, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {5, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {6, 1, {"Water", "Water", "Water", "Water", "Water"}},
    {7, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {8, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {9, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
    {10, 0, {"Shiitake ", "Shiitake ", "Shiitake ", "Shiitake ", "Shiitake "}},
    {11, 0, {"Green peas", "Green peas", "Green peas", "Green peas", "Green peas"}},
    {12, 0, {"Crab", "Crab", "Crab", "Crab", "Crab"}},
};

struct AddIngredientsEntry gAddIngredientsTable14[5] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {5, 0, {"Chestnut", "Chestnut", "Chestnut", "Chestnut", "Chestnut"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
};

struct AddIngredientsEntry gAddIngredientsTable15[7] = {
    {3, 1, {"Egg white", "Egg white", "Egg white", "Egg white", "Egg white"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
    {9, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
};

struct AddIngredientsEntry gAddIngredientsTable16[2] = {
    {3, 0, {"Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg"}},
    {4, 0, {"Pickle", "Pickle", "Pickle", "Pickle", "Pickle"}},
};

struct AddIngredientsEntry gAddIngredientsTable17[4] = {
    {3, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {6, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
};

struct AddIngredientsEntry gAddIngredientsTable18[6] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"}},
    {6, 0, {"Cucumber", "Cucumber", "Cucumber", "Cucumber", "Cucumber"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
};

struct AddIngredientsEntry gAddIngredientsTable19[3] = {
    {3, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
    {4, 0, {"Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast"}},
    {5, 1, {"Olive oil", "Olive oil", "Olive oil", "Olive oil", "Olive oil"}},
};

struct AddIngredientsEntry gAddIngredientsTable20[2] = {
    {3, 0, {"Flour", "Flour", "Flour", "Flour", "Flour"}},
    {4, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
};

struct AddIngredientsEntry gAddIngredientsTable21[3] = {
    {3, 0, {"Ribs", "Ribs", "Ribs", "Ribs", "Ribs"}},
    {4, 0, {"Cabbage", "Cabbage", "Cabbage", "Cabbage", "Cabbage"}},
    {5, 0, {"Shrimp", "Shrimp", "Shrimp", "Shrimp", "Shrimp"}},
};

struct AddIngredientsEntry gAddIngredientsTable22[6] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
    {5, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {6, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {7, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {8, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
};

struct AddIngredientsEntry gAddIngredientsTable23[4] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mustard", "Mustard", "Mustard", "Mustard", "Mustard"}},
    {6, 0, {"Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon"}},
};

struct AddIngredientsEntry gAddIngredientsTable24[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 0, {"Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};

struct AddIngredientsEntry gAddIngredientsTable25[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};

struct AddIngredientsEntry *gAddIngredientsTables[16] = {
    gAddIngredientsTable10, gAddIngredientsTable11, gAddIngredientsTable12, gAddIngredientsTable13,
    gAddIngredientsTable14, gAddIngredientsTable15, gAddIngredientsTable16, gAddIngredientsTable17,
    gAddIngredientsTable18, gAddIngredientsTable19, gAddIngredientsTable20, gAddIngredientsTable21,
    gAddIngredientsTable22, gAddIngredientsTable23, gAddIngredientsTable24, gAddIngredientsTable25,
};

char *gAddIngredientsBowlNames[16][5] = {
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg"},
    {"Rice", "Rice", "Rice", "Rice", "Rice"},
    {"Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp "},
    {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"},
    {"Chicken", "Chicken", "Chicken", "Chicken", "Chicken"},
    {"Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour"},
    {"Seeds", "Seeds", "Seeds", "Seeds", "Seeds"},
    {"Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce"},
    {"Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream"},
    {"Ketchup", "Ketchup", "Ketchup", "Ketchup", "Ketchup"},
    {"Broth", "Broth", "Broth", "Broth", "Broth"},
};

void AddIngredientsInit(void) {
    struct SceneTask *task = GetCurrentTask();
    struct CookingState *scene = GetCooking();
    s32 recipe = scene->mStepVariant;
    s32 stageRecipes[5] = {37, 29, 10, 28, 26};

    gAddIngredientsNextScene = NULL;
    if (scene->mCookMode == COOK_MODE_SINGLE_STEP) {
        scene->mStage.mStageCount = 5;
        recipe = stageRecipes[scene->mStage.mStageIndex];
    } else {
        if (recipe >= 0x30) {
            recipe = 0;
        }
        if (gAddIngredientsRecipes[recipe].mFileNumber == -1) {
            recipe = 0;
        }
    }
    gAddIngredientsRecipe = &gAddIngredientsRecipes[recipe];
    gAddIngredientsTable = gAddIngredientsTables[gAddIngredientsRecipes[recipe].mFileNumber - 0xa];
    gAddIngredientsCount = 0;
    AddIngredientsLoadScreen();
    AddIngredientsLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(AddIngredientsStart, 0x10);
    task->mUpdateCallback = AddIngredientsUpdate;
    task->mExitCallback = AddIngredientsExit;
    SetDisplaysOn(1);
}

void AddIngredientsUpdate(void) {
    struct SceneTask *task;
    void (*next)();

    task = GetCurrentTask();
    next = gAddIngredientsNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gAddIngredientsNextScene = NULL;
    }
}

void AddIngredientsExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    AddIngredientsRelease();
}

s32 AddIngredientsLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void AddIngredientsLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG006_sp10.NCBR", "data/yama/sp/MG006_sp10.NCER", "data/yama/sp/MG006_sp10.NANR",
          "data/yama/sp/MG006_sp10.NCLR"}},
        {{2, "data/yama/obj/MG006_up10.NCGR", 0, "data/yama/obj/MG006_up10.NCER", 0, "data/yama/obj/MG006_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    OS_SPrintf((char *) &names[1].mSource.mNcbrName[0x15], "%02d.NCBR", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mCellsName[0x15], "%02d.NCER", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mCellAnimsName[0x15], "%02d.NANR", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mPaletteName[0x15], "%02d.NCLR", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mCharsName[0x16], "%02d.NCGR", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mCellsName[0x16], "%02d.NCER", gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mPaletteName[0x16], "%02d.NCLR", gAddIngredientsRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gAddIngredientsFiles[0]);
    LoadPictureFiles(&names[1], &gAddIngredientsFiles[1]);
    LoadPictureFiles(&names[2], &gAddIngredientsFiles[2]);
    LoadPictureFiles(&names[3], &gAddIngredientsFiles[3]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gAddIngredientsFiles[4]);
    LoadFontFiles(FONT_SCREEN_MAIN, &gAddIngredientsFiles[5]);
}

void (*gAddIngredientsNextScene)();
// The picture files of this step:
// 0: BKsp01
// 1: Sp10
// 2: Up10
// 3: BKsp00
// 4: Font
// 5: MainFont
struct PictureFiles gAddIngredientsFiles[6];

void AddIngredientsRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = gAddIngredientsFiles;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 6);
}

void AddIngredientsStart(void) {
    struct AddIngredientsWork *work;
    struct CookingState *scene;
    s32 item;
    struct AddIngredientsItemWork *task;
    u16 limit;
    s32 swap;
    struct RandomState *random;
    u16 pick;
    s32 held;
    s32 saved;

    work = GetCurrentTask();
    scene = GetCooking();
    PrintStepTitle(&gAddIngredientsFiles[4]);
    CreateCaption(&gAddIngredientsFiles[3], &gAddIngredientsFiles[5]);
    AddIngredientsShowBowlName();
    AddIngredientsCreateBowl();
    for (item = 0; item < 8; item++) {
        if (gAddIngredientsRecipe->mOrder[item] == -1) {
            break;
        }
        task = (struct AddIngredientsItemWork *) AddTask(AddIngredientsItemInit, 0x10);
        task->mIndex = item;
        task->mAddIngredientsWork = work;
        work->mOrder[item] = item;
        gAddIngredientsCount = gAddIngredientsCount + 1;
    }
    for (swap = 0; swap < 0xa; swap++) {
        limit = gAddIngredientsCount - 1;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        if (limit == 0) {
            pick = random->mValue >> 0x10;
        } else {
            pick = ((random->mValue >> 0x10) * limit) >> 0x10;
        }
        held = work->mOrder[pick + 1];
        work->mOrder[pick + 1] = work->mOrder[0];
        work->mOrder[0] = held;
    }
    AddTask(InitClock, 0x15);
    if (scene->mCookMode == COOK_MODE_SINGLE_STEP) {
        saved = scene->mStage.mStageIndex * 0x3c;
        SetClockFrameCount((s16) (gAddIngredientsCount * (0xb4 - saved / 4)));
    } else {
        SetClockFrameCount((s16) (gAddIngredientsCount * 0xb4));
    }
    work->mUpdateCallback = AddIngredientsWaitStart;
}

void AddIngredientsCreateBowl(void) {
    struct AddIngredientsWork *work;

    work = GetCurrentTask();
    if (gAddIngredientsRecipe->mFileNumber == 0xe) {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1], 0xa, -1, 0);
    } else {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[0], 0, -1, 0);
    }
    work->mBackPicture->mX = 0x80;
    work->mBackPicture->mY = 0x88;
    work->mBackPicture->mPriority = 0x29;
    work->mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1], 2, -1, 0);
    work->mFrontPicture->mX = 0x80;
    work->mFrontPicture->mY = 0x88;
    work->mFrontPicture->mPriority = 0x28;
}

void AddIngredientsWaitStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ((struct AddIngredientsPromptWork *) AddTask(AddIngredientsPromptInit, 0x11))->mAddIngredientsWork =
        (struct AddIngredientsWork *) handler;
    *handler = AddIngredientsPlay;
}

void AddIngredientsPlay(void) {
    struct AddIngredientsWork *work;

    work = GetCurrentTask();
    if (work->mPromptRequested != FALSE) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mAddedCount != gAddIngredientsCount && work->mMissCount < 3) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = AddIngredientsWaitEnd;
}

void AddIngredientsWaitEnd(void) {
    struct AddIngredientsWork *work;
    struct CookingState *scene;
    s32 added;
    s32 total;

    work = GetCurrentTask();
    scene = GetCooking();
    if (work->mStateFrames == 0) {
        if (scene->mCookMode == COOK_MODE_SINGLE_STEP) {
            scene->mStage.mPoints = scene->mStage.mStageIndex;
            if (work->mAddedCount == gAddIngredientsCount) {
                if (scene->mStage.mStageIndex == scene->mStage.mStageCount - 1) {
                    scene->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scene->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            added = work->mAddedCount;
            total = gAddIngredientsCount;
            if (added == total && work->mMissCount == 0) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (added == total) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gAddIngredientsNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AddIngredientsItemInit(void) {
    struct AddIngredientsItemWork *work;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;
    s32 itemIndex;
    s32 itemX;
    s32 itemY;

    work = GetCurrentTask();
    if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind < INGREDIENT_KIND_SALT) {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[0], 1, -1, PICTURE_ROTATED);
        sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        cosX = -FX_SinCosTable_[sinIndex + 1] * 0x60;
        work->mPicture->mX = cosX / 0x1000 + 0x80;
        sinY = -FX_SinCosTable_[sinIndex] * 0x60;
        work->mPicture->mY = sinY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mOverlayPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1],
                          gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1, 0);
        work->mOverlayPicture->mX = work->mPicture->mX;
        work->mOverlayPicture->mY = work->mPicture->mY;
        work->mOverlayPicture->mPriority = 0xc;
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1],
                                       gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1,
                                       PICTURE_ROTATED);
        itemIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        itemX = -FX_SinCosTable_[itemIndex + 1] * 0x60;
        work->mPicture->mX = itemX / 0x1000 + 0x80;
        itemY = -FX_SinCosTable_[itemIndex] * 0x60;
        work->mPicture->mY = itemY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mOverlayPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1],
                          gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex, -1, 0);
        work->mOverlayPicture->mAlpha = 0;
    }
    work->mUpdateCallback = AddIngredientsItemWait;
}

void AddIngredientsItemWait(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *handler = AddIngredientsItemDrag;
    }
}

void AddIngredientsItemDrag(void) {
    struct AddIngredientsItemWork *work;
    struct TouchState *touch;
    struct AddIngredientsWork *parent;
    s32 dragged;
    s32 index;
    struct Picture *moveX;
    struct Picture *moveY;
    struct Picture *overlayX;
    struct Picture *overlayY;
    struct Picture *picture;
    s32 offsetX;
    s32 offsetY;
    s32 kind;
    struct AddIngredientsWork *added;
    struct AddIngredientsWork *missed;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    parent = work->mAddIngredientsWork;
    if (parent->mPromptRequested != FALSE) {
        return;
    }
    if (work->mDropped == TRUE) {
        return;
    }
    dragged = parent->mDraggedHandle;
    if (dragged == 0) {
        if (IsPictureDown(work->mPicture, 0) == 0) {
            return;
        }
        work->mAddIngredientsWork->mDraggedHandle = work->mIndex + 1;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        PlaySoundEffect(0xb);
        return;
    }
    index = work->mIndex;
    if (dragged != index + 1) {
        return;
    }
    if (touch->mTouch == 1) {
        moveX = work->mPicture;
        moveX->mX = moveX->mX + (touch->mX - work->mPrevTouchX);
        moveY = work->mPicture;
        moveY->mY = moveY->mY + (touch->mY - work->mPrevTouchY);
        work->mPicture->mPriority = 0xb;
        overlayX = work->mOverlayPicture;
        overlayX->mX = overlayX->mX + (touch->mX - work->mPrevTouchX);
        overlayY = work->mOverlayPicture;
        overlayY->mY = overlayY->mY + (touch->mY - work->mPrevTouchY);
        work->mOverlayPicture->mPriority = 0xa;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        return;
    }
    picture = work->mPicture;
    offsetX = picture->mX - 0x80;
    offsetY = picture->mY - 0x88;
    if (offsetX * offsetX + offsetY * offsetY <= 0x1900) {
        if (index == parent->mOrder[parent->mAddedCount]) {
            kind = gAddIngredientsTable[gAddIngredientsRecipe->mOrder[index]].mKind;
            if (kind < INGREDIENT_KIND_SALT) {
                if (kind == INGREDIENT_KIND_LIQUID) {
                    PlaySoundEffect(0x32);
                }
                work->mUpdateCallback = AddIngredientsItemPour;
            } else {
                PlaySoundEffect(0x33);
                work->mUpdateCallback = AddIngredientsItemAnimate;
            }
            added = work->mAddIngredientsWork;
            added->mAddedCount = added->mAddedCount + 1;
            work->mAddIngredientsWork->mPromptRequested = TRUE;
            PlaySoundEffect(8);
            ShowCaption((u8 *) gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mNames[GetLanguage()]);
        } else {
            work->mUpdateCallback = AddIngredientsItemRefuse;
            AddIngredientsShowMiss();
            missed = work->mAddIngredientsWork;
            missed->mMissCount = missed->mMissCount + 1;
        }
        work->mDropped = TRUE;
        work->mAddIngredientsWork->mDraggedHandle = 0;
        return;
    }
    work->mUpdateCallback = AddIngredientsItemReturn;
    work->mDropped = TRUE;
    work->mAddIngredientsWork->mDraggedHandle = 0;
}

void AddIngredientsShowMiss(void) {
    struct AddIngredientsItemWork *work;
    struct Picture *mark;

    work = GetCurrentTask();
    mark = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0, 2, 0);
    mark->mX = work->mAddIngredientsWork->mMissCount * 0x28 + 0x20;
    mark->mY = 0xc0;
    PlaySoundEffect(0xa);
}

void AddIngredientsItemPour(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    s32 homeIndex;
    s32 homeX;
    s32 homeY;
    struct Picture *picture;
    s32 tilt;
    s32 sinIndex;
    s32 sinX;
    s32 cosY;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        picture = work->mPicture;
        tilt = picture->mX < 0x80 ? 0x6000 : 0xa000;
        picture->mAngle = tilt;
        sinIndex = 0x10000 / gAddIngredientsCount * work->mIndex >> 4 << 1;
        sinX = FX_SinCosTable_[sinIndex] << 4;
        work->mOverlayPicture->mX = sinX / 0x1000 + 0x80;
        cosY = -FX_SinCosTable_[sinIndex + 1] << 4;
        work->mOverlayPicture->mY = cosY / 0x1000 + 0x90;
        work->mOverlayPicture->mPriority = gAddIngredientsCount - work->mAddIngredientsWork->mAddedCount + 0x14;
    } else if (frames == 0x14) {
        homeIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
        homeX = -FX_SinCosTable_[homeIndex + 1] * 0x60;
        work->mPicture->mX = homeX / 0x1000 + 0x80;
        homeY = -FX_SinCosTable_[homeIndex] * 0x60;
        work->mPicture->mY = homeY / 0x1000 + 0x88;
        work->mPicture->mPriority = 0xd;
        work->mPicture->mAngle = 0;
    } else if (frames > 0x14) {
        if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind == INGREDIENT_KIND_LIQUID) {
            work->mStateFrames = 0;
            work->mUpdateCallback = AddIngredientsItemFadeOut;
        }
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
}

struct AddIngredientsRecipe *gAddIngredientsRecipe;
struct AddIngredientsEntry *gAddIngredientsTable;
s32 gAddIngredientsCount;

void AddIngredientsItemFadeOut(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    s32 alpha;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0x10) {
        return;
    }
    work->mStateFrames = frames + 1;
    alpha = work->mStateFrames * 0x1f;
    work->mOverlayPicture->mAlpha = 0x1f - alpha / 0x10;
}

void AddIngredientsItemAnimate(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    struct Picture *picture;
    struct Picture *done;
    const s16 *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        picture = work->mPicture;
        if (picture->mX < 0x80) {
            picture->mFlags = picture->mFlags | PICTURE_FLIP_X;
        }
        if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind == INGREDIENT_KIND_SALT) {
            SetPictureAnim(work->mPicture, 0);
        } else {
            SetPictureAnim(work->mPicture, 1);
        }
        work->mStateFrames = work->mStateFrames + 1;
        return;
    }
    if (frames != 1) {
        return;
    }
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    FreePictureAnim(work->mPicture);
    done = work->mPicture;
    done->mFlags = done->mFlags & ~PICTURE_FLIP_X;
    SetPictureCell(work->mPicture, gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex);
    sinTable = FX_SinCosTable_;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    cosX = -sinTable[sinIndex + 1] * 0x60;
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = -sinTable[sinIndex] * 0x60;
    work->mPicture->mY = sinY / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mStateFrames = work->mStateFrames + 1;
}

void AddIngredientsItemRefuse(void) {
    struct AddIngredientsItemWork *work;
    struct Picture *tilted;
    struct Picture *overlay;
    struct Picture *raised;
    s32 frames;
    struct Picture *drop;
    s32 sinIndex;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        tilted = work->mPicture;
        tilted->mAngle = tilted->mX < 0x80 ? 0x6000 : 0xa000;
        overlay = work->mOverlayPicture;
        overlay->mX = overlay->mX + (work->mPicture->mX < 0x80 ? 8 : -8);
        raised = work->mOverlayPicture;
        raised->mY = raised->mY + 0x10;
    }
    frames = work->mStateFrames;
    if (frames < 0x20) {
        work->mStateFrames = frames + 1;
        drop = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[1], 1, -1, PICTURE_FREE);
        drop->mX = work->mPicture->mX;
        drop->mY = work->mPicture->mY;
        return;
    }
    work->mStateFrames = 0;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    work->mPicture->mX = -FX_SinCosTable_[sinIndex + 1] * 0x60 / 0x1000 + 0x80;
    work->mPicture->mY = -FX_SinCosTable_[sinIndex] * 0x60 / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mPicture->mAngle = 0;
    work->mOverlayPicture->mX = work->mPicture->mX;
    work->mOverlayPicture->mY = work->mPicture->mY;
    work->mOverlayPicture->mPriority = 0xc;
    work->mOverlayPicture->mScaleX = 0x1000;
    work->mDropped = FALSE;
    work->mUpdateCallback = AddIngredientsItemDrag;
}

void AddIngredientsItemReturn(void) {
    struct AddIngredientsItemWork *work;
    const s16 *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;

    work = GetCurrentTask();
    work->mStateFrames = 0;
    sinTable = FX_SinCosTable_;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    cosX = -sinTable[sinIndex + 1] * 0x60;
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = -sinTable[sinIndex] * 0x60;
    work->mPicture->mY = sinY / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mPicture->mAngle = 0;
    work->mOverlayPicture->mX = work->mPicture->mX;
    work->mOverlayPicture->mY = work->mPicture->mY;
    work->mOverlayPicture->mPriority = 0xc;
    work->mOverlayPicture->mScaleX = 0x1000;
    work->mDropped = FALSE;
    work->mUpdateCallback = AddIngredientsItemDrag;
}

void AddIngredientsPromptInit(void) {
    struct AddIngredientsPromptWork *work;
    struct AddIngredientsWork *parent;

    work = GetCurrentTask();
    parent = work->mAddIngredientsWork;
    work->mPicture = CreatePicture(
        PICTURE_KIND_SUB, &gAddIngredientsFiles[2],
        gAddIngredientsTable[gAddIngredientsRecipe->mOrder[parent->mOrder[parent->mAddedCount]]].mCellIndex, -1, 0);
    work->mPicture->mX = 0x48;
    work->mPicture->mY = 0x88;
    work->mPicture->mPriority = 1;
    SetPictureMosaic(work->mPicture, 0xf, 0xf);
    work->mUpdateCallback = AddIngredientsPromptUpdate;
}

void AddIngredientsPromptUpdate(void) {
    struct AddIngredientsPromptWork *work;
    struct AddIngredientsWork *parent;
    s32 frames;
    struct Picture *mark;
    s32 added;
    s32 scaled;
    s32 level;

    work = GetCurrentTask();
    parent = work->mAddIngredientsWork;
    if (parent->mPromptRequested == TRUE) {
        frames = work->mChangeFrames;
        if (frames < 0x3c) {
            work->mChangeFrames = frames + 1;
            if (work->mChangeFrames > 0x14) {
                mark = CreatePicture(PICTURE_KIND_SUB, &gAddIngredientsFiles[2], 0, -1, PICTURE_FREE);
                mark->mX = work->mPicture->mX;
                mark->mY = work->mPicture->mY;
            }
            SetPictureMosaic(work->mPicture, 0, 0);
            return;
        }
        added = parent->mAddedCount;
        if (added == gAddIngredientsCount) {
            work->mRemoveRequested = TRUE;
        } else {
            SetPictureCell(work->mPicture,
                           gAddIngredientsTable[gAddIngredientsRecipe->mOrder[parent->mOrder[added]]].mCellIndex);
        }
        work->mAddIngredientsWork->mPromptRequested = FALSE;
        work->mRevealFrames = 0;
        work->mChangeFrames = 0;
        return;
    }
    if (work->mRevealFrames >= 0xb4) {
        return;
    }
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    work->mRevealFrames = work->mRevealFrames + 1;
    scaled = work->mRevealFrames * 0xf;
    level = 0xf - scaled / 0xb4;
    SetPictureMosaic(work->mPicture, level, level);
}

void *AddIngredientsShowBowlName(void) {
    struct Picture *label;

    CreateText(PICTURE_KIND_MAIN, 0x80, 0xb0, 0, &gAddIngredientsFiles[5],
               (u8 *) gAddIngredientsBowlNames[gAddIngredientsRecipe->mFileNumber - 0xa][GetLanguage()], -1, 0x10, 1);
    label = CreatePicture(PICTURE_KIND_3D_CELL, &gAddIngredientsFiles[3], 8, -1, 0);
    label->mX = 0x80;
    label->mY = 0xb0;
    return label;
}
