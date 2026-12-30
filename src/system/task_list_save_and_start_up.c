#include "system/task_list_save_and_start_up.h"
#include "cooking/cooking_state_and_save_data.h"
#include "system_library_init.h"
#include "argument_return_stub.h"
#include "display_init_mode_and_brightness.h"
#include "interrupt_stack_checker_setup.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "tick_counter.h"
#include "terminate_by_endless_halt.h"
#include "card_backup_lock.h"
#include "card_result_code.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "menu/recipe_select_and_pause.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/microphone.h"
#include "system/touch.h"
#include "system/random_font_files_and_number_text.h"
#include "registers.h"

struct TaskSlot *gFreeTaskTop = (struct TaskSlot *) gFreeTaskStack;

u16 gCardLockId;
struct Task *gCurrentTask;
struct Task *gFreeTaskStack[256];
struct Task gTaskPool[256];

struct Task **InitTaskList(void) {
    u32 i;
    struct TaskSlot *stackTop;

    for (i = 0; i < 0x100; i++) {
        gFreeTaskStack[i] = &gTaskPool[i];
    }
    stackTop = gFreeTaskTop + 2;
    gFreeTaskStack[0] = NULL;
    gTaskPool[0].mUpdateCallback = NopTask;
    gTaskPool[0].mPriority = 0;
    gTaskPool[0].mPrev = NULL;
    gTaskPool[0].mNext = &gTaskPool[1];
    gFreeTaskStack[1] = NULL;
    gFreeTaskTop = stackTop;
    gTaskPool[1].mUpdateCallback = NopTask;
    gTaskPool[1].mPriority = 0xffff;
    gTaskPool[1].mPrev = gTaskPool;
    gTaskPool[1].mNext = NULL;
    gCurrentTask = gTaskPool;
    return &gCurrentTask;
}

struct Task *AddTask(void (*callback)(), u32 priority) {
    struct Task *next;

    next = GetTaskListHead();
    if (gFreeTaskTop == (struct TaskSlot *) &gFreeTaskStack[255]) {
        OS_Terminate();
    }
    gFreeTaskTop->mTask->mUpdateCallback = callback;
    gFreeTaskTop->mTask->mPriority = priority;
    gFreeTaskTop->mTask->mArg = 0;
    while (TRUE) {
        if (next->mPriority > priority) {
            gFreeTaskTop->mTask->mNext = next;
            gFreeTaskTop->mTask->mPrev = next->mPrev;
            next->mPrev->mNext = gFreeTaskTop->mTask;
            next->mPrev = gFreeTaskTop->mTask;
            break;
        }
        next = next->mNext;
    }
    gFreeTaskTop->mTask = NULL;
    gFreeTaskTop++;
    return next->mPrev;
}

struct Task *AddTaskWithArg(void (*callback)(), u32 priority, struct TextEntry *arg) {
    struct Task *next;

    next = GetTaskListHead();
    if (gFreeTaskTop == (struct TaskSlot *) &gFreeTaskStack[255]) {
        OS_Terminate();
    }
    gFreeTaskTop->mTask->mUpdateCallback = callback;
    gFreeTaskTop->mTask->mPriority = priority;
    gFreeTaskTop->mTask->mArg = (s32) arg;
    while (TRUE) {
        if (next->mPriority > priority) {
            gFreeTaskTop->mTask->mNext = next;
            gFreeTaskTop->mTask->mPrev = next->mPrev;
            next->mPrev->mNext = gFreeTaskTop->mTask;
            next->mPrev = gFreeTaskTop->mTask;
            break;
        }
        next = next->mNext;
    }
    gFreeTaskTop->mTask = NULL;
    gFreeTaskTop++;
    return next->mPrev;
}

void RunTasks(void) {
    struct Task *task;

    task = GetTaskListHead();
    while (TRUE) {
        task = task->mNext;
        if (task) {
            gCurrentTask = task;
            if (task->mPaused == FALSE) {
                task->mUpdateCallback();
            }
            continue;
        }
        break;
    }
    gCurrentTask = GetTaskListHead();
    RemoveRequestedTasks();
}

void RemoveRequestedTasks(void) {
    struct Task *task;
    struct Task *next;
    void (*exitCallback)();

    task = GetTaskListHead();
    do {
        next = task->mNext;
        if (task->mRemoveRequested == TRUE) {
            task->mPrev->mNext = next;
            task->mNext->mPrev = task->mPrev;
            exitCallback = task->mExitCallback;
            if (exitCallback != NULL) {
                exitCallback(task);
            }
            MI_CpuFill8(task, 0, sizeof(struct Task));
            gFreeTaskTop--;
            gFreeTaskTop->mTask = task;
        }
        task = next;
    } while (next->mNext);
}

void RequestRemoveAllTasks(void) {
    struct Task *task;

    task = GetTaskListHead()->mNext;
    while (TRUE) {
        if (task->mNext) {
            task->mRemoveRequested = TRUE;
            task = task->mNext;
            continue;
        }
        break;
    }
}

void *GetCurrentTask(void) {
    return gCurrentTask;
}

struct Task *GetTaskListHead(void) {
    return gTaskPool;
}

void NopTask(void) {}

void SetTasksPaused(s32 paused) {
    struct Task *task;

    task = GetTaskListHead();
    while (TRUE) {
        if (task->mNext == NULL) {
            return;
        }
        if (task->mPriority >= 0x10 && task->mPriority <= 0x3f) {
            task->mPaused = paused;
        }
        task = task->mNext;
    }
}

void AddCommonTasks(s32 withPauseTasks) {
    AddTask(BeginRenderMain, 0x50);
    AddTask(DrawMainPictures, 0x51);
    AddTask(EndRenderMain, 0x52);
    AddTask(BeginRenderSub, 0x5a);
    AddTask(DrawSubPictures, 0x5b);
    AddTask(EndRenderSub, 0x5c);
    AddTask(BeginRender3d, 0x60);
    AddTask(Draw3dCellPictures, 0x61);
    AddTask(EndRender3d, 0x62);
    AddTask(DrawImagePictures, 0x70);
    AddTask(DrawAllShapes, 0x70);
    if (withPauseTasks == 0) {
        return;
    }
    if (GetCooking()->mStepStatus != STEP_STATUS_PLAYING) {
        return;
    }
    AddTask(AdvancePauseWait, 0x40);
    AddTask(AdvanceIntroWait, 0x40);
}

void VBlankIntr(void) {
    (*(struct IrqCheckWordView *) &OSi_IrqThreadQueue).mCheckFlags =
        (*(struct IrqCheckWordView *) &OSi_IrqThreadQueue).mCheckFlags | 1;
}

void InitSaveBackup(s32 unused) {
    gCardLockId = OS_GetLockID();
    CARD_LockBackup(gCardLockId);
    CARD_IdentifyBackup(0x901);
    CARD_UnlockBackup(gCardLockId);
}

BOOL WriteSaveData(void) {
    s32 error;
    s32 size;

    error = 0;
    CARD_LockBackup(gCardLockId);
    size = GetSaveDataSize();
    CARDi_RequestStreamCommand(GetSaveDataBuffer(), NULL, size, 0, 0, 1, 8, 0xa, 2);
    CARD_WaitBackupAsync();
    if (CARD_GetResultCode() != 0) {
        error = 1;
    }
    CARD_UnlockBackup(gCardLockId);
    return error;
}

BOOL ReadSaveData(void) {
    s32 error;
    s32 size;

    error = 0;
    CARD_LockBackup(gCardLockId);
    size = GetSaveDataSize();
    if (CARDi_RequestStreamCommand(NULL, GetSaveDataBuffer(), size, 0, 0, 0, 6, 1, 0) == 0) {
        CARD_GetResultCode();
        error = 1;
    }
    CARD_UnlockBackup(gCardLockId);
    return error;
}

void InitSystem(void) {
    InitOs();
    InitMainHeap();
    InitGraphics();
    InitFileSystem();
    InitTouchPanel();
    StartTouchSampling();
    InitMic();
    InitSaveBackup(SeedRandom((u16) * (volatile s32 *) 0x27ffc3c));
}

s32 InitOs(void) {
    s32 dispCnt;

    OS_Init();
    NopFx();
    GX_Init();
    OS_InitTick();
    CARD_Init();
    GX_DispOff();
    dispCnt = reg_GXS_DB_DISPCNT & ~DISPLAY_MODE_GRAPHICS;
    reg_GXS_DB_DISPCNT = dispCnt;
    return dispCnt;
}

void InitVBlankIntr(void) {
    OS_SetIrqFunction(1, (void (*)(u32)) VBlankIntr);
    OS_SetIrqMask(1);
    reg_OS_IME;
    reg_OS_IME = 1;
    GX_VBlankIntr(1);
}
