#include "expanded_heap_setup.h"

NNSiFndExpHeapMBlockHead *InitMBlock(const NNSiMemRegion *region, u16 signature);
void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);

NNSiFndHeapHead *InitExpHeap(void *startAddress, void *endAddress, u16 optFlag) {
    NNSiFndHeapHead *heap;
    NNSiFndExpHeapHead *expHeap;
    NNSiMemRegion range;
    NNSiFndExpHeapMBlockHead *block;

    heap = startAddress;
    expHeap = EXP_HEAP_HEAD(heap);
    NNSi_FndInitHeapHead(heap, HEAP_SIGNATURE_EXP_HEAP, expHeap + 1, endAddress, optFlag);
    expHeap->mGroupID = 0;
    expHeap->mFeature = 0;
    expHeap->mFeature &= ~1;
    range.mStart = heap->mHeapStart;
    range.mEnd = heap->mHeapEnd;
    block = InitMBlock(&range, 0x4652);
    expHeap->mMbFreeList.mHead = block;
    expHeap->mMbFreeList.mTail = block;
    expHeap->mMbUsedList.mHead = 0;
    expHeap->mMbUsedList.mTail = 0;
    return heap;
}
