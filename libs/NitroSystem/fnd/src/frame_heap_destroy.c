#include "frame_heap_destroy.h"
#include "sound_heap_internal_sections.h"
#include "heap_header_and_linked_list.h"

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap) {
    NNSi_FndFinalizeHeap(heap);
}
