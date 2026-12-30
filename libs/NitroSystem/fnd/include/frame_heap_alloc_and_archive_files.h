#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

void MIi_CpuClear32(u32 data, void *destp, u32 size);

static inline void AllocFromTail__inline(s32 a, void *b, u32 c) {
    MIi_CpuClear32(a, b, c);
}

void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, u32 alignment);
void *AllocFromHead_(NNSiFndFrmHeapHead *a, u32 b, u32 c);
