#include "expanded_heap_block_split.h"
#include "heap_memory_block_list.h"

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mblock,
                                  u32 size, u16 direction) {
    NNSiMemRegion frontRegion;
    NNSiMemRegion backRegion;
    NNSiMemRegion usedRegion;
    NNSiFndExpHeapMBlockHead *i;
    NNSiFndExpHeapMBlockHead *j;
    void *k;
    u16 groupId;
    u32 frontGap;
    GetRegionOfMBlock(&frontRegion, freeBlock);
    k = mblock - 16;
    backRegion.mEnd = frontRegion.mEnd;
    backRegion.mStart = (u8 *) (size + (u32) mblock);
    frontRegion.mEnd = k;
    i = RemoveMBlock(&expHeap->mMbFreeList, freeBlock);
    if ((u32) frontRegion.mEnd - (u32) frontRegion.mStart < EXP_HEAP_MIN_FREE_BLOCK_SIZE) {
        frontRegion.mEnd = frontRegion.mStart;
    } else {
        i = InsertMBlock(&expHeap->mMbFreeList, InitMBlock(&frontRegion, 0x4652), i);
    }
    if ((u32) backRegion.mEnd - (u32) backRegion.mStart < EXP_HEAP_MIN_FREE_BLOCK_SIZE) {
        backRegion.mStart = backRegion.mEnd;
    } else {
        InsertMBlock(&expHeap->mMbFreeList, InitMBlock(&backRegion, 0x4652), i);
    }
    AllocUsedBlockFromFreeBlock_inline((NNSiFndHeapHead *) expHeap - 1, frontRegion.mEnd,
                                       (u32) backRegion.mStart - (u32) frontRegion.mEnd);
    usedRegion.mStart = k;
    usedRegion.mEnd = backRegion.mStart;
    j = InitMBlock(&usedRegion, 0x5544);
    j->mAttribute &= ~0x8000;
    j->mAttribute |= (direction & 1) << 15;
    frontGap = (u32) j - (u32) frontRegion.mEnd;
    j->mAttribute &= ~0x7f00;
    j->mAttribute |= ((u16) frontGap & 0x7f) << 8;
    groupId = expHeap->mGroupID;
    groupId = (u8) groupId;
    j->mAttribute &= ~0xff;
    j->mAttribute |= groupId & (s8) 0xff;
    InsertMBlock(&expHeap->mMbUsedList, j, expHeap->mMbUsedList.mTail);
    return mblock;
}
