#include "sound_heap_clear.h"
#include "sound_heap_internal_sections.h"
#include "heap_header_and_linked_list.h"
#include "heap_frame_allocator.h"
#include "sound_heap_allocation_and_save_state.h"

void NNS_SndHeapClear(NNSSndHeap *heap) {
    NNSSndHeapSection *heapSection;
    void *listItem;
    u32 calledBack = 0;

    for (heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0); heapSection != 0;
         heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0)) {
        for (listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, 0); listItem != 0;
             listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem)) {
            NNSSndHeapBlock *heapBlock = listItem;

            if (heapBlock->mCallback != 0) {
                heapBlock->mCallback(heapBlock + 1, heapBlock->mSize, heapBlock->mData1, heapBlock->mData2);
                calledBack = 1;
            }
        }
        NNS_FndRemoveListObject(&heap->mSectionList, heapSection);
    }
    NNS_FndFreeToFrmHeap(heap->mHandle, 3);
    if (calledBack != 0) {
        EraseSync();
    }
    NewSection(heap);
}
