#pragma once

#include "types.h"
#include "expanded_heap_create_allocate_and_free.h"
#include "heap_header_and_linked_list.h"

void MIi_CpuClear32(u32 data, void *destp, u32 size);

static inline void AllocUsedBlockFromFreeBlock_inline(NNSiFndHeapHead *heap, void *start, u32 size) {
    if ((u16) (heap->mAttribute & HEAP_OPTION_FLAG_MASK) & 1) {
        MIi_CpuClear32(0, start, size);
    }
}

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mblock,
                                  u32 size, u16 direction);
