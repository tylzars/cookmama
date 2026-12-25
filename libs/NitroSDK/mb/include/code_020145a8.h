#pragma once

#include "types.h"
#include "code_0201478c.h"

extern Unk02011324D *mbi_task_work;

void MBi_EndTaskThread(void (*done)());
void MBi_SetTask(Unk0200fbc4F *a0, void (*a1)(), void (*a2)(), u32 a3);
