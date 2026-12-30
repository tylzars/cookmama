#include "expanded_heap_create_allocate_and_free.h"
#include "heap_expanded_allocator.h"

NNSiFndExpHeapMBlockHead *InsertMBlock(NNSiFndExpMBlockList *list, NNSiFndExpHeapMBlockHead *target,
                                       NNSiFndExpHeapMBlockHead *prev);
NNSiFndExpHeapMBlockHead *RemoveMBlock(NNSiFndExpMBlockList *list, NNSiFndExpHeapMBlockHead *block);
NNSiFndExpHeapMBlockHead *InitMBlock(const NNSiMemRegion *region, u16 signature);
NNSiFndHeapHead *InitExpHeap(void *startAddress, void *endAddress, u16 optFlag);
void GetRegionOfMBlock(NNSiMemRegion *region, NNSiFndExpHeapMBlockHead *block);

// Takes size bytes from the start of a free block, aligned to alignment, and returns them or NULL. In the first-fit
// allocation mode the first block that fits is used, otherwise the smallest one.
void *AllocFromHead(NNSiFndHeapHead *heap, u32 size, int alignment) {
    NNSiFndExpHeapHead *expHeap;
    NNSiFndExpHeapMBlockHead *block;
    NNSiFndExpHeapMBlockHead *bestBlock;
    u32 start;
    u32 blockSize;
    u32 bestSize;
    int bestStart;
    u32 mask;
    u32 firstFit;

    expHeap = EXP_HEAP_HEAD(heap);
    firstFit = (u16) (expHeap->mFeature & 1) == 0 ? 1 : 0;
    block = expHeap->mMbFreeList.mHead;
    bestBlock = 0;
    bestStart = 0;
    bestSize = -1;
    if (block != 0) {
        mask = alignment - 1;
        do {
            start = (mask + ((u32) (block + 1))) & ~mask;
            blockSize = block->mBlockSize;
            if (blockSize >= size + (start - ((u32) (block + 1))) && bestSize > blockSize) {
                bestBlock = block;
                bestSize = blockSize;
                bestStart = start;
                if (firstFit != 0) {
                    break;
                }
                if (blockSize == size) {
                    break;
                }
            }
            block = block->mMBHeadNext;
        } while (block != 0);
    }
    if (bestBlock == 0) {
        return 0;
    }
    return AllocUsedBlockFromFreeBlock(expHeap, bestBlock, (void *) bestStart, size, 0);
}

// Takes size bytes from the end of a free block, aligned to alignment, and returns them or NULL. In the first-fit
// allocation mode the first block that fits is used, otherwise the smallest one.
void *AllocFromTail(NNSiFndHeapHead *heap, u32 size, int alignment) {
    int blockSize;
    u32 mask;
    u32 start;
    NNSiFndExpHeapMBlockHead *block;
    NNSiFndExpHeapMBlockHead *bestBlock;
    u32 bestSize;
    NNSiFndExpHeapHead *expHeap;
    int offset;
    int bestStart;
    u32 firstFit;

    expHeap = EXP_HEAP_HEAD(heap);
    firstFit = (u16) (expHeap->mFeature & 1) == 0 ? 1 : 0;
    bestSize = -1;
    bestBlock = 0;
    block = expHeap->mMbFreeList.mTail;
    bestStart = 0;
    if (block != 0) {
        mask = ~(alignment - 1);
        do {
            u32 size0 = block->mBlockSize;

            blockSize = size0;
            start = (blockSize + ((u32) (block + 1)) - size) & mask;
            offset = start - ((u32) (block + 1));
            if (offset >= 0 && bestSize > blockSize) {
                bestBlock = block;
                bestSize = (u32) blockSize;
                bestStart = start;
                if (firstFit != 0) {
                    break;
                }
                if (blockSize == size) {
                    break;
                }
            }
            block = block->mMBHeadPrev;
        } while (block != 0);
    }
    if (bestBlock == 0) {
        return 0;
    }
    return AllocUsedBlockFromFreeBlock(expHeap, bestBlock, (void *) bestStart, size, 1);
}

// Puts the region back on the free list, merged with a free block right before or behind it. Returns 0 when what is
// left is smaller than a block header.
BOOL RecycleRegion(NNSiFndExpHeapHead *expHeap, const NNSiMemRegion *region) {
    NNSiMemRegion merged;
    NNSiFndExpHeapMBlockHead *block;
    NNSiFndExpHeapMBlockHead *prev;

    merged = *region;
    prev = 0;
    block = expHeap->mMbFreeList.mHead;
    while (block != 0) {
        if ((void *) block < region->mStart) {
            prev = block;
        } else {
            if ((void *) block == region->mEnd) {
                merged.mEnd = (void *) (block->mBlockSize + ((u32) (block + 1)));
                RemoveMBlock(&expHeap->mMbFreeList, block);
            }
            break;
        }
        block = block->mMBHeadNext;
    }
    if (prev != 0) {
        u32 end = prev->mBlockSize + ((u32) (prev + 1));

        if (end == (u32) region->mStart) {
            merged.mStart = prev;
            prev = RemoveMBlock(&expHeap->mMbFreeList, prev);
        }
    }
    if ((u32) merged.mEnd - (u32) merged.mStart < EXP_HEAP_MIN_FREE_BLOCK_SIZE) {
        return 0;
    }
    InsertMBlock(&expHeap->mMbFreeList, InitMBlock(&merged, 0x4652), prev);
    return 1;
}

// Sets up an Exp heap in the memory of size bytes at startAddress, or returns NULL when it is too small.
NNSFndHeapHandle NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag) {
    void *bufferEnd;

    bufferEnd = (void *) ((size + (u32) startAddress) & ~3);
    startAddress = (void *) (((u32) startAddress + 3) & ~3);
    if (startAddress > bufferEnd || (u32) bufferEnd - (u32) startAddress < 0x4c) {
        return 0;
    }
    return InitExpHeap(startAddress, bufferEnd, optFlag);
}

// Allocates size bytes, rounded up to a multiple of 4 and at least 4, from the front of the heap, or from the back when
// alignment is negative.
void *NNS_FndAllocFromExpHeapEx(NNSFndHeapHandle heap, u32 size, int alignment) {
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (alignment >= 0) {
        return AllocFromHead(heap, size, alignment);
    }
    return AllocFromTail(heap, size, -alignment);
}

// Returns the used block at memBlock to the free list.
void NNS_FndFreeToExpHeap(NNSFndHeapHandle heap, void *memBlock) {
    NNSiFndExpHeapHead *expHeap;
    NNSiFndExpHeapMBlockHead *block;
    NNSiMemRegion range;

    block = (NNSiFndExpHeapMBlockHead *) memBlock - 1;
    expHeap = EXP_HEAP_HEAD(heap);
    GetRegionOfMBlock(&range, block);
    RemoveMBlock(&expHeap->mMbUsedList, block);
    RecycleRegion(expHeap, &range);
}
