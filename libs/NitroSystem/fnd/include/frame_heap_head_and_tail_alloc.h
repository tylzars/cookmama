#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

void MIi_CpuClear32(u32 data, void *destp, u32 size);

static inline void AllocFromTail__inline(s32 data, void *dest, u32 size) {
    MIi_CpuClear32(data, dest, size);
}

void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, u32 alignment);
void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, u32 alignment);
