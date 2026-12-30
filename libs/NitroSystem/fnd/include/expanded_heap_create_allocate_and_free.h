#pragma once

#include "types.h"
#include "sound_heap_internal_sections.h"

typedef struct NNSiFndExpHeapHead NNSiFndExpHeapHead;

// The Exp heap head sits right after the common head.
#define EXP_HEAP_HEAD(heap) ((NNSiFndExpHeapHead *) ((heap) + 1))

// A free region smaller than this cannot hold the header of a block: it is not put in the free list, and RecycleRegion
// refuses it.
#define EXP_HEAP_MIN_FREE_BLOCK_SIZE 0x10

// Start and end of a block of memory: GetRegionOfMBlock writes the start of a block (minus its offset) and the end of
// its data.
typedef struct NNSiMemRegion {
    /* 00 */ void *mStart;
    /* 04 */ void *mEnd;
} NNSiMemRegion;

// The header before each block of an Exp heap, linking the blocks through mMBHeadPrev and mMBHeadNext.
// mAttribute holds the group ID, the offset to the start of the block and the end of the heap the block was taken from.
typedef struct NNSiFndExpHeapMBlockHead {
    /* 00 */ u16 mSignature;
    /* 02 */ u16 mAttribute;
    /* 04 */ u32 mBlockSize;
    /* 08 */ struct NNSiFndExpHeapMBlockHead *mMBHeadPrev;
    /* 0c */ struct NNSiFndExpHeapMBlockHead *mMBHeadNext;
} NNSiFndExpHeapMBlockHead;

// First and last blocks of a chain linked through mMBHeadPrev and mMBHeadNext of NNSiFndExpHeapMBlockHead.
typedef struct NNSiFndExpMBlockList {
    /* 00 */ NNSiFndExpHeapMBlockHead *mHead;
    /* 04 */ NNSiFndExpHeapMBlockHead *mTail;
} NNSiFndExpMBlockList;

// Follows the NNSiFndHeapHead of an Exp heap: its free and used blocks, the group ID given to new blocks, and the
// allocation mode in bit 0 of mFeature (0 takes the first free block that fits).
struct NNSiFndExpHeapHead {
    /* 00 */ NNSiFndExpMBlockList mMbFreeList;
    /* 08 */ NNSiFndExpMBlockList mMbUsedList;
    /* 10 */ u16 mGroupID;
    /* 12 */ u16 mFeature;
};

void NNS_FndFreeToExpHeap(NNSFndHeapHandle heap, void *memBlock);
void *NNS_FndAllocFromExpHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);
NNSFndHeapHandle NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag);
BOOL RecycleRegion(NNSiFndExpHeapHead *expHeap, const NNSiMemRegion *region);
void *AllocFromTail(NNSiFndHeapHead *heap, u32 size, int alignment);
void *AllocFromHead(NNSiFndHeapHead *heap, u32 size, int alignment);
