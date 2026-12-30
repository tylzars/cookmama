#include "main/code_02000b88.h"
#include "system/task_and_memory_block.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_020263d4.h"
#include "main/code_02027e0c.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"
#include "main/code_0202f8e4.h"
#include "main/code_02030368.h"
#include "os_reset.h"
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
