#include "menu/error_screen.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_state.h"
#include "wireless/wireless_session.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/deep_fry.h"
#include "system/touch.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"
#include "system/memory_and_string_wrappers.h"

s32 gErrorMessageIndex;

s32 InitErrorScreenDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | DISPLAY_PLANE_BG3;
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return HW_DB_BG_PLTT;
}

void LoadErrorMessageBg(void) {
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/is/err/bg/errormes_D_bg00*.NCGR", "data/is/err/bg/errormes_D_bg00.NCLR",
          "data/is/err/bg/errormes_D_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/err/bg/errormes_D_bg01*.NCGR", "data/is/err/bg/errormes_D_bg01.NCLR",
          "data/is/err/bg/errormes_D_bg01.NSCR"},
         0,
         0,
         1},
    };

    LoadBackground(&backgrounds[gErrorMessageIndex], NULL);
}

void NopErrorScreenLoad(void) {}

void LoadErrorScreen(void) {
    LoadErrorMessageBg();
    NopErrorScreenLoad();
}

void NopErrorScreenExit(void) {}

void SetupSaveReadErrorScreen(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gErrorMessageIndex = 0;
    InitErrorScreenDisplay();
    LoadErrorScreen();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    task->mUpdateCallback = NopErrorScreenUpdate;
    task->mExitCallback = NopErrorScreenExit;
    SetDisplaysOn(TRUE);
}

void SetupSaveWriteErrorScreen(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gErrorMessageIndex = 1;
    InitErrorScreenDisplay();
    LoadErrorScreen();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    task->mUpdateCallback = NopErrorScreenUpdate;
    task->mExitCallback = NopErrorScreenExit;
    SetDisplaysOn(TRUE);
}

void NopErrorScreenUpdate(void) {
    GetCurrentTask();
}
