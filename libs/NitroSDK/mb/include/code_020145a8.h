#pragma once

#include "types.h"
#include "code_0201478c.h"

extern WorkerQueue *mbi_task_work;

void MBi_EndTaskThread(void (*done)());
void MBi_SetTask(WorkerTask *task, void (*run)(), void (*done)(), u32 requestedPriority);
