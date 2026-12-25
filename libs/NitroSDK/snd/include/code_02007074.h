#pragma once

#include "types.h"
#include "code_02004850.h"

extern OSMutex sSndMutex;

void SNDi_UnlockMutex(void);
void SNDi_LockMutex(void);
