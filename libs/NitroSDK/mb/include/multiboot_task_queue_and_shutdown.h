#pragma once

#include "types.h"
#include "multiboot_task_info_and_state.h"

extern WorkerQueue *mbi_task_work;

void MBi_EndTaskThread(void (*done)());
void MBi_SetTask(WorkerTask *task, void (*run)(), void (*done)(), u32 requestedPriority);
