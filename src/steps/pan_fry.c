#include "steps/pan_fry.h"
#include "fixed_arctangent.h"
#include "steps/melt_butter.h"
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
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "widgets/caption_and_heat_knob.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "widgets/piece_counter.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

s16 gPanFryNoteDelays[6] = {0xfa, 0xc8, 0x50, 0x42, 0x3a, 0x2d};
s16 gPanFryNoteCells[12] = {0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x10, 0x17, 0x10, 0x10, 0x10, 0x10};

struct PanFryRecipe gPanFryRecipes[12] = {
    {1, 15, 0, 10, 0, 1},
    {0, 6, 3, 11, 0, 0, {0}, "\x83\x5e\x83\x7d\x83\x53", "\x82\xdd\x82\xb8"},
    {1, 18, 0, 10, 0, 1, {0}, "\x82\xdf\x82\xbe\x82\xdc\x82\xe2\x82\xab"},
    {1, 11, 0, 10, 0, 1},
    {1, 17, 0, 12, 2, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 19, 0, 13, 0, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 15, 0, 15, 0, 1},
    {1, 17, 0, 14, 0, 3},
    {0, 9, 2, 16, 0, 4, {0}, "\x83\x4a\x83\x6a\x83\x5e\x83\x7d"},
    {1, 11, 0, 10, 0, 1},
    {0, 10, 1, 17, 0, 5, {0}, "\x82\xbd\x82\xcb"},
    {1, 14, 0, 10, 0, 3, {0}, "\x83\x67\x83\x7d\x83\x67\x83\x73\x83\x85\x81\x5b\x83\x8c"},
};

u8 *gPanFryIngredientNames[5][12][5] = {
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
};

struct PanFryNoteList gPanFryNotes[12] = {
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{8, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {9, {0xc8, 0}, 0x1000}, {0, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {5, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000},   {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000},   {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {0xa, {0xc8, 0}, 0x1000},
      {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x800}, {2, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x1000},   {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800}, {3, {0xc8, 0}, 0x800},
      {4, {0xc8, 0}, 0x2000},   {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0}}},
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {6, {0xc8, 0}, 0x1000},
      {2, {0xc8, 0}, 0x2000}, {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}}};

// 0: Ksp00
// 1: Sp10
// 2: Sp00
// 3: Ic01
// 4: Up00
// 5: MainFont
// 6: Font
struct PictureFiles gPanFryFiles[7];

struct PanFryPictureSet gPanFryPictures;
struct StageProgress *gPanFryStage;
struct PanFryNoteList *gPanFryNoteList;
s32 gPanFryRecipeIndex;
s16 gPanFryNoteStates[20];
struct PanFryRecipe *gPanFryRecipe;
s32 gPanFryTossGrabY;
s32 gPanFryTossTopY;

void PanFryInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;
    struct RandomState *random;
    u16 index;
    s32 recipeIndex;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPanFryStage = &cooking->mStage;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        variant = cooking->mStepVariant;
        if (variant >= 0xc) {
            variant = 0xb;
        }
        gPanFryRecipeIndex = variant;
    } else {
        do {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            index = ((random->mValue >> 0x10) * 0xc) >> 0x10;
            gPanFryRecipeIndex = index;
        } while (index == 3 || index == 9 || (gPanFryStage->mStageIndex != 0 && gPanFryRecipes[index].mNoteCount <= 8));
    }
    cooking->mStage.mStageCount = 3;
    recipeIndex = gPanFryRecipeIndex;
    gPanFryRecipe = &gPanFryRecipes[recipeIndex];
    gPanFryNoteList = &gPanFryNotes[recipeIndex];
    PanFryLoadScreen();
    PanFryLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(PanFryStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PanFryExit;
    SetDisplaysOn(1);
}

void PanFryExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x48; i++) {
        ((s32 *) &gPanFryPictures)[i] = 0;
    }
    ReleaseCaption();
    PanFryRelease();
}

s32 PanFryLoadScreen(void) {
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

void PanFryLoad(void) {
    struct PictureFileNames names[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG001_sp10.NCBR", "data/tonaki/obj/MG001_sp10.NCER", "data/tonaki/obj/MG001_sp10.NANR",
          "data/tonaki/obj/MG001_sp10.NCLR", 0, 97280}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_ic01.NCBR", "data/tonaki/obj/MG001_ic01.NCER", "data/tonaki/obj/MG001_ic01.NANR",
          "data/tonaki/obj/MG001_ic01.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gPanFryRecipe->mSp10Number);
    SetPictureFileNumber(&names[2], 0x18, gPanFryRecipe->mSp00Number);
    SetPictureFileNumber(&names[3], 0x18, gPanFryRecipe->mIc01Number);
    LoadPictureFiles(&names[0], &gPanFryFiles[0]);
    LoadPictureFiles(&names[1], &gPanFryFiles[1]);
    LoadPictureFiles(&names[2], &gPanFryFiles[2]);
    LoadPictureFiles(&names[3], &gPanFryFiles[3]);
    LoadPictureFiles(&names[5], &gPanFryFiles[5]);
    LoadPictureFiles(&names[6], &gPanFryFiles[6]);
    LoadPictureFiles(&names[4], &gPanFryFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPanFryFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

void PanFryStart(void) {
    struct PanFryWork *work;
    s32 i;

    work = GetCurrentTask();
    PanFryCreateNotePictures();
    PanFryCreatePictures();
    CreateCaption(&gPanFryFiles[0], &gPanFryFiles[6]);
    if (gPanFryRecipe->mStartsWithFood == FALSE) {
        work->mFlags = 0;
    } else {
        work->mFlags = PANFRY_FLAG_HAS_FOOD;
    }
    work->mNoteFrames = 0;
    work->mCookFrames = 0;
    work->mHeatLevel = HEAT_KNOB_LEFT;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = gPanFryRecipe->mNoteCount;
    work->mTossCount = 0;
    work->mCookStage = 0;
    work->mFirstNoteIndex = 0;
    work->mButtonCount = 0;
    work->mIngredientIndex = 0;
    work->mPressTimer = 0;
    work->mSpeed = gPanFryStage->mStageIndex + 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryWaitStart;
}

void PanFryWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    if (gPanFryRecipe->mStartsWithFood == TRUE) {
        PlaySoundEffect(0x28);
    }
    *updateCallback = PanFryPlay;
}

void PanFryCreateNotePictures(void) {
    void *files;
    struct Picture *back;
    struct Picture *front;
    struct Picture *target;
    struct Picture *judge;

    files = GetCookUFiles();
    PrintStepTitle(&gPanFryFiles[6]);
    back = CreatePicture(PICTURE_KIND_SUB, &gPanFryFiles[4], 0, -1, 0);
    gPanFryPictures.mGaugePicture = back;
    PlacePicture(back, 0x80, 0x60, 2);
    front = CreatePicture(PICTURE_KIND_SUB, &gPanFryFiles[4], 1, -1, 0);
    gPanFryPictures.mGaugeFramePicture = front;
    PlacePicture(front, 0x80, 0x60, 0);
    target = CreatePicture(PICTURE_KIND_SUB, &gPanFryFiles[4], -1, 0, 0);
    gPanFryPictures.mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(PICTURE_KIND_SUB, files, 0x11, -1, 0);
    gPanFryPictures.mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}

void PanFryCreatePictures(void) {
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct Picture *guide;

    gPanFryPictures.mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[1], 1, -1, 0);
    PlacePicture(gPanFryPictures.mFoodPicture, 0x81, 0x3d, 0xd);
    if (gPanFryRecipe->mStartsWithFood == FALSE) {
        gPanFryPictures.mFoodPicture->mX = -0x64;
    }
    gPanFryPictures.mFoodUnderPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[2], -1, 2, 0);
    PlacePicture(gPanFryPictures.mFoodUnderPicture, 0x81, 0x3d, 0x10);
    gPanFryPictures.mWrongHeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], 9, -1, 0);
    PlacePicture(gPanFryPictures.mWrongHeatPicture, -0x32, 0x9f, 9);
    if (gPanFryRecipe->mStartsWithFood == FALSE) {
        gPanFryPictures.mFoodUnderPicture->mX = -0x64;
    }
    gPanFryPictures.mPanPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], 2, -1, 0);
    PlacePicture(gPanFryPictures.mPanPicture, 0x81, 0x47, 0x14);
    gPanFryPictures.mPanBottomPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], 5, -1, 0);
    PlacePicture(gPanFryPictures.mPanBottomPicture, 0x80, 0x47, 0x13);
    for (i = 0; i < 6; i++) {
        slot = i + 0x30;
        ((struct Picture **) &gPanFryPictures)[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 6, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        PlacePicture(((struct Picture **) &gPanFryPictures)[slot],
                     (u16) (((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x59, 0x47, 0xb);
    }
    gPanFryPictures.mFoodFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[1], -1, 9, 0);
    PlacePicture(gPanFryPictures.mFoodFrontPicture, 0x81, 0x3d, 0xc);
    if (gPanFryRecipe->mStartsWithFood == FALSE) {
        gPanFryPictures.mFoodFrontPicture->mX = -0x64;
    }
    gPanFryPictures.mHeatTrackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], 1, -1, 0);
    PlacePicture(gPanFryPictures.mHeatTrackPicture, 0xb4, 0xb3, 0xd);
    gPanFryPictures.mHeatKnobPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], 0, -1, 0);
    PlacePicture(gPanFryPictures.mHeatKnobPicture, 0x98, 0xb4, 0xc);
    gPanFryPictures.mHeatLowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 8, PICTURE_FLIP_X);
    PlacePicture(gPanFryPictures.mHeatLowerLeft, 0x74, 0x77, 2);
    gPanFryPictures.mHeatLowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 8, 0);
    PlacePicture(gPanFryPictures.mHeatLowerRight, 0x8e, 0x77, 2);
    gPanFryPictures.mHeatOuterLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 0xb, PICTURE_FLIP_X);
    PlacePicture(gPanFryPictures.mHeatOuterLeft, 0x60, 0x63, 0x16);
    gPanFryPictures.mHeatOuterRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 0xb, 0);
    PlacePicture(gPanFryPictures.mHeatOuterRight, 0xa2, 0x63, 0x16);
    gPanFryPictures.mHeatUpperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 8, PICTURE_FLIP_X);
    PlacePicture(gPanFryPictures.mHeatUpperLeft, 0x74, 0x54, 0x16);
    gPanFryPictures.mHeatUpperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 0xb, 0);
    PlacePicture(gPanFryPictures.mHeatUpperRight, 0x8e, 0x54, 0x16);
    gPanFryPictures.mHeatMiddleLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 0xd, PICTURE_FLIP_X);
    PlacePicture(gPanFryPictures.mHeatMiddleLeft, 0x74, 0x6c, 0x16);
    gPanFryPictures.mHeatMiddleRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[0], -1, 0xd, 0);
    PlacePicture(gPanFryPictures.mHeatMiddleRight, 0x8e, 0x6c, 0x16);
    guide = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[2], 0, 0, 0);
    gPanFryPictures.mTossGuidePicture = guide;
    guide->mX = -0x32;
}

void PanFryPlay(void) {
    struct PanFryWork *work;
    s32 step;
    s32 stepCount;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 prevLevel;
    struct CookingState *cooking;
    s32 bubbleCount;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    s32 level;
    s32 flags;
    s32 pressTimer;
    s32 interval;
    s32 frames;
    s32 stage;
    s32 next;
    s32 index;
    s32 isAdd;
    s32 buttonId;
    s32 note;
    s32 iconSlot;
    s32 barSlot;
    s32 scaleX;
    u32 scaled;
    s32 halfLength;
    s32 tossCount;
    struct Picture *panDropPicture;
    struct Picture *addedPicture;
    s32 kind;
    struct PanFryDropWork *dropWork;
    s32 missedKind;
    s32 result;
    struct StageProgress *progress;
    s32 addFlags;
    s32 pressFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = 0;
    sawHeatNote = 0;
    isMissed = 0;
    prevLevel = work->mHeatLevel;
    cooking = GetCooking();
    bubbleCount = IsPictureDown(gPanFryPictures.mFoodPicture, 0) != 0 ? 6 : 2;
    for (i = 0; i < bubbleCount; i++) {
        slot = i + 0x30;
        if (IsPictureAnimFinished(((struct Picture **) &gPanFryPictures)[slot]) != 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) ((u32) (((u32) random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                SetPictureAnim(((struct Picture **) &gPanFryPictures)[slot], 6);
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                ((struct Picture **) &gPanFryPictures)[slot]->mX =
                    (u16) ((u32) (((u32) randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
            }
        }
    }
    if (UpdateHeatKnob(&gPanFryPictures.mFoodPicture, &work->mHeatLevel, prevLevel, 0x37, 0x40, 0x41) == TRUE &&
        (work->mFlags & PANFRY_FLAG_HAS_FOOD) != 0) {
        StopSound(0x26);
        StopSound(0x27);
        StopSound(0x28);
        level = work->mHeatLevel;
        if (level == HEAT_KNOB_RIGHT) {
            PlaySoundEffect(0x26);
        } else if (level == HEAT_KNOB_MIDDLE) {
            PlaySoundEffect(0x27);
        } else {
            PlaySoundEffect(0x28);
        }
    }
    flags = work->mFlags;
    if ((flags & PANFRY_FLAG_TOSSING) == 0 && (flags & PANFRY_FLAG_HAS_FOOD) != 0 &&
        work->mTossCount + work->mCookStage < 3) {
        PanFryCheckToss();
    }
    if ((work->mFlags & PANFRY_FLAG_TOSSING) == 0 && IsPicturePressed(gPanFryPictures.mFoodPicture, 0) != 0) {
        work->mFlags |= PANFRY_FLAG_PRESSED;
    }
    if ((work->mFlags & PANFRY_FLAG_ADD_DUE) != 0 &&
        work->mButtonIds[work->mIngredientIndex] == GetAndClosePressedButton()) {
        work->mFlags |= PANFRY_FLAG_ADD_TAPPED;
        work->mFlags &= (0xffff & ~PANFRY_FLAG_ADD_DUE);
    }
    pressTimer = work->mPressTimer;
    if (pressTimer > 0) {
        if (pressTimer == 0xf) {
            StopSound(0x29);
        }
        work->mPressTimer = work->mPressTimer - 1;
    }
    if (work->mPressTimer == 0 && (work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) == 0 &&
        IsPicturePressed(gPanFryPictures.mFoodPicture, 0) != 0) {
        StopSound(0x29);
        PlaySoundEffect(0x29);
        work->mPressTimer = 0x28;
    }
    work->mNoteFrames = work->mNoteFrames + 1;
    if (gPanFryRecipe->mCookStageMax > 0 && (work->mFlags & PANFRY_FLAG_HAS_FOOD) != 0) {
        work->mCookFrames = work->mCookFrames + 1;
        interval = 0x190 / gPanFryStage->mStageIndex;
        frames = work->mCookFrames;
        stage = frames / interval;
        if (frames % interval == 0 && stage <= gPanFryRecipe->mCookStageMax) {
            SetPictureCell(gPanFryPictures.mFoodPicture, (stage << 1) + 1);
            work->mCookStage = work->mCookStage + 1;
        }
    }
    next = work->mSpawnedCount;
    if (next < work->mNoteCount && work->mNoteFrames >= gPanFryNoteDelays[gPanFryStage->mStageIndex]) {
        ((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 6] = CreatePicture(
            PICTURE_KIND_SUB, &gPanFryFiles[4], gPanFryNoteCells[gPanFryNoteList->mNotes[(s16) next].mKind], -1, 0);
        PlacePicture(((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 6], 0xfa, 0xb4, 1);
        ((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 0x1a] =
            CreatePicture(PICTURE_KIND_SUB, &gPanFryFiles[4], 9, -1, PICTURE_SCALED);
        PlacePicture(((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 0x1a], 0xfa, 0xb4, 1);
        index = work->mSpawnedCount;
        ((struct Picture **) &gPanFryPictures)[index + 0x1a]->mScaleX = gPanFryNoteList->mNotes[(s16) index].mLength;
        isAdd = IsPanFryAddNote(gPanFryNoteList->mNotes[work->mSpawnedCount].mKind);
        if (isAdd == 1) {
            buttonId = FindFreeButtonSlot(isAdd);
            work->mButtonIds[work->mButtonCount] = buttonId;
            if (gPanFryNoteList->mNotes[work->mSpawnedCount].mKind != PANFRY_NOTE_ADD_ONTO_PAN) {
                ShowDisabledButton(buttonId, &gPanFryFiles[3], 0xdc, (s16) ((buttonId << 5) + 0x14),
                                   work->mButtonCount);
            } else {
                ShowDisabledButton(buttonId, &gPanFryFiles[3], 0xdc, (s16) ((buttonId << 5) + 0x14), 2);
            }
            work->mButtonCount = work->mButtonCount + 1;
        }
        work->mSpawnedCount = work->mSpawnedCount + 1;
        work->mNoteFrames = 0;
    }
    stepCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
    for (step = 0; step < stepCount; step++) {
        for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
            iconSlot = note + 6;
            barSlot = note + 0x1a;
            scaleX = ((struct Picture **) &gPanFryPictures)[barSlot]->mScaleX;
            ((struct Picture **) &gPanFryPictures)[iconSlot]->mX--;
            scaled = scaleX << 8;
            halfLength = scaled >> 0x10;
            ((struct Picture **) &gPanFryPictures)[barSlot]->mX--;
            if (((struct Picture **) &gPanFryPictures)[barSlot]->mX - (scaled >> 0x10) - 2 == 0x28) {
                SetPictureCell(((struct Picture **) &gPanFryPictures)[barSlot], 0xa);
                if (IsPanFryAddNote(gPanFryNoteList->mNotes[note].mKind) == TRUE) {
                    work->mFlags |= PANFRY_FLAG_ADD_DUE;
                    EnableButton(work->mButtonIds[work->mIngredientIndex]);
                }
                if (gPanFryNoteList->mNotes[note].mKind == PANFRY_NOTE_TOSS) {
                    PlacePicture(gPanFryPictures.mTossGuidePicture, 0x94, 0x8f, 1);
                }
                if (gPanFryNoteList->mNotes[note].mKind == PANFRY_NOTE_PRESS_FOOD) {
                    ShowYajiAnim0(0x81, 0x3d);
                }
            }
            if (gPanFryNoteStates[note] == 0) {
                if (((struct Picture **) &gPanFryPictures)[barSlot]->mX - halfLength - 2 <= 0x28 &&
                    halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX >= 0x28) {
                    switch (gPanFryNoteList->mNotes[note].mKind) {
                        case PANFRY_NOTE_PRESS_FOOD:
                            if ((work->mFlags & PANFRY_FLAG_PRESSED) != 0) {
                                SetYajiState(YAJI_STATE_HIDE2);
                                isHit = 1;
                            }
                            break;
                        case PANFRY_NOTE_TOSS:
                            if ((work->mFlags & PANFRY_FLAG_TOSSING) != 0) {
                                SetPictureAnim(gPanFryPictures.mFoodPicture, work->mTossCount + 3);
                                tossCount = work->mTossCount;
                                isHit = 1;
                                if (tossCount < 2) {
                                    work->mTossCount = tossCount + 1;
                                }
                                work->mFlags ^= PANFRY_FLAG_SHORT_TOSS;
                                gPanFryPictures.mTossGuidePicture->mX = -0x32;
                            }
                            break;
                        case PANFRY_NOTE_ADD_ONTO_FOOD:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                gPanFryPictures.mFoodDropPicture =
                                    CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[3], 4, -1, 0);
                                PlacePicture(gPanFryPictures.mFoodDropPicture, 0x81, 0,
                                             (s16) (gPanFryPictures.mFoodPicture->mPriority - 1));
                                work->mFlags |= PANFRY_FLAG_HAS_FOOD_DROP;
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                AddTask(AdvancePanFryDropOnFood, 0x15);
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case PANFRY_NOTE_ADD_ONTO_PAN:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                panDropPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[3], 3, -1, 0);
                                gPanFryPictures.mPanDropPicture = panDropPicture;
                                PlacePicture(panDropPicture, 0x81, 0, 0xb);
                                ((struct PanFryDropWork *) AddTask(AdvancePanFryDropOnPan, 0x15))->mFlags =
                                    &work->mFlags;
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case PANFRY_NOTE_ADD_SPREAD:
                        case PANFRY_NOTE_ADD_SPREAD_MISS_SETS_CELL:
                        case PANFRY_NOTE_ADD_FADES:
                        case PANFRY_NOTE_ADD_SPREAD_FOOD:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                addedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[3], 4, -1,
                                                             PICTURE_SCALED | PICTURE_SUB_OBJ_MODE);
                                gPanFryPictures.mAddedPicture = addedPicture;
                                PlacePicture(addedPicture, 0x81, 0, 0xb);
                                kind = gPanFryNoteList->mNotes[note].mKind;
                                dropWork = (struct PanFryDropWork *) (kind == PANFRY_NOTE_ADD_FADES
                                                                          ? AddTask(AdvancePanFryFadeDrop, 0x15)
                                                                      : kind == PANFRY_NOTE_ADD_SPREAD_FOOD
                                                                          ? AddTask(AdvancePanFrySpreadFood, 0x15)
                                                                          : AddTask(AdvancePanFrySpread, 0x15));
                                dropWork->mFlags = &work->mFlags;
                                dropWork->mLandedFrames = 0;
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case PANFRY_NOTE_ADD_FOOD:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                gPanFryPictures.mAddedPicture =
                                    CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryFiles[3], -1, 0, 0);
                                PlacePicture(gPanFryPictures.mAddedPicture, 0x81, 0x3d,
                                             (s16) (gPanFryPictures.mFoodPicture->mPriority - 1));
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                ((struct PanFryDropWork *) AddTask(AdvancePanFryAddFood, 0x15))->mFlags = &work->mFlags;
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case PANFRY_NOTE_HEAT_ZERO:
                            if (work->mHeatLevel == HEAT_KNOB_RIGHT) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_RIGHT;
                            break;
                        case PANFRY_NOTE_HEAT_ONE:
                            if (work->mHeatLevel == HEAT_KNOB_MIDDLE) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_MIDDLE;
                            break;
                        case PANFRY_NOTE_HEAT_TWO:
                            if (work->mHeatLevel == HEAT_KNOB_LEFT) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = HEAT_KNOB_LEFT;
                            break;
                    }
                    if (isHit == 1) {
                        gPanFryNoteStates[note] = NOTE_HIT;
                        SetPictureAnim(gPanFryPictures.mJudgePicture, 1);
                        StopSound(8);
                        PlaySoundEffect(8);
                    }
                    if ((u16) gPanFryNoteList->mNotes[note].mKind <= PANFRY_NOTE_HEAT_ZERO) {
                        sawHeatNote = 1;
                    }
                }
            }
            if (halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX == 0x28) {
                SetPictureCell(((struct Picture **) &gPanFryPictures)[barSlot], 9);
                if (gPanFryNoteList->mNotes[note].mKind == PANFRY_NOTE_PRESS_FOOD) {
                    SetYajiState(YAJI_STATE_HIDE2);
                }
            }
            if (gPanFryNoteStates[note] == 0 &&
                halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX < 0x28) {
                isMissed = 1;
                gPanFryNoteStates[note] = NOTE_MISSED;
                work->mFlags |= PANFRY_FLAG_MISTAKE;
                SetPictureAnim(gPanFryPictures.mJudgePicture, 2);
                StopSound(0xa);
                PlaySoundEffect(0xa);
                missedKind = gPanFryNoteList->mNotes[note].mKind;
                if (missedKind == PANFRY_NOTE_TOSS) {
                    gPanFryStage->mOutcome = STAGE_OUTCOME_OVER;
                    RecordStepResultWrapper(STEP_RESULT_POOR);
                    SetPictureAnim(gPanFryPictures.mFoodPicture, work->mTossCount + 6);
                    SetPictureAnim(gPanFryPictures.mFoodUnderPicture, 1);
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
                if (IsPanFryAddNote(missedKind) == TRUE || cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                    gPanFryStage->mOutcome = STAGE_OUTCOME_OVER;
                    if (gPanFryNoteList->mNotes[note].mKind == PANFRY_NOTE_ADD_SPREAD_MISS_SETS_CELL) {
                        SetPictureCell(gPanFryPictures.mFoodPicture, 9);
                    }
                    RecordStepResultWrapper(STEP_RESULT_POOR);
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
            }
            if (halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX <= -0x50) {
                FreePictureAndClearPointer(&((struct Picture **) &gPanFryPictures)[iconSlot]);
                FreePictureAndClearPointer(&((struct Picture **) &gPanFryPictures)[barSlot]);
                work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                if (work->mFirstNoteIndex >= work->mNoteCount) {
                    if ((work->mFlags & PANFRY_FLAG_MISTAKE) == 0) {
                        result = STEP_RESULT_GOOD;
                        progress = gPanFryStage;
                        if (progress->mStageCount - 1 <= progress->mStageIndex) {
                            progress->mOutcome = STAGE_OUTCOME_CLEARED;
                        }
                    } else {
                        result = STEP_RESULT_FAIR;
                        gPanFryStage->mOutcome = result;
                    }
                    RecordStepResultWrapper(result);
                    work->mFlags |= PANFRY_FLAG_FINISHED;
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
            }
        }
    }
    if (stepCount <= 0) {
        return;
    }
    if (sawHeatNote == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
        work->mFlags |= PANFRY_FLAG_MISTAKE;
        if (gPanFryPictures.mWrongHeatPicture->mX == -0x32 && isMissed == 0) {
            StopSound(0xa);
            PlaySoundEffect(0xa);
        }
        gPanFryPictures.mWrongHeatPicture->mX = 0xb4;
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            gPanFryStage->mOutcome = STAGE_OUTCOME_OVER;
            RecordStepResultWrapper(STEP_RESULT_POOR);
            work->mUpdateCallback = PanFryWaitEnd;
            return;
        }
    } else {
        gPanFryPictures.mWrongHeatPicture->mX = -0x32;
    }
    addFlags = work->mFlags;
    if ((addFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
        work->mFlags = addFlags & (0xffff & ~PANFRY_FLAG_ADD_TAPPED);
    }
    pressFlags = work->mFlags;
    if ((pressFlags & PANFRY_FLAG_PRESSED) != 0) {
        work->mFlags = pressFlags & (0xffff & ~PANFRY_FLAG_PRESSED);
    }
}

void PanFryCheckToss(void) {
    struct PanFryWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 onHandle;
    s32 handleX;
    s32 touchX;
    s32 inColumn;
    s32 leftX;
    u32 touchY;
    s32 grabbed;
    s32 grabFlags;
    s32 y;
    s32 raisedFlags;
    s32 turnY;
    s32 newY;
    s32 *flagsPtr;
    s32 tossFlags;
    struct PanFryTossWork *toss;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    onHandle = 0;
    handleX = gPanFryPictures.mPanPicture->mX;
    touchX = touch->mX;
    inColumn = 0;
    leftX = handleX - 0x18;
    if (leftX <= touchX && touchX <= handleX + 0x18 && (u32) (touchY = touch->mY) >= 0x6f && touchY <= 0xa7) {
        onHandle = 1;
    }
    if (leftX <= touchX && touchX <= handleX + 0x18) {
        inColumn = 1;
    }
    grabbed = work->mFlags & PANFRY_FLAG_GRABBED;
    if (grabbed == 0 && touch->mTouch == 1 && onHandle == 1) {
        gPanFryTossGrabY = gPanFryTossTopY = pressed->mY;
        grabFlags = work->mFlags;
        if ((grabFlags & PANFRY_FLAG_RAISED) != 0) {
            work->mFlags = grabFlags & (0xffff & ~PANFRY_FLAG_RAISED);
        }
        work->mFlags = work->mFlags | PANFRY_FLAG_GRABBED;
        return;
    }
    if (grabbed != 0 && (touch->mTouch == 0 || inColumn == 0) && grabbed != 0) {
        work->mFlags = work->mFlags & (0xffff & ~PANFRY_FLAG_GRABBED);
    }
    y = touch->mY;
    if (y <= gPanFryTossGrabY - 0x96 && (work->mFlags & PANFRY_FLAG_GRABBED) != 0) {
        gPanFryStage->mOutcome = STAGE_OUTCOME_OVER;
        RecordStepResultWrapper(STEP_RESULT_POOR);
        FreePictureAndClearPointer(&gPanFryPictures.mFoodUnderPicture);
        work->mUpdateCallback = PanFryThrowPan;
        work->mFlags = work->mFlags | PANFRY_FLAG_THROWN;
        return;
    }
    if (y < gPanFryTossTopY) {
        if ((work->mFlags & PANFRY_FLAG_GRABBED) != 0 && inColumn == 1) {
            work->mFlags = work->mFlags | PANFRY_FLAG_RAISED;
            gPanFryTossTopY = touch->mY;
        }
    }
    raisedFlags = work->mFlags;
    if ((raisedFlags & PANFRY_FLAG_RAISED) == 0) {
        return;
    }
    turnY = gPanFryTossTopY + 3;
    newY = touch->mY;
    if (newY < turnY) {
        return;
    }
    if ((raisedFlags & PANFRY_FLAG_GRABBED) == 0) {
        return;
    }
    if (inColumn != 1) {
        return;
    }
    work->mFlags = raisedFlags | PANFRY_FLAG_SHORT_TOSS;
    flagsPtr = &work->mFlags;
    if ((work->mFlags & PANFRY_FLAG_GRABBED) != 0) {
        *flagsPtr = *flagsPtr & (0xffff & ~PANFRY_FLAG_GRABBED);
    }
    tossFlags = work->mFlags;
    if ((tossFlags & PANFRY_FLAG_RAISED) != 0) {
        work->mFlags = tossFlags & (0xffff & ~PANFRY_FLAG_RAISED);
    }
    gPanFryTossTopY = touch->mY;
    work->mFlags = work->mFlags | PANFRY_FLAG_TOSSING;
    work->mFlags = work->mFlags | 0x200;
    StopSound(0x2b);
    PlaySoundEffect(0x2b);
    toss = (struct PanFryTossWork *) AddTask(AdvancePanFryToss, 0x15);
    toss->mFlags = &work->mFlags;
    toss->mTossCount = work->mTossCount;
    toss->mTossFrames = 0;
}

void AdvancePanFryToss(void) {
    struct PanFryTossWork *work;
    s32 i;
    s32 slot;
    struct RandomState *random;

    work = GetCurrentTask();
    work->mTossFrames++;
    if (work->mTossFrames < 5) {
        gPanFryPictures.mFoodPicture->mY -= 5;
        gPanFryPictures.mPanPicture->mY -= 5;
        gPanFryPictures.mPanBottomPicture->mY -= 5;
        gPanFryPictures.mFoodFrontPicture->mY -= 5;
        gPanFryPictures.mFoodUnderPicture->mY -= 5;
        if ((*work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            gPanFryPictures.mFoodDropPicture->mY -= 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            gPanFryPictures.mPanDropPicture->mY -= 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            gPanFryPictures.mAddedPicture->mY -= 5;
        }
    } else if (gPanFryPictures.mPanPicture->mY < 0x47) {
        gPanFryPictures.mFoodPicture->mY += 5;
        gPanFryPictures.mPanPicture->mY += 5;
        gPanFryPictures.mPanBottomPicture->mY += 5;
        gPanFryPictures.mFoodFrontPicture->mY += 5;
        gPanFryPictures.mFoodUnderPicture->mY += 5;
        if ((*work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            gPanFryPictures.mFoodDropPicture->mY += 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            gPanFryPictures.mPanDropPicture->mY += 5;
        }
        if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            gPanFryPictures.mAddedPicture->mY += 5;
        }
    }
    if (((*work->mFlags & PANFRY_FLAG_SHORT_TOSS) == 0 || work->mTossFrames < 8) && work->mTossFrames < 0x22) {
        return;
    }
    if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
        gPanFryPictures.mPanDropPicture->mY = 0x47;
    }
    if ((*work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
        if (gPanFryRecipeIndex == 4 || gPanFryRecipeIndex == 5) {
            gPanFryPictures.mAddedPicture->mY = gPanFryPictures.mPanPicture->mY;
        } else {
            gPanFryPictures.mAddedPicture->mY = 0x3c;
        }
    }
    SetPictureAnim(gPanFryPictures.mFoodFrontPicture, work->mTossCount + 9);
    for (i = 2; i < 6; i++) {
        slot = i + 0x30;
        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 6);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        (&gPanFryPictures.mFoodPicture)[slot]->mX = (u16) (((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
    }
    SetPictureAnim(gPanFryPictures.mFoodUnderPicture, 2);
    if ((*work->mFlags & PANFRY_FLAG_SHORT_TOSS) != 0) {
        *work->mFlags &= (0xffff & ~PANFRY_FLAG_SHORT_TOSS);
    }
    *work->mFlags &= (0xffff & ~PANFRY_FLAG_TOSSING);
    work->mRemoveRequested = TRUE;
}

void PanFryThrowPan(void) {
    struct PanFryWork *work;
    struct Picture *pan;
    s32 panY;
    struct Picture *foodOverlay;
    struct Picture *panBottom;
    struct Picture *addedPicture;
    struct Picture *food;
    s32 foodY;
    struct Picture *foodDrop;
    struct Picture *panDrop;

    work = GetCurrentTask();
    GetPressedTouch();
    pan = gPanFryPictures.mPanPicture;
    panY = pan->mY;
    if (panY > 0x1f) {
        pan->mY = panY - 5;
        foodOverlay = gPanFryPictures.mFoodFrontPicture;
        foodOverlay->mY = foodOverlay->mY - 5;
        panBottom = gPanFryPictures.mPanBottomPicture;
        panBottom->mY = panBottom->mY - 5;
        if ((work->mFlags & PANFRY_FLAG_HAS_ADDED) != 0) {
            addedPicture = gPanFryPictures.mAddedPicture;
            addedPicture->mY = addedPicture->mY - 5;
        }
    }
    food = gPanFryPictures.mFoodPicture;
    foodY = food->mY;
    if (foodY > -0x1e) {
        food->mY = foodY - 0xa;
        if ((work->mFlags & PANFRY_FLAG_HAS_FOOD_DROP) != 0) {
            foodDrop = gPanFryPictures.mFoodDropPicture;
            foodDrop->mY = foodDrop->mY - 0xa;
        }
        if ((work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
            panDrop = gPanFryPictures.mPanDropPicture;
            panDrop->mY = panDrop->mY - 0xf;
        }
        if (gPanFryPictures.mPanPicture->mY > -0x1e) {
            return;
        }
        PlaySoundEffect(0x19);
        return;
    }
    food->mY = -0x64;
    gPanFryPictures.mFoodPicture->mPriority = 0;
    work->mUpdateCallback = PanFryWaitEnd;
}

void PanFryWaitEnd(void) {
    struct PanFryWork *work;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    struct Picture *food;
    s32 foodY;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & PANFRY_FLAG_THROWN) == 0) {
        for (i = 0; i <= 1; i++) {
            slot = i + 0x30;
            if (IsPictureAnimFinished((&gPanFryPictures.mFoodPicture)[slot]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) (((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    if ((work->mFlags & PANFRY_FLAG_FINISHED) != 0) {
                        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 6);
                    } else {
                        SetPictureAnim((&gPanFryPictures.mFoodPicture)[slot], 7);
                    }
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    (&gPanFryPictures.mFoodPicture)[slot]->mX =
                        (u16) (((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
        if (IsPictureAnimFinished(gPanFryPictures.mFoodUnderPicture) != 0) {
            SetPictureAnim(gPanFryPictures.mFoodUnderPicture, 2);
        }
    } else {
        food = gPanFryPictures.mFoodPicture;
        foodY = food->mY;
        if (foodY < 0xfa) {
            food->mY = foodY + 2;
            if (gPanFryPictures.mFoodPicture->mY >= 0xfa) {
                PlaySoundEffect(0x24);
            }
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

#define CAPTION_SHOWING 1
#define CAPTION_CLOSED 2

void AdvancePanFryDropOnPan(void) {
    struct PanFryDropWork *work;
    struct Picture *drop;
    s32 *flags;
    struct Picture *landed;

    work = GetCurrentTask();
    drop = gPanFryPictures.mPanDropPicture;
    drop->mY = drop->mY + 5;
    if (gPanFryPictures.mPanDropPicture->mY < gPanFryPictures.mPanPicture->mY) {
        return;
    }
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_PAN_DROP;
    work->mRemoveRequested = TRUE;
    if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
        landed = gPanFryPictures.mPanDropPicture;
        landed->mY = landed->mY - 5;
    }
}

void AdvancePanFrySpread(void) {
    struct PanFryDropWork *work;
    struct Picture *drop;
    struct Picture *landed;
    struct Picture *hidden;
    s32 *flags;
    struct Picture *wider;
    struct Picture *taller;
    struct Picture *drifting;
    s32 y;
    struct Picture *grown;
    struct Picture *full;

    work = GetCurrentTask();
    if (work->mLandedFrames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < gPanFryPictures.mPanPicture->mY - 0xb) {
            return;
        }
        SetPictureCell(landed, 5);
        gPanFryPictures.mAddedPicture->mY = gPanFryPictures.mPanPicture->mY - 0xb;
        gPanFryPictures.mAddedPicture->mPriority = 0xf;
        gPanFryPictures.mAddedPicture->mScaleY = 0;
        hidden = gPanFryPictures.mAddedPicture;
        hidden->mScaleX = hidden->mScaleY;
        flags = work->mFlags;
        *flags = *flags | PANFRY_FLAG_HAS_ADDED;
        work->mLandedFrames = 1;
        return;
    }
    wider = gPanFryPictures.mAddedPicture;
    wider->mScaleX = wider->mScaleX + 0xc8;
    taller = gPanFryPictures.mAddedPicture;
    taller->mScaleY = taller->mScaleY + 0xc8;
    drifting = gPanFryPictures.mAddedPicture;
    y = drifting->mY;
    if (y > 0x46) {
        drifting->mY = y - 1;
    }
    grown = gPanFryPictures.mAddedPicture;
    if (grown->mScaleX < 0x1000) {
        return;
    }
    grown->mScaleY = 0x1000;
    full = gPanFryPictures.mAddedPicture;
    full->mScaleX = full->mScaleY;
    work->mRemoveRequested = TRUE;
}

void AdvancePanFryAddFood(void) {
    struct PanFryDropWork *work;
    s32 *flags;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gPanFryPictures.mAddedPicture) == 0) {
        return;
    }
    PlaySoundEffect(0x29);
    FreePictureAndClearPointer(&gPanFryPictures.mAddedPicture);
    gPanFryPictures.mFoodPicture->mX = 0x81;
    gPanFryPictures.mFoodFrontPicture->mX = 0x81;
    PlaySoundEffect(0x26);
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_FOOD;
    work->mRemoveRequested = TRUE;
}

void AdvancePanFryDropOnFood(void) {
    struct PanFryDropWork *work;
    struct Picture *drop;
    s32 floorY;
    struct Picture *landed;

    work = GetCurrentTask();
    drop = gPanFryPictures.mFoodDropPicture;
    drop->mY = drop->mY + 4;
    floorY = gPanFryPictures.mFoodPicture->mY - 0xa;
    landed = gPanFryPictures.mFoodDropPicture;
    if (landed->mY < floorY) {
        return;
    }
    landed->mY = floorY;
    SetPictureAnim(gPanFryPictures.mFoodDropPicture, 0);
    work->mRemoveRequested = TRUE;
}

void AdvancePanFryFadeDrop(void) {
    struct PanFryDropWork *work;
    s32 frames;
    struct Picture *drop;
    struct Picture *landed;
    s32 *flags;
    struct Picture *fading;
    s32 alpha;
    struct Picture *showing;

    work = GetCurrentTask();
    frames = work->mLandedFrames;
    if (frames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < 0x3c) {
            return;
        }
        landed->mY = gPanFryPictures.mPanPicture->mY;
        SetPictureAnim(gPanFryPictures.mAddedPicture, 0);
        gPanFryPictures.mAddedPicture->mAlpha = 0;
        PlaySoundEffect(0x29);
        flags = work->mFlags;
        *flags = *flags | PANFRY_FLAG_HAS_ADDED;
        work->mLandedFrames = 1;
        return;
    }
    if (frames < 0x19) {
        showing = gPanFryPictures.mAddedPicture;
        showing->mAlpha = showing->mAlpha + 1;
    } else if (frames >= 0x64) {
        fading = gPanFryPictures.mAddedPicture;
        alpha = fading->mAlpha;
        if (alpha != 0) {
            fading->mAlpha = alpha - 1;
        } else {
            work->mRemoveRequested = TRUE;
        }
    }
    work->mLandedFrames = work->mLandedFrames + 1;
}

void AdvancePanFrySpreadFood(void) {
    struct PanFryDropWork *work;
    struct Picture *drop;
    struct Picture *landed;
    struct Picture *hidden;
    struct Picture *wider;
    struct Picture *taller;
    struct Picture *drifting;
    s32 y;
    s32 *flags;

    work = GetCurrentTask();
    if (work->mLandedFrames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < 0x3c) {
            return;
        }
        SetPictureCell(landed, 5);
        gPanFryPictures.mAddedPicture->mPriority = 5;
        gPanFryPictures.mAddedPicture->mScaleY = 0;
        hidden = gPanFryPictures.mAddedPicture;
        hidden->mScaleX = hidden->mScaleY;
        work->mLandedFrames = 1;
        return;
    }
    wider = gPanFryPictures.mAddedPicture;
    wider->mScaleX = wider->mScaleX + 0xc8;
    taller = gPanFryPictures.mAddedPicture;
    taller->mScaleY = taller->mScaleY + 0xc8;
    drifting = gPanFryPictures.mAddedPicture;
    y = drifting->mY;
    if (y > 0x46) {
        drifting->mY = y - 1;
    }
    if (gPanFryPictures.mAddedPicture->mScaleX < 0x1000) {
        return;
    }
    FreePictureAndClearPointer(&gPanFryPictures.mAddedPicture);
    gPanFryPictures.mFoodPicture->mX = 0x81;
    if (gPanFryRecipeIndex != 8) {
        gPanFryPictures.mFoodFrontPicture->mX = 0x81;
    }
    PlaySoundEffect(0x26);
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_FOOD;
    work->mRemoveRequested = TRUE;
}

BOOL IsPanFryAddNote(s32 kind) {
    return (u32) (kind - PANFRY_NOTE_ADD_ONTO_FOOD) <= PANFRY_NOTE_ADD_SPREAD_FOOD - PANFRY_NOTE_ADD_ONTO_FOOD;
}
