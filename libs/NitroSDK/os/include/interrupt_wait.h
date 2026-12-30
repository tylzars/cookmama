#pragma once

#include "types.h"
#include "thread_scheduler.h"

struct IrqCheckView {
    /* 0000 */ u8 pad_0000[0x3ff8];
    /* 3ff8 */ u32 mCheckFlags;
};

void OS_WaitIrq(s32 clear, s32 irqFlags);
