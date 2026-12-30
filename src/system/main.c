#include "system/main.h"
#include "system/task_and_memory_block.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/opening.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "menu/info_pages.h"
#include "wireless/download_host.h"
#include "vblank_interrupt_wait.h"
#include "power_management_commands.h"
#include "registers.h"

void main(void) {
    InitSystem();
    InitGame();
    if (ReadSaveData() != 0) {
        AddTask(SetupSaveReadErrorScreen, 0xff02);
    } else {
        if (IsSaveDataValid() == 0) {
            ResetSaveData();
        }
        CopySaveData(&gSaveData, gSavedSaveData);
        AddTask(OpeningInit, 0xff02);
    }
    while (TRUE) {
        if ((*HW_BUTTON_XY_BUF & 0x8000) >> 0xf == 1) {
            StopDownloadHost();
            PM_GoSleepMode(0xc, 0, 0);
        } else {
            UpdateSound();
            RunTasks();
            reg_G3_SWAP_BUFFERS = 1;
            OS_WaitVBlankIntr();
        }
    }
}
