#pragma once

#include "thread_scheduler.h"

extern OSThreadQueue OSi_IrqThreadQueue;
extern void (*OS_IRQTable[22])(void);
