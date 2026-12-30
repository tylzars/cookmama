#include "heap_expanded_allocator.h"
#include "heap_memory_block_list.h"

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mblock,
                                  u32 size, u16 direction) {
    NNSiMemRegion f;
    NNSiMemRegion g;
    NNSiMemRegion h;
    NNSiFndExpHeapMBlockHead *i;
    NNSiFndExpHeapMBlockHead *j;
    void *k;
    u16 l;
    u32 n;
    GetRegionOfMBlock(&f, freeBlock);
    k = mblock - 16;
    g.mEnd = f.mEnd;
    g.mStart = (u8 *) (size + (u32) mblock);
    f.mEnd = k;
    i = RemoveMBlock(&expHeap->mMbFreeList, freeBlock);
    if ((u32) f.mEnd - (u32) f.mStart < 16) {
        f.mEnd = f.mStart;
    } else {
        i = InsertMBlock(&expHeap->mMbFreeList, InitMBlock(&f, 0x4652), i);
    }
    if ((u32) g.mEnd - (u32) g.mStart < 16) {
        g.mStart = g.mEnd;
    } else {
        InsertMBlock(&expHeap->mMbFreeList, InitMBlock(&g, 0x4652), i);
    }
    AllocUsedBlockFromFreeBlock_inline((NNSiFndHeapHead *) expHeap - 1, f.mEnd, (u32) g.mStart - (u32) f.mEnd);
    h.mStart = k;
    h.mEnd = g.mStart;
    j = InitMBlock(&h, 0x5544);
    j->mAttribute &= ~0x8000;
    j->mAttribute |= (direction & 1) << 15;
    n = (u32) j - (u32) f.mEnd;
    j->mAttribute &= ~0x7f00;
    j->mAttribute |= ((u16) n & 0x7f) << 8;
    l = expHeap->mGroupID;
    l = (u8) l;
    j->mAttribute &= ~0xff;
    j->mAttribute |= l & (s8) 0xff;
    InsertMBlock(&expHeap->mMbUsedList, j, expHeap->mMbUsedList.mTail);
    return mblock;
}
