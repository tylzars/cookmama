#pragma once

#include "types.h"
#include "code_027e0000.h"

extern char SDK_IRQ_STACKSIZE[];

void OS_IrqDummy(void);
void OS_SetIrqStackChecker(void);
