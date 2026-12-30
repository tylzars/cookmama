#include "sound_heap_load_state.h"
#include "sound_heap_internal_sections.h"
#include "heap_header_and_linked_list.h"
#include "heap_frame_allocator.h"
#include "sound_heap_allocation_and_levels.h"

void NNS_SndHeapClear(NNSSndHeap *heap);

// Frees the sections above level; level 0 clears the heap.
void NNS_SndHeapLoadState(NNSSndHeap *heap, s32 level) {
    NNSSndHeapSection *heapSection;
    void *listItem = NULL;
    u32 calledBack = FALSE;

    if (level == 0) {
        NNS_SndHeapClear(heap);
        return;
    }
    if (level < heap->mSectionList.mCount) {
        do {
            heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, NULL);
            for (listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem); listItem != NULL;
                 listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem)) {
                NNSSndHeapBlock *heapBlock = listItem;

                if (heapBlock->mCallback != NULL) {
                    heapBlock->mCallback(heapBlock + 1, heapBlock->mSize, heapBlock->mData1, heapBlock->mData2);
                    calledBack = TRUE;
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
