#include "steps/slice_up.h"
#include "steps/peel_egg.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/button.h"
#include "system/keys.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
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
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/deep_fry.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "steps/stew.h"
#include "steps/pour_pot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

struct SliceUpPattern gSliceUpPatterns[21] = {
    {2,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -20}},
     {0, 0, 0x19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -12}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {1},
     {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 0, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {2},
     {3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {8,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0x18, 0, 0, 0, 8,    0,    0, 0, 0xf8, 0xff, 0, 0, 0xe8, 0xff, 0, 0, 0xd8, 0xff,
      0,    0, 0, 0, 0xf0, 0xff, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0,    0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-64, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {6,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x48, 0}},
     {0x30, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0xe8, 0xff, 0, 0, 0xd0, 0xff,
      0,    0, 0, 0, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {7,
     {2},
     {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x20, 0, 0,    0,    0x10, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xe0, 0xff,
      0,    0, 0xd0, 0xff, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {9,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x42, 0}},
     {0x32, 0, 0,    0,    0x23, 0, 0,    0,    0x14, 0, 0,    0,    3, 0, 0, 0, 0xf6, 0xff,
      0,    0, 0xe4, 0xff, 0,    0, 0xd4, 0xff, 0,    0, 0xc4, 0xff, 0, 0, 0, 0, 0,    0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0xa,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-16, -16}},
     {0x10, 0, 0xf8, 0xff, 0xec, 0xff, 0,    0, 0x14, 0, 0,    0,    0xe7, 0xff, 0xf8, 0xff, 0x17, 0,
      8,    0, 0xec, 0xff, 0x14, 0,    0x14, 0, 0x14, 0, 0xf0, 0xff, 0x18, 0,    0xc,  0,    0x18, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0, 0, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x20, 0}},
     {8, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}},
    {5,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x10, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0,    0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}}};

struct SliceUpItem gSliceUpItems[22] = {
    {0x2d0, 2, {1, 4}, {4, 4}, {1, 2}, 0x18, {0, 0}, 0x54},  {0x258, 2, {1, 3}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x10, {0, 0}, 0x54},  {0x294, 2, {1, 6}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x1e0, 2, {1, 5}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},  {0x1a4, 2, {1, 2}, {4, 4}, {1, 2}, 0x20, {0, 0}, 0x54},
    {0x21c, 1, {7, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},     {0xb4, 1, {8, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},
    {0x64, 1, {9, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x57},      {0x168, 2, {0, 0xa}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},
    {0x168, 2, {0, 0xb}, {4, 7}, {1, 1}, 0, {0, 0}, 0x59},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x58},
    {0x212, 2, {0xc, 0xd}, {4, 6}, {1, 1}, 0, {0, 0}, 0x63}, {0x64, 1, {2, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x1e0, 1, {0xe, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x56},   {0x118, 1, {1, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},
    {0x258, 1, {0xf, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x55},   {0x12c, 1, {0x10, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x320, 1, {0x11, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x5a},  {0x1e0, 1, {0x12, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},
    {0x168, 1, {0x13, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54},  {0x1e0, 1, {0x14, 0}, {4, 0}, {1, 0}, 0, {0, 0}, 0x54}};

struct SliceUpChoiceSet gSliceUpChoiceTable[17] = {
    {1, {6, 0, 0}},    {3, {0, 3, 7}},    {3, {3, 9, 7}},    {1, {0xb, 0, 0}},  {2, {0xd, 0xc, 0}}, {1, {7, 0, 0}},
    {1, {3, 0, 0}},    {1, {0xe, 0, 0}},  {3, {0, 9, 7}},    {3, {0, 9, 7}},    {1, {0xf, 0, 0}},   {1, {0x10, 0, 0}},
    {1, {0x11, 0, 0}}, {1, {0x13, 0, 0}}, {1, {0x12, 0, 0}}, {1, {0x14, 0, 0}}, {1, {0x15, 0, 0}}};

struct SliceUpPosition gSliceUpButtonPositions[3] = {{0xf0, 0x10}, {0xf0, 0x2e}, {0xf0, 0x4c}};

// 0: Sp00
// 1: Ic00
// 2: MainFont
// 3: Font
// 4: Sp12
struct PictureFiles gSliceUpFiles[5];

struct Rect gSliceUpBox;
struct Picture *gSliceUpSprites[0x1b];
struct SliceUpItem *gSliceUpItem;
s32 gSliceUpVariant;
struct SliceUpPattern *gSliceUpPattern;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gSliceUpUnused2;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gSliceUpUnused1;

struct SliceUpChoiceSet gSliceUpChoices;

static inline u16 SliceUpRandomBelow(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void SliceUpInit(void) {
    s32 variant;
    s32 i;
    s16 clockFrames;
    struct SliceUpWork *work;
    struct SceneTask *task;

    task = GetCurrentTask();
    clockFrames = 0;
    variant = GetCooking()->mStepVariant;
    if (variant >= 0x11) {
        variant = 0x10;
    }
    gSliceUpVariant = variant;
    gSliceUpChoices.mCount = gSliceUpChoiceTable[gSliceUpVariant].mCount;
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        gSliceUpChoices.mItemIndices[i] = gSliceUpChoiceTable[gSliceUpVariant].mItemIndices[i];
        if (gSliceUpChoices.mItemIndices[i] == 0 || gSliceUpChoices.mItemIndices[i] == 3) {
            gSliceUpChoices.mItemIndices[i] += SliceUpRandomBelow(3);
        }
        if (gSliceUpChoices.mItemIndices[i] == 7 || gSliceUpChoices.mItemIndices[i] == 9) {
            gSliceUpChoices.mItemIndices[i] += SliceUpRandomBelow(2);
        }
        clockFrames += gSliceUpItems[gSliceUpChoices.mItemIndices[i]].mClockFrameCount;
    }
    SliceUpLoadScreen();
    SliceUpLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(clockFrames);
    RequestNextScene(NULL);
    work = (struct SliceUpWork *) AddTask(SliceUpWaitStart, 0x10);
    work->mPatternIndex = 0;
    work->mDoneCount = 0;
    work->mChoiceIndex = -1;
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = SliceUpExit;
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        ShowButton(i, &gSliceUpFiles[1], gSliceUpButtonPositions[i].mX, gSliceUpButtonPositions[i].mY,
                   gSliceUpChoices.mItemIndices[i] + 0x1d);
    }
    PrintStepTitle(&gSliceUpFiles[3]);
    SetDisplaysOn(TRUE);
}

void SliceUpWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SliceUpWaitChoice;
}

void SliceUpExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x1b; i++) {
        gSliceUpSprites[i] = NULL;
    }
    SliceUpRelease();
}

s32 SliceUpLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SliceUpLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG014_ic00.NCBR", "data/tonaki/obj/MG014_ic00.NCER", "data/tonaki/obj/MG014_ic00.NANR",
          "data/tonaki/obj/MG014_ic00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gSliceUpFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gSliceUpFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gSliceUpFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gSliceUpFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceUpRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSliceUpFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void SliceUpWaitChoice(void) {
    struct SliceUpWork *work;
    s32 touched;
    s32 i;

    work = GetCurrentTask();
    GetTouch();
    touched = GetAndClosePressedButton();
    for (i = 0; i < gSliceUpChoices.mCount; i++) {
        if (i == touched) {
            work->mChoiceIndex = i;
            PlaySoundEffect(0xc);
            gSliceUpItem = &gSliceUpItems[gSliceUpChoices.mItemIndices[i]];
            SliceUpLoadItem();
            work->mUpdateCallback = SliceUpStartPattern;
            return;
        }
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SliceUpTimeUp();
}

#define SLICE_UP_TOP_OR_LEFT_REACHED 4
#define SLICE_UP_BOTTOM_OR_RIGHT_REACHED 8
#define SLICE_UP_DRAGGING 0x80

void SliceUpLoadItem(void) {
    struct PictureFileNames *names;
    struct SliceUpWork *work;

    work = GetCurrentTask();
    {
        struct PictureFileNames pictureNames = {{1, "data/tonaki/obj/MG014_sp12.NCGR", 0,
                                                 "data/tonaki/obj/MG014_sp12.NCER", "data/tonaki/obj/MG014_sp12.NANR",
                                                 "data/tonaki/obj/MG014_sp12.NCLR"}};

        names = &pictureNames;
        SetPictureFileNumber(names, 0x18, gSliceUpChoices.mItemIndices[work->mChoiceIndex] + 0xc);
        LoadPictureFiles(&pictureNames, &gSliceUpFiles[4]);
        LoadPaletteRange(1, 1, 0, 5, pictureNames.mSource.mPaletteName);
        LoadFontPalette(3);
    }
}

void SliceUpStartPattern(void) {
    struct SliceUpWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCutCount = 0;
    work->mPieceIndex = 0;
    work->mStateFrames = 0;
    gSliceUpPattern = &gSliceUpPatterns[(s16) gSliceUpItem->mPatterns[work->mPatternIndex]];
    NopSliceUpPattern();
    SliceUpCreatePieces();
    work->mUpdateCallback = SliceUpCreateGuides;
}

void SliceUpCreateGuides(void) {
    struct SliceUpWork *work;
    s32 i;
    s32 slot;
    struct Picture *sprite;
    u32 windows;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        SliceUpTimeUp();
        return;
    }
    for (i = 0; i < gSliceUpPattern->mCutCount; i++) {
        slot = i + 2;
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gSliceUpFiles[0], -1, 0, PICTURE_SUB_OBJ_MODE);
        SetPictureAnim(gSliceUpSprites[slot], gSliceUpPattern->mGuideKinds[i]);
        PlacePicture(gSliceUpSprites[slot],
                     gSliceUpSprites[work->mPieceIndex]->mX + gSliceUpPattern->mGuideOffsets[i].mX,
                     gSliceUpSprites[work->mPieceIndex]->mY + gSliceUpPattern->mGuideOffsets[i].mY, 1);
        gSliceUpSprites[slot]->mAlpha = 0;
    }
    if (gSliceUpVariant != 0xe) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
        windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = windows | 0x2000;
        windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = windows | 0x20;
    }
    SliceUpShowGuideAndSetBox(gSliceUpPattern->mGuideKinds[0]);
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceUpPlay;
}

s32 NopSliceUpPattern(s32 value) {
    return value;
}

void SliceUpCreatePieces(void) {
    struct SliceUpWork *work;
    s32 i;
    s32 spacing;
    s32 slot;
    u32 windows;

    work = GetCurrentTask();
    spacing = gSliceUpItem->mPieceCounts[work->mPatternIndex] == 1 ? 0 : gSliceUpItem->mHalfSpacing;
    for (i = 0; i < gSliceUpItem->mPieceCounts[work->mPatternIndex]; i++) {
        if (gSliceUpVariant != 0xe) {
            slot = i + 0xc;
            gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpFiles[4],
                                                  gSliceUpItem->mCells[work->mPatternIndex] + 1, -1, 0);
            PlacePicture(gSliceUpSprites[slot], 0x80 - spacing + i * spacing * 2, 0x5a, 1);
            SetPictureWindowMode(gSliceUpSprites[slot]);
        }
        gSliceUpSprites[i] =
            CreatePicture(PICTURE_KIND_MAIN, &gSliceUpFiles[4], gSliceUpItem->mCells[work->mPatternIndex], -1, 0);
        PlacePicture(gSliceUpSprites[i], 0x80 - spacing + i * spacing * 2, 0x5a, 2);
    }
    if (gSliceUpVariant != 0xe) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
        windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = windows | 0x2000;
        windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = windows | 0x20;
        return;
    }
    for (i = 0; i < 0xa; i++) {
        slot = i + 0xe;
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpFiles[4], i + 6, -1, 0);
        PlacePicture(gSliceUpSprites[slot], 0x80, 0x5a, 2);
    }
}

void SliceUpPlay(void) {
    struct SliceUpWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    BOOL followsGuide;
    s32 slot;
    s32 kind;
    s32 angle;
    struct SliceUpGuideWork *task;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    followsGuide = FALSE;
    slot = work->mCutCount % gSliceUpPattern->mCutCount + 2;
    if (GetClockState() == CLOCK_TIME_UP) {
        SliceUpTimeUp();
        return;
    }
    if ((work->mFlags & SLICE_UP_DRAGGING) == 0 && touch->mTouch == 1 && gSliceUpBox.mTop <= touch->mY &&
        touch->mY <= gSliceUpBox.mBottom && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
        work->mFlags |= SLICE_UP_DRAGGING;
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (touch->mTouch != 1) {
        if ((work->mFlags & SLICE_UP_DRAGGING) != 0) {
            work->mFlags &= (0xffff & ~SLICE_UP_DRAGGING);
        }
        if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
            work->mFlags &= (0xffff & ~SLICE_UP_TOP_OR_LEFT_REACHED);
        }
        if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
            work->mFlags &= (0xffff & ~SLICE_UP_BOTTOM_OR_RIGHT_REACHED);
        }
    } else {
        kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount];
        if (kind == SLICE_UP_GUIDE_VERTICAL) {
            if (touch->mTouch == 1 && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
                if (touch->mY < gSliceUpBox.mTop + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mY > gSliceUpBox.mBottom - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            } else {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_TOP_OR_LEFT_REACHED);
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_BOTTOM_OR_RIGHT_REACHED);
                }
            }
        } else if (kind == SLICE_UP_GUIDE_HORIZONTAL || kind == SLICE_UP_GUIDE_HORIZONTAL_OWN_GUIDE_ANIM) {
            if (touch->mTouch == 1 && gSliceUpBox.mTop <= touch->mY && touch->mY <= gSliceUpBox.mBottom) {
                if (touch->mX < gSliceUpBox.mLeft + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mX > gSliceUpBox.mRight - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            } else {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_TOP_OR_LEFT_REACHED);
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_BOTTOM_OR_RIGHT_REACHED);
                }
            }
        } else {
            if (touch->mTouch == 1 && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
                if (touch->mX == work->mPrevTouchX && touch->mY == work->mPrevTouchY) {
                    followsGuide = TRUE;
                } else {
                    kind = kind == SLICE_UP_GUIDE_DOWN_RIGHT ? 0 : 3;
                    angle = FX_Atan2Idx((s16) (touch->mX - work->mPrevTouchX), (s16) (touch->mY - work->mPrevTouchY));
                    if ((kind - 1) * 0xffff / 8 <= angle && angle <= (kind + 1) * 0xffff / 8) {
                        followsGuide = TRUE;
                    } else {
                        kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount] ==
                                       SLICE_UP_GUIDE_DOWN_RIGHT
                                   ? 4
                                   : 7;
                        if ((kind - 1) * 0xffff / 8 <= angle && angle <= (kind + 1) * 0xffff / 8) {
                            followsGuide = TRUE;
                        }
                    }
                }
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            }
            if (followsGuide == FALSE) {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_TOP_OR_LEFT_REACHED);
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= (0xffff & ~SLICE_UP_BOTTOM_OR_RIGHT_REACHED);
                }
            } else {
                if (touch->mY < gSliceUpBox.mTop + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mY > gSliceUpBox.mBottom - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            }
        }
    }
    if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) == 0 || (work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) == 0) {
        return;
    }
    PlaySoundEffect(gSliceUpItem->mSoundEffect);
    gSliceUpSprites[slot]->mAlpha = 0x1f;
    kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount];
    SetPictureAnim(gSliceUpSprites[slot], kind != SLICE_UP_GUIDE_HORIZONTAL_OWN_GUIDE_ANIM ? kind + 5 : 6);
    work->mCutCount++;
    work->mFlags &= (0xffff & ~SLICE_UP_TOP_OR_LEFT_REACHED);
    work->mFlags &= (0xffff & ~SLICE_UP_BOTTOM_OR_RIGHT_REACHED);
    work->mFlags &= (0xffff & ~SLICE_UP_DRAGGING);
    work->mStateFrames = 0;
    if (work->mCutCount % gSliceUpPattern->mCutCount == 0) {
        work->mUpdateCallback = SliceUpFinishPiece;
        return;
    }
    if (gSliceUpVariant != 0xe) {
        task = (struct SliceUpGuideWork *) AddTask(SliceUpRecreateGuide, 0x15);
        task->mWorkCutCount = &work->mCutCount;
        task->mCutCount = work->mCutCount;
        task->mStateFrames = 0;
    } else {
        SetPictureAnim(gSliceUpSprites[work->mCutCount + 0xd], work->mCutCount - 1);
    }
    SliceUpShowGuideAndSetBox(gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount]);
}

void SliceUpRecreateGuide(void) {
    struct SliceUpGuideWork *work;
    s16 x;
    s16 y;
    s32 slot;
    s32 kind;

    work = GetCurrentTask();
    slot = (work->mCutCount - 1) % gSliceUpPattern->mCutCount + 2;
    if (*work->mWorkCutCount % gSliceUpPattern->mCutCount == 0) {
        work->mRemoveRequested = TRUE;
        return;
    }
    if (work->mStateFrames < 0x14) {
        work->mStateFrames++;
        if (work->mStateFrames != 0x14) {
            return;
        }
        x = gSliceUpSprites[slot]->mX;
        y = gSliceUpSprites[slot]->mY;
        FreePictureAndClearPointer((&gSliceUpSprites[slot]));
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpFiles[4], 0, -1, 0);
        kind = gSliceUpPattern->mGuideKinds[(work->mCutCount - 1) % gSliceUpPattern->mCutCount];
        if (kind == SLICE_UP_GUIDE_HORIZONTAL_OWN_GUIDE_ANIM) {
            kind = SLICE_UP_GUIDE_HORIZONTAL;
        }
        SetPictureCell(gSliceUpSprites[slot], kind);
        PlacePicture(gSliceUpSprites[slot], x, y, 1);
        return;
    }
    work->mRemoveRequested = TRUE;
}

void SliceUpFinishPiece(void) {
    s32 cutCount;
    struct SliceUpWork *work;
    s32 i;
    s32 doneCount;
    s32 piece;
    s32 slot;

    work = GetCurrentTask();
    if (gSliceUpVariant != 0xe) {
        reg_GX_DISPCNT = reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK;
        cutCount = gSliceUpPattern->mCutCount;
        piece = (work->mCutCount - 1) / cutCount;
        i = 0;
        if (cutCount - 1 > 0) {
            do {
                slot = i + 2;
                if (gSliceUpSprites[slot]) {
                    FreePictureAndClearPointer((&gSliceUpSprites[slot]));
                }
                i++;
            } while (i < gSliceUpPattern->mCutCount - 1);
        }
        SetPictureAnim(gSliceUpSprites[piece], work->mPatternIndex);
        FreePictureAndClearPointer((&gSliceUpSprites[piece + 0xc]));
    } else {
        doneCount = work->mCutCount;
        SetPictureAnim(gSliceUpSprites[doneCount + 0xd], doneCount - 1);
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SliceUpWaitTouch;
}

#define SLICE_TOP_REACHED 4
#define SLICE_BOTTOM_REACHED 8
#define SLICE_COLUMN_TOUCHED 0x40

void SliceUpWaitTouch(void) {
    struct SliceUpWork *work;
    struct TouchPoint *touch;
    s32 pattern;
    struct SliceUpItem *item;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    pattern = work->mPatternIndex;
    item = gSliceUpItem;
    if (work->mCutCount < gSliceUpPattern->mCutCount * item->mPieceCounts[pattern] ||
        item->mPatternCount - 1 <= pattern) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames != 0x64 && touch->mPressed != 1) {
            return;
        }
        work->mStateFrames = 0;
        SetClockState(CLOCK_RUNNING);
        work->mUpdateCallback = SliceUpAdvancePiece;
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = SliceUpAdvancePiece;
}

void SliceUpAdvancePiece(void) {
    struct SliceUpWork *work;
    s32 piece;
    BOOL done;
    s32 pattern;
    struct SliceUpItem *item;
    u32 windows;

    work = GetCurrentTask();
    GetPressedTouch();
    piece = (work->mCutCount - 1) / gSliceUpPattern->mCutCount;
    done = FALSE;
    if (gSliceUpVariant != 0xe) {
        if (IsPictureAnimFinished(gSliceUpSprites[piece]) != 0) {
            done = TRUE;
        }
    } else {
        done = TRUE;
    }
    if (done != TRUE) {
        return;
    }
    pattern = work->mPatternIndex;
    item = gSliceUpItem;
    if (work->mCutCount >= gSliceUpPattern->mCutCount * item->mPieceCounts[pattern]) {
        if (item->mPatternCount - 1 <= pattern) {
            work->mCutCount = 0;
            work->mPatternIndex = 0;
            work->mDoneCount = work->mDoneCount + 1;
            if (work->mDoneCount < gSliceUpChoices.mCount) {
                FreePictureAndClearPointer((&gSliceUpSprites[piece]));
                SliceUpFreeSprites();
                ReleasePictureFiles(&gSliceUpFiles[4]);
                work->mFlags = 0;
                work->mChoiceIndex = -1;
                work->mUpdateCallback = SliceUpWaitChoice;
                return;
            }
            RecordStepResultWrapper(STEP_RESULT_GOOD);
            SetClockState(CLOCK_STOPPED);
            work->mUpdateCallback = SliceUpWaitEnd;
            return;
        }
        work->mPatternIndex = pattern + 1;
        FreePictureAndClearPointer((&gSliceUpSprites[piece]));
        SliceUpFreeSprites();
        work->mUpdateCallback = SliceUpStartPattern;
        return;
    }
    FreePictureAndClearPointer((&gSliceUpSprites[piece]));
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
    work->mPieceIndex = work->mPieceIndex + 1;
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceUpCreateGuides;
}

void SliceUpFreeSprites(void) {
    struct SliceUpWork *work;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i < 0xa; i++) {
        if (gSliceUpSprites[i + 2]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i + 2]));
        }
    }
    for (i = 0; i < gSliceUpItem->mPieceCounts[work->mPatternIndex]; i++) {
        if (gSliceUpSprites[i]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i]));
        }
        if (gSliceUpSprites[i + 0xc]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i + 0xc]));
        }
    }
}

void SliceUpWaitEnd(void) {
    struct SliceUpWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SliceUpTimeUp(void) {
    struct SliceUpWork *work;
    s32 result;

    work = GetCurrentTask();
    result = work->mDoneCount == 2 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SliceUpWaitEnd;
}

void SliceUpShowGuideAndSetBox(s32 guideKind) {
    s32 index;
    struct Picture *guide;

    index = ((struct SliceUpWork *) GetCurrentTask())->mCutCount % gSliceUpPattern->mCutCount + 2;
    if (guideKind == SLICE_UP_GUIDE_HORIZONTAL || guideKind == SLICE_UP_GUIDE_HORIZONTAL_OWN_GUIDE_ANIM) {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0xf;
        gSliceUpBox.mBottom = guide->mY + 0xf;
        gSliceUpBox.mLeft = guide->mX - 0x20;
        gSliceUpBox.mRight = guide->mX + 0x20;
    } else if (guideKind == SLICE_UP_GUIDE_VERTICAL) {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0x20;
        gSliceUpBox.mBottom = guide->mY + 0x20;
        gSliceUpBox.mLeft = guide->mX - 0xf;
        gSliceUpBox.mRight = guide->mX + 0xf;
    } else {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0x28;
        gSliceUpBox.mBottom = guide->mY + 0x28;
        gSliceUpBox.mLeft = guide->mX - 0x20;
        gSliceUpBox.mRight = guide->mX + 0x20;
    }
    guide->mAlpha = 0x1f;
}
