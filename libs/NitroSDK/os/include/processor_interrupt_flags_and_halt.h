#pragma once

#include "types.h"

u32 OS_RestoreInterrupts_IrqAndFiq(u32 state);
u32 OS_DisableInterrupts_IrqAndFiq(void);
