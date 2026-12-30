#pragma once

#include "types.h"
#include "interrupt_dispatch_table.h"

extern char SDK_IRQ_STACKSIZE[];

void OS_IrqDummy(void);
void OS_SetIrqStackChecker(void);
