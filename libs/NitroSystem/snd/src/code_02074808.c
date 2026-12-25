#include "code_02074808.h"
#include "code_02074714.h"
#include "code_02075ee4.h"
#include "code_02076874.h"
#include "sound_heap_allocation_and_levels.h"

void NNS_SndHeapClear(NNSSndHeap *a0);

// Frees the sections above level; level 0 clears the heap.
void NNS_SndHeapLoadState(NNSSndHeap *heap, s32 level) {
    NNSSndHeapSection *heapSection;
    void *listItem = 0;
    u32 calledBack = 0;

    if (level == 0) {
        NNS_SndHeapClear(heap);
        return;
    }
    if (level < heap->mSectionList.mCount) {
        do {
            heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0);
            for (listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem); listItem != 0;
                 listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem)) {
                NNSSndHeapBlock *heapBlock = listItem;

                if (heapBlock->mCallback != 0) {
                    heapBlock->mCallback(heapBlock + 1, heapBlock->mSize, heapBlock->mData1, heapBlock->mData2);
                    calledBack = 1;
                }
            }
            NNS_FndRemoveListObject(&heap->mSectionList, heapSection);
        } while (level < heap->mSectionList.mCount);
    }
    NNS_FndFreeByStateToFrmHeap(heap->mHandle, level);
    if (calledBack != 0) {
        EraseSync();
    }
    NNS_FndRecordStateForFrmHeap(heap->mHandle, heap->mSectionList.mCount);
    NewSection(heap);
}
