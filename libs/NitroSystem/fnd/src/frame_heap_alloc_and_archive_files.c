#include "frame_heap_alloc_and_archive_files.h"
#include "heap_header_and_linked_list.h"

void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, u32 alignment) {
    u8 *block;
    u8 *blockEnd;
    u8 *oldHead;
    u32 usedSize;
    oldHead = frmHeap->mHeadAllocator;
    block = (u8 *) (~(alignment - 1) & alignment - 1 + (u32) oldHead);
    blockEnd = (u8 *) (size + (u32) block);
    if (blockEnd > frmHeap->mTailAllocator) {
        return 0;
    }
    usedSize = blockEnd - oldHead;
    if ((u16) (((NNSiFndHeapHead *) frmHeap - 1)->mAttribute & HEAP_OPTION_FLAG_MASK) & 1) {
        MIi_CpuClear32(0, oldHead, usedSize);
    }
    frmHeap->mHeadAllocator = blockEnd;
    return block;
}

void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, u32 alignment) {
    u8 *block;
    u8 *oldTail;
    s32 usedSize;
    oldTail = frmHeap->mTailAllocator;
    block = (u8 *) ((u32) oldTail - size & ~(alignment - 1));
    if (block < frmHeap->mHeadAllocator) {
        return 0;
    }
    usedSize = oldTail - block;
    if ((u16) (((NNSiFndHeapHead *) frmHeap - 1)->mAttribute & HEAP_OPTION_FLAG_MASK) & 1) {
        AllocFromTail__inline(0, block, usedSize);
    }
    frmHeap->mTailAllocator = block;
    return block;
}
