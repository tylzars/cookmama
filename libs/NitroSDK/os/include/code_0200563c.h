#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);
void OSi_UnlockAllMutex(OSThread *thread);
void OS_UnlockMutex(OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_InitMutex(OSMutex *mutex);
