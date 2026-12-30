#include "main/code_02018d50.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_020100d4.h"
#include "multiboot_communication.h"
#include "system/task_and_memory_block.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202c950.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"
#include "main/code_020537e8.h"
#include "main/code_0206e6a4.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"
#include "main/code_02053788.h"

s32 gErrorMessageIndex;

s32 InitErrorScreenDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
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
