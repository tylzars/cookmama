#pragma once

#include "types.h"
#include "code_0207625c.h"

void func_020069d8(u32 data, void *destp, u32 size);

static inline void AllocUsedBlockFromFreeBlock_inline(NNSiFndHeapHead *a, void *j, u32 l) {
    if ((u16) (a->mAttribute & 0xff) & 1) {
        func_020069d8(0, j, l);
    }
}

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mblock,
                                  u32 size, u16 direction);
