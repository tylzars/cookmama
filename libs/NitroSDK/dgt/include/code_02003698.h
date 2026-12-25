#pragma once

#include "types.h"

#define HASH_BLOCK_BIT_COUNT_OFFSET 0x38
#define HASH_BLOCK_OFFSET_MASK 0x3f

struct Unk02003698 {
    /* 0000 */ u8 pad_0000[0x3ff8];
    /* 3ff8 */ u32 mUnk_3ff8;
};

typedef struct Unk027e0000 {
    /* 00 */ u16 mUnk_00;
} Unk027e0000;

void OS_WaitIrq(s32 clear, s32 irqFlags);
