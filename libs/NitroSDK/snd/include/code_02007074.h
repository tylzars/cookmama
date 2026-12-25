#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

extern OSMutex sSndMutex;

void SNDi_UnlockMutex(void);
void SNDi_LockMutex(void);
