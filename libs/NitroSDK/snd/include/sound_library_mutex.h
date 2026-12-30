#pragma once

#include "types.h"
#include "thread_scheduler.h"

extern OSMutex sSndMutex;

void SNDi_UnlockMutex(void);
void SNDi_LockMutex(void);
