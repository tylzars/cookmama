#pragma once

#include "types.h"
#include "thread_scheduler.h"

#define HASH_BLOCK_BIT_COUNT_OFFSET 0x38
#define HASH_BLOCK_OFFSET_MASK 0x3f

struct IrqCheckView {
    /* 0000 */ u8 pad_0000[0x3ff8];
    /* 3ff8 */ u32 mCheckFlags;
};

void OS_WaitIrq(s32 clear, s32 irqFlags);
