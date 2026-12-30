#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_capture_effect.h"
#include "system/task_and_memory_block.h"

struct Task;
struct TextEntry;
struct Task **InitTaskList(void);
struct Task *AddTask(void (*callback)(), u32 priority);
struct Task *AddTaskWithArg(void (*callback)(), u32 priority, struct TextEntry *arg);
void RunTasks(void);
void RemoveRequestedTasks(void);
void RequestRemoveAllTasks(void);
void *GetCurrentTask(void);
struct Task *GetTaskListHead(void);
void NopTask(void);
void SetTasksPaused(s32 paused);
void AddCommonTasks(s32 withPauseTasks);
void VBlankIntr(void);
void InitSaveBackup(s32 unused);
BOOL WriteSaveData(void);
BOOL ReadSaveData(void);
void InitSystem(void);
s32 InitOs(void);
void InitVBlankIntr(void);
