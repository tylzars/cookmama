#pragma once

#include "types.h"
#include "expanded_heap_create_allocate_and_free.h"

void MIi_CpuClear32(u32 data, void *destp, u32 size);

static inline void AllocUsedBlockFromFreeBlock_inline(NNSiFndHeapHead *a, void *j, u32 l) {
    if ((u16) (a->mAttribute & 0xff) & 1) {
        MIi_CpuClear32(0, j, l);
    }
}

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mblock,
                                  u32 size, u16 direction);
